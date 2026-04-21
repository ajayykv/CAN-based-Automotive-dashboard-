
#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"


static unsigned char key;
static unsigned pre_key;

uint16_t get_rpm()
{
    //Implement the rpm function
    unsigned int enc_rpm = read_adc(RPM_ADC_CHANNEL);
    unsigned int actual_rpm = enc_rpm * (6000/ 1023);
    
    return actual_rpm;
}

uint16_t get_engine_temp()
{
    //Implement the engine temperature function
    unsigned int adc_temp = read_adc(ENG_TEMP_ADC_CHANNEL);
    unsigned int temp   = adc_temp * (0.004887 / 0.01);
    
    return temp;
}

IndicatorStatus process_indicator()
{
    //Implement the indicator function
    key = read_digital_keypad(STATE_CHANGE);
    if (key != 0x0f)
    {
        pre_key = key;
    }

    if (pre_key == SWITCH1)  // Left indicator
    {
        return e_ind_left;
    }
    else if (pre_key == SWITCH3)  // Right indicator
    {
        return e_ind_right;
    }
    else if (pre_key == SWITCH2)  // Turn off all indicators
    {
        return e_ind_off;
    }
    else if (pre_key == SWITCH4)  // hazards light signals
    {
        return e_ind_hazard;
    }
    return e_ind_off;
    
}