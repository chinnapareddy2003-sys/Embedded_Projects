#include<lpc21xx.h>
#include"header.h"
extern int flag1,flag2,flag3,flag4,c=0;
void Timer1_isr(void)__irq
{
        c++;
        if(c%30==0)
              flag4=1;          // flame sensor
        else if(c%20==0)
              flag3=1;    // vibration sensor
        else if(c%10==0)
              flag2=1;   // mq2 gas sensor
        else if(c%5==0)
              flag1=1;   // temp. sensor

        T1IR=1;
        VICVectAddr=0;
}
void init_timer1_intr(void)
{
        T1PC=0;
        T1PR=14999;
        T1MR0=100;
        T1TC=0;
        T1MCR=3;

        VICIntSelect=0;
        VICVectCntl5=5|(1<<5);
        VICVectAddr5=(unsigned int)Timer1_isr;
        VICIntEnable=1<<5;
        T1TCR=1;
}
