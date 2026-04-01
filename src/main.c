#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include "serial_handler.h"

static int running = 1;
void signalHandler(int sig)
{
    printf("signal received: %d\n", sig);
    running = 0;
}

int main(int argc, char **argv)
{
    signal(SIGINT, signalHandler);
    signal(SIGQUIT, signalHandler);
    signal(SIGHUP, signalHandler);
    signal(SIGTERM, signalHandler);
    signal(SIGABRT, signalHandler);


    struct sp_port **port_list = NULL;
    struct sp_port **result = NULL;
    port_list = get_all_ports();

    result = get_esp_ports(port_list);

    int i;
	for (i = 0; result[i] != NULL; i++) {
		char *str = sp_get_port_name(result[i]);

		printf("Found port: %s\n", str);
	}

    
    sleep(1);



    cleanup:
        if(port_list != NULL){
            sp_free_port_list(port_list);
        }
        if(result != NULL){
            free(result); 
        }
        return EXIT_SUCCESS;
}