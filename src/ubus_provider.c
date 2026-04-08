#include "ubus_provider.h"

const struct ubus_method esp_methods[] = {
	UBUS_METHOD_NOARG("devices", esp_devices),
	UBUS_METHOD("on", esp_on, port_pin_policy),
    UBUS_METHOD("off", esp_off, port_pin_policy),
    UBUS_METHOD("get", esp_get, sensor_policy),
};

struct ubus_object_type esp_controller_type = UBUS_OBJECT_TYPE("esp_controller", esp_methods);


struct ubus_object esp_controller = {
	.name = "esp_controller",
	.type = &esp_controller_type,
	.methods = esp_methods,
	.n_methods = 4
};

int esp_on(struct ubus_context *ctx, struct ubus_object *obj,
              struct ubus_request_data *req, const char *method,
              struct blob_attr *msg)
{
    struct sp_port **port_list = NULL;
    struct ESP *esp_list = NULL;
    struct blob_attr *tb[2];
    char buff[256];

    blobmsg_parse(port_pin_policy, 2, tb, blob_data(msg), blob_len(msg));

    if (!tb[0] || !tb[1]) return UBUS_STATUS_INVALID_ARGUMENT;

    char *target_port_name = blobmsg_get_string(tb[0]);
    int target_pin = blobmsg_get_u32(tb[1]);

    struct ESP *target_device = NULL;

    int err = serial_setup(&esp_list, &port_list);

    if(err != 0){
        ubus_err(ctx, req, esp_list, port_list, "serial_setup failed");
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    target_device = get_esp_by_name(esp_list, target_port_name);

    if (!target_device){
        ubus_err(ctx, req, esp_list, port_list, "target_device not found");
        return UBUS_STATUS_NOT_FOUND;
    }

    set_up_port(target_device);

    snprintf(buff, sizeof(buff), "{\"action\": \"on\", \"pin\": %d}", target_pin);
    send_data(target_device, buff);

    sp_close(target_device->port);
    free_all(esp_list, port_list);
    return 0;
}

int esp_devices(struct ubus_context *ctx, struct ubus_object *obj,
              struct ubus_request_data *req, const char *method,
              struct blob_attr *msg)
{
    struct sp_port **port_list = NULL;
    struct ESP *esp_list = NULL;
    int err = serial_setup(&esp_list, &port_list);
    if(err != 0){
        ubus_err(ctx, req, esp_list, port_list, "serial_setup failed");
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    struct blob_buf b = {};
    blob_buf_init(&b, 0);

    void *array = blobmsg_open_array(&b, "devices");

    for(int i = 0; esp_list != NULL && esp_list[i].port != NULL; i++) {
        void *table = blobmsg_open_table(&b, NULL);
        blobmsg_add_string(&b, "port", esp_list[i].name);
        char hex_vid[10];
        char hex_pid[10];
        snprintf(hex_vid, sizeof(hex_vid), "0x%04X", esp_list[i].vid);
        snprintf(hex_pid, sizeof(hex_pid), "0x%04X", esp_list[i].pid);

        blobmsg_add_string(&b, "vid", hex_vid);
        blobmsg_add_string(&b, "pid", hex_pid);
        blobmsg_close_table(&b, table);
    }

    blobmsg_close_array(&b, array);
    ubus_send_reply(ctx, req, b.head);

    blob_buf_free(&b);
    free_all(esp_list, port_list);
    return 0;
}

int esp_off(struct ubus_context *ctx, struct ubus_object *obj,
              struct ubus_request_data *req, const char *method,
              struct blob_attr *msg)
{
    struct sp_port **port_list = NULL;
    struct ESP *esp_list = NULL;
    struct blob_attr *tb[2];
    char buff[256];

    blobmsg_parse(port_pin_policy, 2, tb, blob_data(msg), blob_len(msg));

    if (!tb[0] || !tb[1]) return UBUS_STATUS_INVALID_ARGUMENT;

    char *target_port_name = blobmsg_get_string(tb[0]);
    int target_pin = blobmsg_get_u32(tb[1]);

    struct ESP *target_device = NULL;

    int err = serial_setup(&esp_list, &port_list);
    if(err != 0){
        ubus_err(ctx, req, esp_list, port_list, "serial_setup failed");
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    target_device = get_esp_by_name(esp_list, target_port_name);

    if (!target_device){
        ubus_err(ctx, req, esp_list, port_list, "target_device not found");
        return UBUS_STATUS_NOT_FOUND;
    }

    set_up_port(target_device);

    snprintf(buff, sizeof(buff), "{\"action\": \"off\", \"pin\": %d}", target_pin);
    send_data(target_device, buff);

    sp_close(target_device->port);
    free_all(esp_list, port_list);
    return 0;
}

int esp_get(struct ubus_context *ctx, struct ubus_object *obj,
              struct ubus_request_data *req, const char *method,
              struct blob_attr *msg)
{
    struct blob_attr *tb[4];
    struct sp_port **port_list = NULL;
    struct ESP *esp_list = NULL;

    char buff[256];
    char rx_buff[BUFF_SIZE] = {0};

    blobmsg_parse(sensor_policy, 4, tb, blob_data(msg), blob_len(msg));

    if (!tb[0] || !tb[1] || !tb[2] || !tb[3]){
        ubus_err(ctx, req, esp_list, port_list, "Invalid arguments");
        return UBUS_STATUS_INVALID_ARGUMENT;
    } 

    char *target_port_name = blobmsg_get_string(tb[0]);
    int target_pin = blobmsg_get_u32(tb[1]);
    char *model = blobmsg_get_string(tb[2]);
    char *sensor = blobmsg_get_string(tb[3]);

    struct ESP *target_device = NULL;

    int err = serial_setup(&esp_list, &port_list);
    if(err != 0){
        ubus_err(ctx, req, esp_list, port_list, "serial_setup failed");
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    target_device = get_esp_by_name(esp_list, target_port_name);

    if (!target_device){
        ubus_err(ctx, req, esp_list, port_list, "target_device not found");
        return UBUS_STATUS_NOT_FOUND;
    }

    set_up_port(target_device);
    snprintf(buff, sizeof(buff), "{\"action\": \"get\", \"sensor\": \"%s\", \"pin\": %d, \"model\": \"%s\"}\n", sensor, target_pin, model);
    send_data(target_device, buff);

    err = receive_data(target_device, rx_buff);
    if(err != 0){
        sp_close(target_device->port);
        ubus_err(ctx, req, esp_list, port_list, "Failed to receive data");
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    if(rx_buff[0] != '\0'){
        struct blob_buf b = {};
        blob_buf_init(&b, 0);
        blobmsg_add_string(&b, "data:", rx_buff);
        ubus_send_reply(ctx, req, b.head);
        blob_buf_free(&b);
    }else {
        sp_close(target_device->port);
        ubus_err(ctx, req, esp_list, port_list, "Did not receive any data");
        return UBUS_STATUS_UNKNOWN_ERROR;
    }
    

    sp_close(target_device->port);
    free_all(esp_list, port_list);
    return 0;
}

void ubus_err(struct ubus_context *ctx, struct ubus_request_data *req, struct ESP *esp_list, struct sp_port **port_list, char *str)
{
    struct blob_buf b = {};

    blob_buf_init(&b, 0);
    blobmsg_add_string(&b, "ERROR:", str);
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);

    free_all(esp_list, port_list);
}