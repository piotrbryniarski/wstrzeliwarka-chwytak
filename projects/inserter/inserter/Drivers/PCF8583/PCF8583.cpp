/*
 * PCF85863.cpp
 *
 * Created: 24.05.2016 19:33:30
 *  Author: pasia
 */ 

#include "PCF8583.h"
#include "../I2C/I2C.h"
#include "../../Procedures.h"

#include "../../config.h"

PCF8583::PCF8583(uint8_t _addr)
{
	addr = _addr;				
}

void PCF8583::get_time()
{
	uint8_t tmp = I2C::read_register(RTC_ADDR, SECONDS);	
	curr_time.second = 10 * (0b111 & (tmp >> 4)) + (0b1111 & tmp);
	
	tmp = I2C::read_register(RTC_ADDR, MINUTES);
	curr_time.minute = 10 * (0b111 & (tmp >> 4)) + (0b1111 & tmp);
	
	tmp = I2C::read_register(RTC_ADDR, HOURS);
	curr_time.hour = 10 * (0b11 & (tmp >> 4)) + (0b1111 & tmp);
	
	tmp = I2C::read_register(RTC_ADDR, DAYS);
	curr_time.day = 10 * (0b11 & (tmp >> 4)) + (0b1111 & tmp);
	
	tmp = I2C::read_register(RTC_ADDR, MONTHS);
	curr_time.month = 10 * (0b1 & (tmp >> 4)) + (0b1111 & tmp);
	
	tmp = I2C::read_register(RTC_ADDR, YEARS);
	curr_time.year = 2016 + 10 * (tmp >> 4) + (0b1111 & tmp);
}

void PCF8583::set_time(const Date& date)
{	
	uint8_t year = (date.year - 2016) % 100;
	
	I2C::write_register(RTC_ADDR, YEARS,  ((year / 10) << 4 ) + year % 10);	
	I2C::write_register(RTC_ADDR, MONTHS,  ((date.month  / 10) << 4) + date.month  % 10);	
	I2C::write_register(RTC_ADDR, DAYS,    ((date.day    / 10) << 4) + date.day    % 10);	
	I2C::write_register(RTC_ADDR, HOURS,   ((date.hour   / 10) << 4) + date.hour   % 10);	
	I2C::write_register(RTC_ADDR, MINUTES, ((date.minute / 10) << 4) + date.minute % 10);	
	I2C::write_register(RTC_ADDR, SECONDS, ((date.second / 10) << 4) + date.second % 10);
}

