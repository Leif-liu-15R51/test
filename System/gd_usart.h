
/**
********************************************************************************
* @date         : 2022-11-15
* @file         : xj_usart.h
* @target       : GD32F103RET6
* @author       : MazelYuan
* @brief        : USART 
* @version      : V1.0.0
* @property     :
* @exception    :
* @copyright    :©2022 AnHui Xinjie Intelligent  Technology Co., LTD
********************************************************************************
**/

#ifndef __GD_USART_H__
#define __GD_USART_H__
#include "stdio.h"


/**
* @brief      : USART0 
				在STM32中PA9 PA10是USART1  在GD32中PA9 PA10是USART0
				PA9 	----	TXD
				PA10	----	RXD
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void gd_usart0_init(void);
void gd_usart1_init(void);
void gd_usart2_init(void);


#endif

