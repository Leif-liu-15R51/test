
/**
********************************************************************************
* @date         : 2022-11-15
* @file         : main.c
* @target       : GD32F103RET6
* @author       : MazelYuan
* @brief        : 主函数 
* @version      : V1.0.0
* @property     :
* @exception    :
* @copyright    :©2022 AnHui Xinjie Intelligent  Technology Co., LTD
********************************************************************************
**/

#include "gd32f10x.h"
#include "gd32f10x_libopt.h"
#include "systick.h"
#include "gd_usart.h"
#include "gd_timer.h"
#include "hw_servo.h"
#include "main.h"


int main(void)
{

	rcu_ahb_clock_config(RCU_AHB_CKSYS_DIV1);//系统主频108MHZ ，采用外部晶振，由两个宏定决定(__SYSTEM_CLOCK_108M_PLL_HXTAL  HXTAL_VALUE)
	tb_global_init();		                     //初始化全局变量，初始化舵机的初始位置	
	systick_config();                        //初始化滴答时钟
	delay_1ms(1000);
	gd_usart0_init();                        //初始化串口0
	gd_usart1_init();                        //初始化串口1
	gd_usart2_init();                        //初始化串口2
	printf("hello\r\n");
	dj_io_init();                            //舵机IO 初始化
	nled_init();	                         //指示灯IO 初始化
	gd_timer2_init();                        //定时器2初始化，处理舵机PWM输出
    setup_start();	                         //初始化启动信号	
    while(1)
    {
		nled_on();
	}
}


/**
* @brief      : 初始化启动信号
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void setup_start(void) {
	nled_on();delay_1ms(100);nled_off();delay_1ms(100);
	nled_on();delay_1ms(100);nled_off();delay_1ms(100);
	nled_on();delay_1ms(100);nled_off();delay_1ms(100);
}	


/*
	主循环函数实现
*/
//循环执行工作指示灯，500ms跳动一次



