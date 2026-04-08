#ifndef SERIAL_HANDLER_H_
#define SERIAL_HANDLER_H_

#include <libserialport.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#include "esp.h"

extern struct sp_port **port_list;
extern struct ESP *esp_list;
extern struct sp_event_set *sp_event;

int get_all_ports();
int set_up_port(struct ESP *device, struct sp_event_set *ev_set);
int check(enum sp_return result);
int send_data(struct ESP *device, char *str);
int receive_data(struct sp_event_set *ev_set, struct ESP *device, char *str);
int serial_setup();
void free_all();

#endif