#include "ubus_policies.h"

const struct blobmsg_policy port_pin_policy[] = {
	[0] = { .name = "port", .type = BLOBMSG_TYPE_STRING },
    [1] = { .name = "pin", .type = BLOBMSG_TYPE_INT32 },
};

const struct blobmsg_policy sensor_policy[] = {
	[0] = { .name = "port", .type = BLOBMSG_TYPE_STRING },
    [1] = { .name = "pin", .type = BLOBMSG_TYPE_INT32 },
    [2] = { .name = "model", .type = BLOBMSG_TYPE_STRING },
    [3] = { .name = "sensor", .type = BLOBMSG_TYPE_STRING },
};