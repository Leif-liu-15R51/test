/*!
    \file    gd32f10x_it.c
    \brief   interrupt service routines

    \version 2014-12-26, V1.0.0, firmware for GD32F10x
    \version 2017-06-20, V2.0.0, firmware for GD32F10x
    \version 2018-07-31, V2.1.0, firmware for GD32F10x
*/

/*
    Copyright (c) 2018, GigaDevice Semiconductor Inc.

    All rights reserved.

    Redistribution and use in source and binary forms, with or without modification, 
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this 
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice, 
       this list of conditions and the following disclaimer in the documentation 
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors 
       may be used to endorse or promote products derived from this software without 
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED 
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. 
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT 
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR 
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, 
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY 
OF SUCH DAMAGE.
*/

#include "gd32f10x_it.h"
#include "systick.h"
#include "hw_servo.h"
#include "gd_usart.h"
#include "global.h"


extern duoji_t duoji_doing[DJ_NUM];
/*!
    \brief      this function handles NMI exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void NMI_Handler(void)
{
}

/*!
    \brief      this function handles HardFault exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void HardFault_Handler(void)
{
    /* if Hard Fault exception occurs, go to infinite loop */
    while(1){
    }
}

/*!
    \brief      this function handles MemManage exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void MemManage_Handler(void)
{
    /* if Memory Manage exception occurs, go to infinite loop */
    while(1){
    }
}

/*!
    \brief      this function handles BusFault exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void BusFault_Handler(void)
{
    /* if Bus Fault exception occurs, go to infinite loop */
    while(1){
    }
}

/*!
    \brief      this function handles UsageFault exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void UsageFault_Handler(void)
{
    /* if Usage Fault exception occurs, go to infinite loop */
    while(1){
    }
}

/*!
    \brief      this function handles SVC exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void SVC_Handler(void)
{
}

/*!
    \brief      this function handles DebugMon exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void DebugMon_Handler(void)
{
}

/*!
    \brief      this function handles PendSV exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void PendSV_Handler(void)
{
}

/*!
    \brief      this function handles SysTick exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void SysTick_Handler(void)
{
    delay_decrement();
}


/**
* @brief      : TIMER2 中断处理函数
				在此执行对电机的控制
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void TIMER2_IRQHandler(void)
{
	static uint8_t flag = 0;
	static uint8_t duoji_index1 = 0;
	int temp;
	if( RESET != timer_interrupt_flag_get(TIMER2,TIMER_INT_FLAG_UP)) //检查 TIM2 更新中断发生与否
	{
		if(duoji_index1 == 8) {
			duoji_index1 = 0;
		}
		
		if(flag == 0) {
			timer_autoreload_value_config(TIMER2, (unsigned int)(duoji_doing[duoji_index1].cur));
			dj_io_set(duoji_index1, 1);		
			duoji_inc_handle(duoji_index1);
			
		} else {
			temp = 2500 - (unsigned int)(duoji_doing[duoji_index1].cur);
			timer_autoreload_value_config(TIMER2, temp);
			dj_io_set(duoji_index1, 0);
			duoji_index1 ++;
		}
		flag = !flag;
		timer_interrupt_flag_clear(TIMER2,TIMER_INT_FLAG_UP);
	}
//	static uint8_t flag = 0;
//	static uint8_t duoji_index1 = 0;
//		
//	if(duoji_index1 == 8) {
//		duoji_index1 = 0;
//	}
//	
//	if( RESET != timer_interrupt_flag_get(TIMER2,TIMER_INT_FLAG_UP)){
//		
//		if(flag == 0) {
//			//printf("flag 0 \r\n");
//			timer_autoreload_value_config(TIMER2, (uint32_t) duoji_doing[0].cur);
//			dj_io_set(0, 1);	
//            timer_autoreload_value_config(TIMER2, (uint32_t) duoji_doing[1].cur);
//			dj_io_set(1, 1);	
//            timer_autoreload_value_config(TIMER2, (uint32_t) duoji_doing[5].cur);
//			dj_io_set(5, 1);			
//			//duoji_inc_handle(0);
//		} else {
//			//printf("flag 1 \r\n");
//			timer_autoreload_value_config(TIMER2, 2500 - (uint32_t)duoji_doing[0].cur);
//			dj_io_set(0, 0);
//			timer_autoreload_value_config(TIMER2, 2500 - (uint32_t)duoji_doing[1].cur);
//			dj_io_set(1, 0);
//			timer_autoreload_value_config(TIMER2, 2500 - (uint32_t)duoji_doing[5].cur);
//			dj_io_set(5, 0);
//			//duoji_index1 ++;
//		}
//		flag = !flag;
//		timer_interrupt_flag_clear(TIMER2,TIMER_INT_FLAG_UP);
//	}
}
