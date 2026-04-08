#include "serial_handler.h"



int get_all_ports(struct sp_port ***port_list)
{
	enum sp_return result = sp_list_ports(port_list);

	if (result != SP_OK)
	{
		return 1;
	}
	return 0;
}

int set_up_port(struct ESP *device)
{
	int err = 0;

	check(sp_open(device->port, SP_MODE_READ_WRITE));

	err += check(sp_set_baudrate(device->port, 9600));
	err += check(sp_set_bits(device->port, 8));
	err += check(sp_set_parity(device->port, SP_PARITY_NONE));
	err += check(sp_set_stopbits(device->port, 1));
	err += check(sp_set_flowcontrol(device->port, SP_FLOWCONTROL_NONE));
	return err;
}

int send_data(struct ESP *device, char *str)
{
	int size = strlen(str);
	int result = 0;

	result = check(sp_blocking_write(device->port, str, size, TIMEOUT));

	return result;
}

int receive_data(struct ESP *device, char *str) {

	int bytes_read = sp_blocking_read(device->port, str, BUFF_SIZE - 1, TIMEOUT);
    
    if (bytes_read <= 0) {
        return 1;
    }
	
    str[bytes_read] = '\0';
    
    return 0;
}

int serial_setup(struct ESP **esp_list, struct sp_port ***port_list)
{
    int err = get_all_ports(port_list);
    if (err != 0){
        return 1;
    }
    get_esp_ports(port_list, esp_list);
    if (*esp_list == NULL){
        return 1;
    }
	return 0;
}

void free_all(struct ESP *esp_list, struct sp_port **port_list)
{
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