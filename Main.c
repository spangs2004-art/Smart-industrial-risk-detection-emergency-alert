#include <lpc21xx.h>
#include "header.h"
#define VIBRATION ((IOPIN0>>10)&1)
#define FLAME ((IOPIN0>>11)&1)
#define LED1 (1)
#define LED2 (1<<1)
#define LED3 (1<<2)
#define LED4 (1<<3)
extern int flag;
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

        uart0_tx_string("Smart Industrial Risk Detection\n");
        uart0_tx_string("& Emergency Alert System\r\n");
	     uart0_tx_string("\r\n");
        while(1)
        {
                if(flag==1)
                {
                  flag=0;
//-------------------------------------------------- TEMPERATURE SENSOR -----------------------------------------------

                  sum=0;
                  for(i=0;i<30;i++)
                  {
							adc_val=adc_read(0);     // P0.27  (Channel 0)
                     sum=sum+adc_val;
                  }
                  avg = sum/30.0;
                  temp = (avg*3.3*100)/1023.0;

                  uart0_tx_string("Temp Value : ");
                  uart0_float(temp);
                  uart0_tx_string("\r\n");
                  if(temp>50)
                  {
                        uart0_tx_string("Temperature Exceeds\r\n");
                        IOCLR0=LED1;
                  }
                  else
                  {
                        uart0_tx_string("Temperature less\r\n");
                        IOSET0=LED1;
                  }
                  uart0_tx_string("\r\n");

//-------------------------------------------------- MQ2 SENSOR -------------------------------------------------------

                  mq2_val=adc_read(3);        // P0.30  (Channel 3)
                  uart0_tx_string("MQ2 Value : ");
                  uart0_integer(mq2_val);
                  uart0_tx_string("\r\n");
                  if(mq2_val>150)
                  {
                        uart0_tx_string("Smoke Detected\r\n");
                        IOCLR0=LED2;
                  }
                  else
                  {
                        uart0_tx_string("Smoke NOT Detected\r\n");
                        IOSET0=LED2;
                  }
                  uart0_tx_string("\r\n");

//-------------------------------------------------- VIBRATION SENSOR --------------------------------------------------

                  if(VIBRATION==1)         // GPI0 P0.10
                  {
								uart0_tx_string("Vibration Detected\r\n");
                        IOCLR0=LED3;
                  }
                  else
                  {
                        uart0_tx_string("Vibration Not Detected\r\n");
                        IOSET0=LED3;
  
                  }
                  uart0_tx_string("\r\n");
//-------------------------------------------------- FLAME SENSOR ------------------------------------------------------

                  if(FLAME==0)       // GPI0 P0.11
                  {
								uart0_tx_string("Flame Detected\r\n");
                        IOCLR0=LED4;
                  }
                  else
                  {
                        uart0_tx_string("Flame Not Detected\r\n");
                        IOSET0=LED4;
                  }

						
                  uart0_tx_string("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\r\n\n");


//-----------------------------------------------------------------------------------------------------------------------
                }
        }
}
