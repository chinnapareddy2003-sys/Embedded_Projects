#include <lpc21xx.h>
#include "header.h"

#define VIBRATION ((IOPIN0>>10)&1)
#define FLAME ((IOPIN0>>11)&1)
#define LED1 (1<<0)
#define LED2 (1<<1)
#define LED3 (1<<2)
#define LED4 (1<<3)
int flag1,flag2,flag3,flag4;
int main()
{
        unsigned int adc_val;
        float temp=0.0,sum=0.0,avg=0.0;
        int i;

        unsigned int mq2_val;

        uart0_init(9600);
        adc_init();
        init_timer1_intr();

        IODIR0 |= LED1 | LED2 | LED3 | LED4;
        IOSET0 = LED1 | LED2 | LED3 | LED4;

        uart0_tx_string("SMART INDUSTRIAL RISK DETECTION AND EMERGENCY ALERT SYSTEM \r\n");

        while(1)
        {
                if(flag1==1)
                {
                        flag1=0;
                        /////////// TEMPERATURE SENSOR ////////////////////////////

                        sum=0;
                        for(i=0; i<30; i++)
                        {
                                adc_val=adc_read(1);     // P0.28  (Channel 1)
                                sum=sum+adc_val;
                        }
                        avg = sum/30.0;
                        temp = (avg*3.3*100)/1023.0;

                        uart0_tx_string("Temperature Value : ");
                        uart0_float(temp);
                        uart0_tx_string("\r\n");
                        if(temp>45)
                        {
                                uart0_tx_string("Temperature = HIGH\r\n");
                                IOCLR0=LED1;
                        }
                        else
                        {
                                uart0_tx_string("Temperature  = NORMAL\r\n");
                                IOSET0=LED1;
                        }
                        uart0_tx_string("\r\n");
                }
                /////////////////////////// GAS SENSOR ///////////////////////////////////////////////
                                if(flag2==1)
                {
                        flag2=0;

                        mq2_val=adc_read(2);        // P0.29  (Channel 2)
                        uart0_tx_string("GAS Value : ");
                        uart0_integer(mq2_val);
                        uart0_tx_string("\r\n");
                        if(mq2_val>50)
                        {
                                uart0_tx_string("GAS = DETECTED\r\n");
                                IOCLR0=LED2;
                        }
                        else
                        {
                                uart0_tx_string("GAS = NOT DETECTED\r\n");
                                IOSET0=LED2;
                        }
                        uart0_tx_string("\r\n");
                }
                /////////////////////////////// VIBRATION SENSOR /////////////////////////////////////
                if(flag3==1)
                {
                        flag3=0;

                        if(VIBRATION==1)         // GPI0 P0.10
                        {
                                uart0_tx_string("VIBRATION = DETECTED \r\n");
                                IOCLR0=LED3;
                        }
                        else
                        {
                                uart0_tx_string("VIBRATION = NOT DETECTED\r\n");
                                IOSET0=LED3;

                        }
                        uart0_tx_string("\r\n");

                }
                //-------------------------------------------------- FLAME SENSOR ------------------------------------------------------
                if(flag4==1)
                {
                        flag4=0;

                        if(FLAME==0)       // GPI0 P0.11
                        {
                                uart0_tx_string("FLAME = DETECTED\r\n");
                                IOCLR0=LED4;
                        }
                        else
                        {
                                uart0_tx_string("FLAME = NOT DETECTED\r\n");
                                IOSET0=LED4;
                        }

                        uart0_tx_string("*****************************************************\r\n\n");
                }
        }
}