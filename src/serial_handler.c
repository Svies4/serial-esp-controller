#include "serial_handler.h"

struct sp_port **port_list = NULL;
struct sp_event_set *sp_event = NULL;

int get_all_ports()
{
	enum sp_return result = sp_list_ports(&port_list);

	if (result != SP_OK)
	{
		return 1;
	}
	return 0;
}

int set_up_port(struct ESP *device, struct sp_event_set *ev_set)
{
	int err = 0;
	
	check(sp_open(device->port, SP_MODE_READ_WRITE));

	err += check(sp_set_baudrate(device->port, 9600));
	err += check(sp_set_bits(device->port, 8));
	err += check(sp_set_parity(device->port, SP_PARITY_NONE));
	err += check(sp_set_stopbits(device->port, 1));
	err += check(sp_set_flowcontrol(device->port, SP_FLOWCONTROL_NONE));
	err += check(sp_add_port_events(ev_set, device->port, SP_EVENT_RX_READY));
	return err;
}

int send_data(struct ESP *device, char *str)
{
	int size = strlen(str);
	unsigned int timeout = 1000;
	int result;

	result = check(sp_blocking_write(device->port, str, size, timeout));

	if (result == size)
		printf("err");
	else
		printf("err");;
}

int receive_data(struct sp_event_set *ev_set, struct ESP *device, char *str) {
    sp_wait(ev_set, 10);

	char byte;
	while (sp_nonblocking_read(device->port, &byte, 1) > 0) {
		if (byte == '\n' || byte == '\r') {
			if (device->rx_pos > 0) {
				device->rx_buffer[device->rx_pos] = '\0';
				strncpy(str, device->rx_buffer, BUFF_SIZE);
				device->rx_pos = 0;
				device->sending = 0;
				return 0;
			}
		} else if (device->rx_pos < BUFF_SIZE - 1) {
			device->sending = 1;
			device->rx_buffer[device->rx_pos++] = byte;
		}
	}
    return -1;
}

int serial_setup()
{
	sp_new_event_set(&sp_event);
    int err = get_all_ports();
    if (err != 0){
        return 1;
    }
    get_esp_ports(port_list);
    if (esp_list == NULL){
        return 1;
    }
	return 0;
}

void free_all()
{
    if (sp_event != NULL){
        sp_free_event_set(sp_event);
        sp_event = NULL;
    }
    if (port_list != NULL){
        sp_free_port_list(port_list);
        port_list = NULL;
    }
    if (esp_list != NULL){
        free(esp_list);
        esp_list = NULL;
    }
}

int check(enum sp_return result)
{
	char *error_message;

	switch (result)
	{
	case SP_ERR_ARG:
		return 1;
	case SP_ERR_FAIL:
		return 1;
	case SP_ERR_SUPP:
		return 1;
	case SP_ERR_MEM:
		return 1;
	case SP_OK:
	default:
		return result;
	}
}