#include <xc.h>
#include <string.h>
#include "message_handler.h"
#include "msg_id.h"
#include "can.h"
#include "clcd.h"

/* ================= SPEED ================= */
void handle_speed_data(uint8_t *data, uint8_t len)
{
    if(len >= 2)
    {
        clcd_putch(data[0], LINE2(0));
        clcd_putch(data[1], LINE2(1));
        clcd_print("  ", LINE2(2));   // 2 spaces
    }
}

/* ================= GEAR ================= */
void handle_gear_data(uint8_t *data, uint8_t len)
{
    if(len >= 1)
    {
        clcd_putch(data[0], LINE2(4));  // gear
    }
}

/* ================= RPM ================= */
void handle_rpm_data(uint8_t *data, uint8_t len) 
{
    if(len == 0) return;

    for (uint8_t i = 0; i < len && i < 4; i++) 
    {
        clcd_putch(data[i], LINE2(6 + i));     
    }
}

/* ================= ENGINE TEMP ================= */
void handle_engine_temp_data(uint8_t *data, uint8_t len) 
{
    if(len >= 2)
    {
        clcd_putch(data[0], LINE2(14));
        clcd_putch(data[1], LINE2(15));
    }
}

/* ================= INDICATOR ================= */
void handle_indicator_data(uint8_t *data, uint8_t len) 
{
    if(len == 0) return;

//            static unsigned char toggle = 0;
//        static unsigned int counter = 0;
//
//        counter++;
//
//        if(counter >= 200)   // adjust speed (bigger = slower blink)
//        {
//            toggle = !toggle;
//            counter = 0;
//        }

    if (*data == ' ')   // OFF
    {
        LEFT_IND_OFF();                     
        RIGHT_IND_OFF();
        clcd_print("  ", LINE2(11));
    }
    else if(*data == 'L')
    {
        
            LEFT_IND_ON();
            clcd_print(" <", LINE2(11));
        
//        else
//        {
//            LEFT_IND_OFF();
//            clcd_print("  ", LINE2(11));
//        }
        RIGHT_IND_OFF();
    }
    else if (*data == 'R')
    {
          RIGHT_IND_ON();
            clcd_print(" >", LINE2(11));
        
        
        LEFT_IND_OFF();
    }
    else if (*data == 'H')
    {
        
            LEFT_IND_ON();
            RIGHT_IND_ON();
            clcd_print("<>", LINE2(11));
//        }
//        else
//        {
//            LEFT_IND_OFF();
//            RIGHT_IND_OFF();
//            clcd_print("  ", LINE2(11));
//        }
    }
}

/* ================= CAN PROCESS ================= */
void process_canbus_data() 
{   
    uint16_t msg_id;                          
    uint8_t data[8];                           
    uint8_t len; 
    
    can_receive(&msg_id, data, &len); 
    
    if(len == 0)
        return;

    switch (msg_id)
    {
        case SPEED_MSG_ID:
            handle_speed_data(data, len);
            break;

        case GEAR_MSG_ID:
            handle_gear_data(data, len);
            break;

        case RPM_MSG_ID:
            handle_rpm_data(data, len);
            break;

        case INDICATOR_MSG_ID:
            handle_indicator_data(data, len);
            break;

        case ENG_TEMP_MSG_ID:
            handle_engine_temp_data(data, len);
            break;

        default:
            break;
    }
}
