#include "esp.h"

struct ESP *esp_list = NULL;

int get_esp_ports(struct sp_port **port_list)
{
	int i, ii = 0;
	esp_list = calloc(1, sizeof(struct ESP));

	for (i = 0; port_list[i] != NULL; i++)
	{

		struct sp_port *port = port_list[i];
		enum sp_transport transport = sp_get_port_transport(port);

		if (transport == SP_TRANSPORT_USB)
		{

			int usb_vid, usb_pid;
			sp_get_port_usb_vid_pid(port, &usb_vid, &usb_pid);

			if (usb_vid == 0x10C4 && usb_pid == 0xEA60)
			{
				ii++;
				struct ESP *tmp = realloc(esp_list, (ii + 1) * sizeof(struct ESP));
				if (tmp == NULL)
				{
                    free(tmp);
					return 0;
				}
				esp_list = tmp;
				esp_list[ii - 1].port = port;
				esp_list[ii - 1].name = sp_get_port_name(port_list[1]);
				esp_list[ii - 1].sending = 0;
				esp_list[ii - 1].rx_pos = 0;
                esp_list[ii - 1].vid = usb_vid;
                esp_list[ii - 1].pid = usb_pid;
				esp_list[ii].port = NULL;
			}
		}
	}
	return 0;
}

struct ESP* get_esp_by_name(struct ESP *list, char *name)
{
    struct ESP *result = NULL;
    for (int i = 0; list[i].port != NULL; i++) {
        printf("{%s} {%s}\n", list[i].name, name);
        if (strcmp(list[i].name, name) == 0) {
            result = &list[i];
            break;
        }
    }
    return result;
}