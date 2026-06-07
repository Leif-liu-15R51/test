
/**
********************************************************************************
* @date         : 2022-11-15
* @file         : gd_timer.h
* @target       : GD32F103RET6
* @author       : MazelYuan
* @brief        : Timer 
* @version      : V1.0.0
* @property     :
* @exception    :
* @copyright    :©2022 AnHui Xinjie Intelligent  Technology Co., LTD
********************************************************************************
**/

#ifndef __GD_TIMER_H__
#define __GD_TIMER_H__
#include "gd32f10x.h"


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
void gd_timer2_init(void);


#endif
