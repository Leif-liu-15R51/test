/**
********************************************************************************
* @date         : 2022-11-15
* @file         : hw_servo.c
* @target       : GD32F103RET6
* @author       : MazelYuan
* @brief        : 舵机控制 
* @version      : V1.0.0
* @property     :
* @exception    :
* @copyright    :©2022 AnHui Xinjie Intelligent  Technology Co., LTD
********************************************************************************
**/

#include "hw_servo.h"
#include "global.h"



/**
* @brief      : 脉宽增量pid处理函数
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void duoji_inc_handle(uint8_t index) {	
	int aim_temp;
	
	if(duoji_doing[index].inc != 0) {
		
		aim_temp = duoji_doing[index].aim;
		
		if(aim_temp > 2500){
			aim_temp = 2490;
		} else if(aim_temp < 500) {
			aim_temp = 500;
		}
	
		if(abs_float(aim_temp - duoji_doing[index].cur) <= abs_float(duoji_doing[index].inc + duoji_doing[index].inc)) {
			duoji_doing[index].cur = aim_temp;
			duoji_doing[index].inc = 0;
		} else {
			duoji_doing[index].cur += duoji_doing[index].inc;
		}
	}
}

/**
* @brief      : 舵机IO 初始化
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/

void dj_io_init(void) 
{
    rcu_periph_clock_enable(RCU_GPIOA); 
	rcu_periph_clock_enable(RCU_GPIOB);  
    rcu_periph_clock_enable(RCU_AF);
	gpio_pin_remap_config(GPIO_SWJ_DISABLE_REMAP,ENABLE);
	
    gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8); 
    gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_15);
    gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_3); 
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4); 
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5); 
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_15);
}

/**
* @brief      : 舵机IO 设置高低电平
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void dj_io_set(uint8_t index, uint8_t level) 
{
	switch(index) {
		case 0:gpioB_pin_set(15, level);break;
		case 1:gpioA_pin_set(8, level);break;
		case 2:gpioB_pin_set(5, level);break;
		case 3:gpioB_pin_set(4, level);break;
		case 4:gpioB_pin_set(3, level);break;
		case 5:gpioA_pin_set(15, level);break;
		default:break;
	}
}

/**
* @brief      : 取绝对值
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/

/**
* @brief      : GPIOA引脚控制
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void gpioA_pin_set(unsigned char pin, unsigned char level) 
{
	if(level) {
		gpio_bit_set(GPIOA,1 << pin);
	} else {
		gpio_bit_reset(GPIOA,1 << pin);
	}
}

/**
* @brief      : GPIOB引脚控制
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void gpioB_pin_set(unsigned char pin, unsigned char level) 
{
	if(level) {
		gpio_bit_set(GPIOB,1 << pin);
	} else {
		gpio_bit_reset(GPIOB,1 << pin);
	}
}

/**
* @brief      : GPIOC引脚控制
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void gpioC_pin_set(unsigned char pin, unsigned char level) 
{
	if(level) {
		gpio_bit_set(GPIOC,1 << pin);
	} else {
		gpio_bit_reset(GPIOC,1 << pin);
	}
}

