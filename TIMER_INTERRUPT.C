#include<lpc21xx.h>
#include"header.h"
extern int flag;
void Timer1_isr(void)__irq
{
        flag=1;
        T1IR=1;
        VICVectAddr=0;
}
void init_timer1_intr(void)
{
        T1PC=0;
        T1PR=14999999;
        T1MR0=5;
        T1TC=0;
        T1MCR=3;

        VICIntSelect=0;
        VICVectCntl5=5|(1<<5);
        VICVectAddr5=(unsigned int)Timer1_isr;
        VICIntEnable=1<<5;
        T1TCR=1;
}
