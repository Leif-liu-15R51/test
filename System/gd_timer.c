
/**
********************************************************************************
* @date         : 2022-11-15
* @file         : gd_timer.c
* @target       : GD32F103RET6
* @author       : MazelYuan
* @brief        : Timer 
* @version      : V1.0.0
* @property     :
* @exception    :
* @copyright    :©2022 AnHui Xinjie Intelligent  Technology Co., LTD
********************************************************************************
**/

#include "gd_timer.h"

/**
* @brief      : TIMER2 
				系统时钟108MHZ
				timer_initpara.prescaler	108
				timer_initpara.period		20000
				TIMER2CLK = SystemCoreClock/108 = 1MHz
				20000/1000000 = 0.02s = 20ms
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void gd_timer2_init(void)
{
    timer_parameter_struct timer_initpara;
    rcu_periph_clock_enable(RCU_TIMER2);
    timer_deinit(TIMER2);
	timer_struct_para_init(&timer_initpara);
	
    /* TIMER2 configuration */
    timer_initpara.prescaler         = 108-1;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 20000-1;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER2,&timer_initpara);
	
	/* auto-reload preload disable */
    timer_auto_reload_shadow_disable(TIMER2);
	timer_interrupt_flag_clear(TIMER2,TIMER_INT_FLAG_UP);
	
	nvic_priority_group_set(NVIC_PRIGROUP_PRE1_SUB3);
	nvic_irq_enable(TIMER2_IRQn, 0, 1);
	timer_interrupt_enable(TIMER2, TIMER_INT_UP);
	
	//timer_counter_value_config(TIMER2,0);	
    timer_enable(TIMER2);
}






