#ifndef SERIAL_HANDLER_H_
#define SERIAL_HANDLER_H_

#include <libserialport.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#include "esp.h"

#define TIMEOUT 2000

int get_all_ports(struct sp_port ***port_list);
int set_up_port(struct ESP *device);
int check(enum sp_return result);
int send_data(struct ESP *device, char *str);
int receive_data(struct ESP *device, char *str);
int serial_setup(struct ESP **esp_list, struct sp_port ***port_list);
void free_all(struct ESP *esp_list, struct sp_port **port_list);

#endif