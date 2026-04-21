#include "ecu1_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"

unsigned short speed, adc_val;
unsigned char key;
static unsigned char Gears[8] = "RN12345C";
static unsigned int gear_no = 1;

unsigned char gear_min[] = {0,0,0,10,20,30,40,0};
unsigned char gear_max[] = {0,0,20,40,60,80,99,0};

uint16_t get_speed()
{
    adc_val = read_adc(SPEED_ADC_CHANNEL);
    speed = (adc_val * 99UL) / 1023;
    return speed;
}

unsigned char get_gear_pos()
{
    key = read_digital_keypad(STATE_CHANGE);

    if(key == SWITCH1)
    {
        if(gear_no < 6)
        {
            if(speed >= gear_min[gear_no + 1])
            {
                gear_no++;
            }
        }
    }
    else if(key == SWITCH2)
    {
        if(gear_no > 1)
        {
            gear_no--;
        }
        else if(gear_no == 1 && speed == 0)
        {
            gear_no = 0;
        }
    }
    else if(key == COLLISION)
    {
        gear_no = 7;
    }

    if(gear_no > 7)
        gear_no = 7;

    return Gears[gear_no];
}