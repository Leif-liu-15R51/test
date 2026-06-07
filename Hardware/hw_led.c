#include "gd32f10x.h"
#include "hw_led.h"


/**
* @brief      : 指示灯初始化
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/

void nled_init(void) {
	rcu_periph_clock_enable(RCU_GPIOB);  
    rcu_periph_clock_enable(RCU_AF);
	gpio_pin_remap_config(GPIO_SWJ_DISABLE_REMAP,ENABLE);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_14);	
}


