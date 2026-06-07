
/**
********************************************************************************
* @date         : 2022-11-15
* @file         : gd_usart.c
* @target       : GD32F103RET6
* @author       : MazelYuan
* @brief        : USART 
* @version      : V1.0.0
* @property     :
* @exception    :
* @copyright    :©2022 AnHui Xinjie Intelligent  Technology Co., LTD
********************************************************************************
**/

#include "gd_usart.h"
#include "gd32f10x.h"

/**
* @brief      : printf 重定向函数 
				串口的发送封装在fputc中，重定义这个函数，并包含头文件“stdio.h”
				在向串口发送数据就可以直接用printf函数。
* @param[in]  : ch 为输入的字符量
				f  为文件指针，它的值是执行fopen()打开文件时获得的
* @param[out] : None
* @return     : None
**/
int fputc(int ch, FILE *f)
{
		usart_data_transmit(USART0, (uint8_t)ch);		
		while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET);			
		return (ch);
}

/**
* @brief      : scanf 重定向函数 
				串口的发送封装在fgutc中，重定义这个函数，并包含头文件“stdio.h”
				在向串口发送数据就可以直接用scanf函数。
				eg:
					int main(void)
					{	
						char buf[20] = {0};
						while(1){
							memset(buf, 0x00, sizeof(buf));
							scanf("%s", buf);
							printf("received: %s\n", buf);
						}
					}
* @param[in]  : f  为文件指针，它的值是执行fopen()打开文件时获得的
* @param[out] : None
* @return     : None
**/
int fgetc(FILE *f)
{
		while (usart_flag_get(USART0, USART_FLAG_RBNE) == RESET);
		return (int)usart_data_receive(USART0);
}


/**
* @brief      : USART0 
				在STM32中PA9 PA10是USART1  在GD32中PA9 PA10是USART0
				PA9 	----	TXD
				PA10	----	RXD
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void gd_usart0_init(void)
{
    /* enable GPIO clock */
    rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_AF);
    /* enable USART clock */
    rcu_periph_clock_enable(RCU_USART0);
	
	/* configure USART Tx as alternate function push-pull */
    gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_9);
    /* configure USART Rx as alternate function push-pull */
    gpio_init(GPIOA, GPIO_MODE_IPD, GPIO_OSPEED_50MHZ,GPIO_PIN_10);
	
    /* USART configure */
    usart_deinit(USART0);
    usart_baudrate_set(USART0,115200);
	usart_word_length_set(USART0, USART_WL_8BIT);
    usart_stop_bit_set(USART0, USART_STB_1BIT);
    usart_parity_config(USART0, USART_PM_NONE);
	usart_hardware_flow_rts_config(USART0, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(USART0, USART_CTS_DISABLE);
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);
    usart_enable(USART0);
}

/**
* @brief      : USART1 
				在STM32中PA2 PA3是USART2  在GD32中A2 PA3是USART1
				PA9 	----	TXD
				PA10	----	RXD
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
void gd_usart1_init(void)
{
    /* enable GPIO clock */
    rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_AF);
    /* enable USART clock */
    rcu_periph_clock_enable(RCU_USART1);
	
	/* configure USART Tx as alternate function push-pull */
    gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_2);
    /* configure USART Rx as alternate function push-pull */
    gpio_init(GPIOA, GPIO_MODE_IPD, GPIO_OSPEED_50MHZ,GPIO_PIN_3);
	
    /* USART configure */
    usart_deinit(USART1);
    usart_baudrate_set(USART1,115200);
	usart_word_length_set(USART1, USART_WL_8BIT);
    usart_stop_bit_set(USART1, USART_STB_1BIT);
    usart_parity_config(USART1, USART_PM_NONE);
	usart_hardware_flow_rts_config(USART1, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(USART1, USART_CTS_DISABLE);
    usart_transmit_config(USART1, USART_TRANSMIT_ENABLE);
    usart_receive_config(USART1, USART_RECEIVE_ENABLE);
    usart_enable(USART1);
}

/**
* @brief      : USART2 
				在STM32中PB10 PB11是USART3  在GD32中PB10 PB11是USART2
				PA9 	----	TXD
				PA10	----	RXD
* @param[in]  : None
* @param[out] : None
* @return     : None
**/

void gd_usart2_init(void)
{
    /* enable GPIO clock */
    rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_AF);
    /* enable USART clock */
    rcu_periph_clock_enable(RCU_USART2);
	
	/* configure USART Tx as alternate function push-pull */
    gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_10);
    /* configure USART Rx as alternate function push-pull */
    gpio_init(GPIOB, GPIO_MODE_IPD, GPIO_OSPEED_50MHZ,GPIO_PIN_11);
	
    /* USART configure */
    usart_deinit(USART2);
    usart_baudrate_set(USART2,115200);
	usart_word_length_set(USART2, USART_WL_8BIT);
    usart_stop_bit_set(USART2, USART_STB_1BIT);
    usart_parity_config(USART2, USART_PM_NONE);
	usart_hardware_flow_rts_config(USART2, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(USART2, USART_CTS_DISABLE);
    usart_transmit_config(USART2, USART_TRANSMIT_ENABLE);
    usart_receive_config(USART2, USART_RECEIVE_ENABLE);
    usart_enable(USART2);
}




