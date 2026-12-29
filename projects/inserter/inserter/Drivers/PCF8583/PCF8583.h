/*
 * PCF85863.h
 *
 * Created: 24.05.2016 19:29:17
 *  Author: pasia
 */ 


#ifndef PCF85863_H_
#define PCF85863_H_

#include<stdint.h>

#include "../I2C/I2C.h"

enum PCF8583_registers
{
	SECONDS = 0x02,
	MINUTES = 0x03,
	HOURS   = 0x04,
	DAYS    = 0x05,
	MONTHS  = 0x07,
	YEARS   = 0x08,
};

struct Date
{
	uint16_t year;
	uint8_t  month;
	uint8_t  day;
	uint8_t  hour;
	uint8_t  minute;
	uint8_t  second;
};

class PCF8583
{
	uint8_t addr;	
	
public:

	Date curr_time;
		
	PCF8583(uint8_t _addr);	
		
	void get_time();
	void set_time(const Date& date);
	
};



#endif /* PCF85863_H_ */