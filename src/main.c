#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include "serial_handler.h"
#include <time.h>
#include "ubus_provider.h"
#include "esp.h"

#define BUFF_SIZE 500

int main(int argc, char **argv)
{
    struct ubus_context *ctx = NULL;

	uloop_init();
	ctx = ubus_connect(NULL);
	if (ctx == NULL) {
        goto cleanup;
	}

    ubus_add_uloop(ctx);
    ubus_add_object(ctx, &esp_controller);
    uloop_run();
    ubus_free(ctx);
	uloop_done();

    cleanup:
        return EXIT_SUCCESS;
}