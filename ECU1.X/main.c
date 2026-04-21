/*
 * File:   ecu1_main.c
 * Author: ajayk
 *
 * Created on 26 March, 2026, 5:24 PM
 */
#define _XTAL_FREQ 20000000
#include "adc.h"
#include "can.h"
#include "ecu1_sensor.h"
#include "msg_id.h"

void init_config()
{

    init_adc();
    init_can();
    init_digital_keypad();
}

int main()
{
    init_config();
    //Call the functions
    while(1)
    {
        unsigned short int speed = get_speed();
        char speed_str[3];
        speed_str[0] = (speed / 10) + '0';
        speed_str[1] = (speed % 10) + '0';
        speed_str[2] = '\0';
        can_transmit(SPEED_MSG_ID, (uint8_t*)speed_str, 3);
        __delay_ms(100); 
        
        unsigned char gear = get_gear_pos();                             
        can_transmit(GEAR_MSG_ID, &gear, 1);     
        __delay_ms(100);
    }
    
}
