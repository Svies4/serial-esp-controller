#ifndef SERIAL_HANDLER_H_
#define SERIAL_HANDLER_H_

#include <libserialport.h>
#include <stdio.h>
#include <stdlib.h>

struct sp_port** get_all_ports();
struct sp_port **get_esp_ports(struct sp_port **port_list);

#endif