/*
 * Logger.h
 *
 * Created: 10.08.2016 22:42:03
 *  Author: pasia
 */ 


#ifndef LOGGER_H_
#define LOGGER_H_

#include <string.h>
#include <stdio.h>
#include <stdarg.h>

#include "Drivers/USART/USART.h"

class Logger
{
	static char arr[100];
	
public:

	static void Log(const char* fmt, ...)
	{	
		va_list args;
		va_start(args, fmt);
		sprintf(arr, fmt, args);
		va_end(args);
		
		USART::transmit_data((uint8_t*)arr, strlen(arr), 0);
	}
};



#endif /* LOGGER_H_ */