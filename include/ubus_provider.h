#ifndef UBUS_PROVIDER_H_
#define UBUS_PROVIDER_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libubox/blobmsg_json.h>
#include <libubus.h>
#include "serial_handler.h"
#include "esp.h"

#define UNDEFINED_ERR 1
#define SERIAL_SETUP_ERR 2
#define NO_DEVICE_ERR 3
#define INVALID_ARGUMENTS_ERR 4

static const struct blobmsg_policy port_pin_policy[2];

static const struct blobmsg_policy sensor_policy[4];

extern int esp_devices(struct ubus_context *ctx, struct ubus_object *obj,
		      struct ubus_request_data *req, const char *method,
		      struct blob_attr *msg);

extern int esp_on(struct ubus_context *ctx, struct ubus_object *obj,
		      struct ubus_request_data *req, const char *method,
		      struct blob_attr *msg);
              
extern int esp_off(struct ubus_context *ctx, struct ubus_object *obj,
		      struct ubus_request_data *req, const char *method,
		      struct blob_attr *msg);

extern int esp_get(struct ubus_context *ctx, struct ubus_object *obj,
		      struct ubus_request_data *req, const char *method,
		      struct blob_attr *msg);


extern const struct ubus_method esp_methods[4];

extern struct ubus_object_type esp_controller_type;

extern struct ubus_object esp_controller;

void ubus_message(struct ubus_context *ctx, struct ubus_request_data *req, struct ESP *esp_list, struct sp_port **port_list, struct blob_buf *b, int err);

char* err_string(int *err);

#endif