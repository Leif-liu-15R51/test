/**
********************************************************************************
* @date         : 2022-11-16
* @file         : global.h
* @target       : GD32F103RET6
* @author       : Liefliu
* @brief        : 舵机控制 
* @version      : V1.0.0
* @property     :
* @exception    :
* @copyright    :?2022 AnHui Xinjie Intelligent  Technology Co., LTD
********************************************************************************
**/


#ifndef __GLOBAL_H__
#define __GLOBAL_H__
#include "gd32f10x.h"

#define DJ_NUM 8                                      //舵机的最大数目
#define UART_BUF_SIZE 1024     
extern uint8_t uart_receive_buf[UART_BUF_SIZE], uart1_get_ok, uart1_mode;

typedef struct {
	uint8_t 	valid;//有效 TODO	
	uint16_t 	aim;	//执行目标
	uint16_t 	time;	//执行时间		
	float 		cur;	//当前值
	float 		inc;	//增量	
}duoji_t;


extern duoji_t duoji_doing[DJ_NUM];
void tb_global_init(void);

float abs_float(float value);
uint16_t str_contain_str(unsigned char *str, unsigned char *str2);
void selection_sort(int *a, int len);



#endif

