/**
********************************************************************************
* @date         : 2022-11-16
* @file         : global.c
* @target       : GD32F103RET6
* @author       : Liefliu
* @brief        : 舵机控制 
* @version      : V1.0.0
* @property     :
* @exception    :
* @copyright    :?2022 AnHui Xinjie Intelligent  Technology Co., LTD
********************************************************************************
**/

#include "global.h"


duoji_t duoji_doing[DJ_NUM];
/**
* @brief      : 舵机初始位置设置
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/

void tb_global_init(void) {
	int i;
	for(i=0;i<DJ_NUM;i++) {
		duoji_doing[i].aim = 1500;
		duoji_doing[i].cur = 1500;
		duoji_doing[i].inc = 0;
	}
	return;
}


uint16_t str_contain_str(unsigned char *str, unsigned char *str2) {
	unsigned char *str_temp, *str_temp2;
	str_temp = str;
	str_temp2 = str2;
	while(*str_temp) {
		if(*str_temp == *str_temp2) {
			while(*str_temp2) {
				if(*str_temp++ != *str_temp2++) {
					str_temp = str_temp - (str_temp2-str2) + 1;
					str_temp2 = str2;
					break;
				}	
			}
			if(!*str_temp2) {
				return (str_temp-str);
			}
			
		} else {
			str_temp++;
		}
	}
	return 0;
}


void selection_sort(int *a, int len) {
    int i,j,mi,t;
    for(i=0;i<len-1;i++) {
        mi = i;
        for(j=i+1;j<len;j++) {
            if(a[mi] > a[j]) {
                mi = j;    
            }    
        }    
		
        if(mi != i) {
            t = a[mi];
            a[mi] = a[i];
            a[i] = t;    
        }
    }
}

/**
* @brief      : 取绝对值
				
* @param[in]  : None
* @param[out] : None
* @return     : None
**/
float abs_float(float value) 
{
	if(value>0) {
		return value;
	}
	return (-value);
}
