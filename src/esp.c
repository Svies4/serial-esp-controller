#include "esp.h"

int get_esp_ports(struct sp_port ***port_list, struct ESP **esp_list)
{
    int esp_count = 0;
    *esp_list = calloc(1, sizeof(struct ESP));
    if (!*esp_list){
        return 1;
    }

    for (int i = 0; (*port_list)[i] != NULL; i++)
    {
        struct sp_port *port = (*port_list)[i];
        enum sp_transport transport = sp_get_port_transport(port);

        if (transport != SP_TRANSPORT_USB) continue;

        int usb_vid, usb_pid;
        sp_get_port_usb_vid_pid(port, &usb_vid, &usb_pid);

        if (usb_vid == ESP_VID && usb_pid == ESP_PID)
        {
            
            struct ESP *tmp = realloc(*esp_list, (esp_count + 2) * sizeof(struct ESP));
            if (tmp == NULL)
                return 1;

            *esp_list = tmp;

            (*esp_list)[esp_count].port = port;
            (*esp_list)[esp_count].name = sp_get_port_name(port);
            (*esp_list)[esp_count].vid = usb_vid;
            (*esp_list)[esp_count].pid = usb_pid;
            (*esp_list)[esp_count+1].port = NULL;
            esp_count++;
        }
    }

    if ((*esp_list)[0].port == NULL){
        return 1;
    }
    return 0;
}

struct ESP *get_esp_by_port_name(struct ESP *list, char *name)
{
    struct ESP *result = NULL;
    for (int i = 0; list[i].port != NULL; i++)
    {
        if (strcmp(list[i].name, name) == 0)
        {
            result = &list[i];
            break;
        }
    }
    return result;
}