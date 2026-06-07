#ifndef __HW_LED_H__
#define __HW_LED_H__


#define nled_on()	{gpioB_pin_set(14, 0);}
#define nled_off()	{gpioB_pin_set(14, 1);}

void nled_init(void);


#endif

