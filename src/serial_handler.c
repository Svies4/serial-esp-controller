#include "serial_handler.h"

struct sp_port **get_all_ports()
{
    struct sp_port **port_list;
    enum sp_return result = sp_list_ports(&port_list);

    if (result != SP_OK)
    {
        return NULL;
    }
    return port_list;
}

struct sp_port **get_esp_ports(struct sp_port **port_list)
{
    int i, ii = 0;
    struct sp_port **result = calloc(1, sizeof(struct sp_port *));

    for (i = 0; port_list[i] != NULL; i++){

        struct sp_port *port = port_list[i];
        enum sp_transport transport = sp_get_port_transport(port);

        if (transport == SP_TRANSPORT_USB){

            int usb_vid, usb_pid;
            sp_get_port_usb_vid_pid(port, &usb_vid, &usb_pid);
            
            if (usb_vid == 0x10C4 && usb_pid == 0xEA60){
                ii++;
                struct sp_port **tmp = realloc(result, (ii + 1) * sizeof(struct sp_port *));
                if (tmp == NULL){
                    return result;
                }
                result = tmp;
                result[ii - 1] = port;
                result[ii] = NULL;
            }
        }
    }
    return result;
}