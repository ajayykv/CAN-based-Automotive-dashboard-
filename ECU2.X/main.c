
#define _XTAL_FREQ 20000000
#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"

static int ind;

void init_config()
{
    init_adc();
    init_can();
    init_digital_keypad();
}

int main()
{
    init_config();
    //call the functions
    while(1)
    {
        unsigned int rpm = get_rpm();
        char rpm_str[5];
        rpm_str[0] = ((rpm / 1000)) + '0';    
        rpm_str[1] = ((rpm / 100) % 10) + '0';   
        rpm_str[2] = ((rpm / 10) % 10) + '0';   
        rpm_str[3] = (rpm % 10) + '0';          
        rpm_str[4] = '\0';
        can_transmit(RPM_MSG_ID, (uint8_t*)rpm_str, 5);
        __delay_ms(100); 


        unsigned int temp = get_engine_temp(); 
        char temp_str[3];
        temp_str[0] = (temp / 10) + '0';
        temp_str[1] = (temp % 10) + '0';
        temp_str[2] = '\0';
        can_transmit(ENG_TEMP_MSG_ID, (uint8_t*)temp_str, 3);
        __delay_ms(100);

        ind = process_indicator();
        static unsigned char indicator[4] = {' ', 'L', 'R', 'H'};
        can_transmit(INDICATOR_MSG_ID, &indicator[ind], 1);  
        __delay_ms(100);
    }
}
