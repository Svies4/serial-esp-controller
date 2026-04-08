#ifndef UBUS_PROVIDER_H_
#define UBUS_PROVIDER_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libubox/blobmsg_json.h>
#include <libubus.h>
#include "serial_handler.h"
#include "esp.h"
#include "ubus_policies.h"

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

extern int esp_exit(struct ubus_context *ctx, struct ubus_object *obj,
		      struct ubus_request_data *req, const char *method,
		      struct blob_attr *msg);


extern const struct ubus_method esp_methods[5];

extern struct ubus_object_type esp_controller_type;

extern struct ubus_object esp_controller;

void ubus_err(struct ubus_context *ctx, struct ubus_request_data *req, char *str);

#endif