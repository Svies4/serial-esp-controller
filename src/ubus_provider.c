#include "ubus_provider.h"

const struct ubus_method esp_methods[] = {
	UBUS_METHOD_NOARG("devices", esp_devices),
	UBUS_METHOD("on", esp_on, port_pin_policy),
    UBUS_METHOD("off", esp_off, port_pin_policy),
    UBUS_METHOD("get", esp_get, sensor_policy),
    UBUS_METHOD_NOARG("esp_exit", esp_exit)
};

struct ubus_object_type esp_controller_type = UBUS_OBJECT_TYPE("esp_controller", esp_methods);


struct ubus_object esp_controller = {
	.name = "esp_controller",
	.type = &esp_controller_type,
	.methods = esp_methods,
	.n_methods = 5
};

int esp_on(struct ubus_context *ctx, struct ubus_object *obj,
              struct ubus_request_data *req, const char *method,
              struct blob_attr *msg)
{
    struct blob_attr *tb[2];
    char buff[256];

    blobmsg_parse(port_pin_policy, 2, tb, blob_data(msg), blob_len(msg));

    if (!tb[0] || !tb[1]) return UBUS_STATUS_INVALID_ARGUMENT;

    char *target_port_name = blobmsg_get_string(tb[0]);
    int target_pin = blobmsg_get_u32(tb[1]);

    struct ESP *target_device = NULL;

    int err = serial_setup();
    if(err != 0){
        ubus_err(ctx, req, "serial_setup failed");
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    target_device = get_esp_by_name(esp_list, target_port_name);

    if (!target_device){
        ubus_err(ctx, req, "target_device not found");
        return UBUS_STATUS_NOT_FOUND;
    }

    set_up_port(target_device, sp_event);

    snprintf(buff, sizeof(buff), "{\"action\": \"on\", \"pin\": %d}", target_pin);
    send_data(target_device, buff);

    sp_close(target_device->port);
    free_all();
    return 0;
}

int esp_devices(struct ubus_context *ctx, struct ubus_object *obj,
              struct ubus_request_data *req, const char *method,
              struct blob_attr *msg)
{
    int err = serial_setup();
    if(err != 0){
        ubus_err(ctx, req, "serial_setup failed");
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    struct blob_buf b = {};

    for(int i = 0; esp_list[i].port != NULL; i++){
        blob_buf_init(&b, 0);
        blobmsg_add_string(&b, "port", esp_list[i].name);
        blobmsg_add_u32(&b, "vid", esp_list[i].vid);
        blobmsg_add_u32(&b, "pid", esp_list[i].pid);
        ubus_send_reply(ctx, req, b.head);
        blob_buf_free(&b);
    }
    free_all();
    return 0;
}

int esp_off(struct ubus_context *ctx, struct ubus_object *obj,
              struct ubus_request_data *req, const char *method,
              struct blob_attr *msg)
{
    struct blob_attr *tb[2];
    char buff[256];

    blobmsg_parse(port_pin_policy, 2, tb, blob_data(msg), blob_len(msg));

    if (!tb[0] || !tb[1]) return UBUS_STATUS_INVALID_ARGUMENT;

    char *target_port_name = blobmsg_get_string(tb[0]);
    int target_pin = blobmsg_get_u32(tb[1]);

    struct ESP *target_device = NULL;

    int err = serial_setup();
    if(err != 0){
        ubus_err(ctx, req, "serial_setup failed");
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    target_device = get_esp_by_name(esp_list, target_port_name);

    if (!target_device){
        ubus_err(ctx, req, "target_device not found");
        return UBUS_STATUS_NOT_FOUND;
    }

    set_up_port(target_device, sp_event);

    snprintf(buff, sizeof(buff), "{\"action\": \"off\", \"pin\": %d}", target_pin);
    send_data(target_device, buff);

    sp_close(target_device->port);
    free_all();
    return 0;
}

int esp_get(struct ubus_context *ctx, struct ubus_object *obj,
              struct ubus_request_data *req, const char *method,
              struct blob_attr *msg)
{
    return 0;
}

int esp_exit(struct ubus_context *ctx, struct ubus_object *obj,
              struct ubus_request_data *req, const char *method,
              struct blob_attr *msg)
{
    free_all();
    uloop_end();
    return 0;
}

void ubus_err(struct ubus_context *ctx, struct ubus_request_data *req, char *str)
{
    struct blob_buf b = {};

    blob_buf_init(&b, 0);
    blobmsg_add_string(&b, "ERROR:", str);
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);

    free_all();
}