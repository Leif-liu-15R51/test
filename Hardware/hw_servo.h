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

#ifndef __HW_SERVO_H__
#define __HW_SERVO_H__
#include "gd32f10x.h"

                                   
#define Led_On gpio_bit_reset(GPIOB, GPIO_PIN_14)     //指示灯开（GPIOB_14)
#define Led_Off gpio_bit_set(GPIOB, GPIO_PIN_14)      //指示灯关（GPIOB_14)



#define Led_On gpio_bit_reset(GPIOB, GPIO_PIN_14)

void gpioA_pin_set(unsigned char pin, unsigned char level);
void gpioB_pin_set(unsigned char pin, unsigned char level);
void gpioC_pin_set(unsigned char pin, unsigned char level);
void tb_gpio_init(void);


void dj_io_init(void);
void dj_io_set(uint8_t index, uint8_t level);
void duoji_inc_handle(uint8_t index);


#endif


