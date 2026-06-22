#include "stm32f10x.h"                  // Device header
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "Delay.h"
#include "esp_usart.h"
#include "esp_at.h"


#define RX_BUFFER_SIZE  2048

#define RX_RESULT_OK    0
#define RX_RESULT_ERROR 1
#define RX_RESULT_FAIL  2

static uint8_t rxdata[RX_BUFFER_SIZE];
static uint32_t rxlen;
static bool rxready;
static uint8_t rxresult;

static void on_usart_received(uint8_t data)		//接收AT的回应
{
	if(!rxready)		//判断开关
	{
		return;
	}
	if(rxlen < RX_BUFFER_SIZE)	//判断数组长度是否超过上限
	{
		rxdata[rxlen++] = data;
	}
	else
	{
		rxresult = RX_RESULT_FAIL;
		rxready = false;
		return;
	}
	if(data == '\n')
	{
		if(rxlen >= 2 && rxdata[rxlen -2] == '\r') //判断前一个字节是否以\r结尾
		{
			if(rxlen >= 4 && rxdata[rxlen - 4] == 'O' &&rxdata[rxlen - 3] == 'K')
			{	
				//判断是否以/ok/r/n结尾，这是AT回应格式
				rxresult = RX_RESULT_OK;
				rxready = false;
			}
			else if (rxlen >= 7 && 
                     rxdata[rxlen - 7] == 'E' && rxdata[rxlen - 6] == 'R' && 
                     rxdata[rxlen - 5] == 'R' && rxdata[rxlen - 4] == 'O' && 
                     rxdata[rxlen - 3] == 'R')
			{
				rxresult = RX_RESULT_ERROR;
				rxready = false;
			}
		}
	}
}
	
bool esp_at_init(void)
{
	rxready = false;
	
	esp_usart_init();
	esp_usart_receive_register(on_usart_received);
	
	return esp_at_reset();
}

bool esp_at_send_command(const char *cmd,const char **rsp,uint32_t *length,uint32_t timeout)
{
	rxlen = 0;
	rxready = true;			//打开接收开关；
	rxresult = RX_RESULT_FAIL;
	
	esp_usart_write_string(cmd);
	esp_usart_write_string("\r\n");
	
	while(rxready && timeout--) //等待接收开关关闭
	{
		Delay_ms(1);
	}
	rxready = false;
	
	if(rsp)
	{
		*rsp = (const char *)rxdata;
	}
	if(length)
	{
		*length = rxlen;
	}
	return rxresult == RX_RESULT_OK; //进行比较，返回bool值
}

bool esp_at_send_data(const uint8_t *data, uint32_t length)
{
    esp_usart_write_data((uint8_t *)data, length);

    return true;
}

bool esp_at_reset(void)
{
	if(!esp_at_send_command("AT+RESTORE",NULL,NULL,1000))
	{
		return false;
	}
	Delay_ms(2000);
	if(!esp_at_send_command("ATE0",NULL,NULL,1000))
	{
		return false;
	}
	if(!esp_at_send_command("AT+SYSSTORE=0",NULL,NULL,1000))
	{
		return false;
	}
	return true;
}

bool esp_at_wifi_init(void)
{
    // 设置为station模式
    if (!esp_at_send_command("AT+CWMODE=1", NULL, NULL, 1000))
    {
        return false;
    }
	if (!esp_at_send_command("AT+RFPOWER=40", NULL, NULL, 1000))
    {
        return false;
    }

    return true;
}

bool esp_at_wifi_connect(const char *ssid,const char *pwd)
{
	char cmd[64];
	
	snprintf(cmd, sizeof(cmd), "AT+CWJAP=\"%s\",\"%s\"", ssid, pwd);
	
	if(!esp_at_send_command(cmd,NULL,NULL,10000))
	{
		return false;
	}
	return true;
}

bool esp_at_http_get(const char *url, const char **rsp, uint32_t *length, uint32_t timeout)
{
    char cmd[128];

    snprintf(cmd, sizeof(cmd), "AT+HTTPCGET=\"%s\"", url);
    if (!esp_at_send_command(cmd, rsp, length, 10000))
    {
        return false;
    }

    return true;
}

bool esp_at_sntp_init(void)
{
    // 设置为SNTP模式
    if (!esp_at_send_command("AT+CIPSNTPCFG=1,8,\"cn.ntp.org.cn\",\"ntp.sjtu.edu.cn\"", NULL, NULL, 1000))
    {
        return false;
    }

    // 查询sntp时间
    if (!esp_at_send_command("AT+CIPSNTPTIME?", NULL, NULL, 1000))
    {
        return false;
    }

    return true;
}

bool esp_at_time_get(uint32_t *timestamp)
{
	const char *rsp;
	uint32_t length;
	
	if(!esp_at_send_command("AT+SYSTIMESTAMP?",&rsp,&length,1000))
	{
		return false;
	}
	
	char *sts = strstr(rsp,"+SYSTIMESTAMP:") + strlen("+SYSTIMESTAMP:"); //地址偏移
	
	*timestamp = atoi(sts);
	return true;
}



