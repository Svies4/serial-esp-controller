#ifndef ESP_H_
#define ESP_H_

#include <libserialport.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>

#define BUFF_SIZE 500

struct ESP {
    struct sp_port *port;
    char rx_buffer[BUFF_SIZE];
    int rx_pos;
    char *name;
    int vid;
    int pid;
    int sending;
};

extern struct ESP *esp_list;

int get_esp_ports(struct sp_port **port_list);
struct ESP* get_esp_by_name(struct ESP *list, char *name);

#endif