/*
 * Keyboard.h
 *
 * Created: 14.05.2016 15:28:09
 *  Author: pasia
 */ 


#ifndef KEYBOARD_H_
#define KEYBOARD_H_

#include "GPIO_operations.h"
#include "../MCP23017/MCP23017.h"
#include "../../config.h"

#include <util/delay.h>

#define KEYBOARD_DELAY 100

enum Key
{
	K_0      = 0x00,
	K_1      = 0x01,
	K_2      = 0x02,
	K_3      = 0x03,
	K_4      = 0x04,
	K_5      = 0x05,
	K_6      = 0x06,
	K_7      = 0x07,
	K_8      = 0x08,
	K_9      = 0x09,
	K_C      = 0x0A,
	K_DEL    = 0x0B,
	K_ENTER  = 0x0C,
	K_DELAY  = 0x0D,
	K_LENGTH = 0x0E,
	K_PAGES  = 0x0F,
	K_NONE   = 0x10,
};

class Keyboard
{
	static MCP23017* expander;
	
public:

	static void Init(MCP23017* exp)
	{
		expander = exp;
		
		GPIO::set_r1();
		GPIO::set_r2();
		GPIO::set_r3();
		GPIO::set_r4();
	}

	static Key GetKey()
	{
		uint8_t tmp;		
		
		GPIO::clear_r1();		
		GPIO::set_r2();
		GPIO::set_r3();
		GPIO::set_r4();
		_delay_us(KEYBOARD_DELAY);
		
		tmp = I2C::read_register(EXPANDER_ADDR, GPIOA);
		if(!(tmp & 1<<4))
		{
			return K_DELAY;
		}
		if(!(tmp & 1<<5))
		{
			return K_3;
		}
		if(!(tmp & 1<<6))
		{
			return K_2;
		}
		if(!(tmp & 1<<7))
		{
			return K_1;
		}
		
		GPIO::set_r1();
		GPIO::clear_r2();				
		_delay_us(KEYBOARD_DELAY);
		
		tmp = I2C::read_register(EXPANDER_ADDR, GPIOA);
		if(!(tmp & 1<<4))
		{
			return K_LENGTH;
		}
		if(!(tmp & 1<<5))
		{
			return K_6;
		}
		if(!(tmp & 1<<6))
		{
			return K_5;
		}
		if(!(tmp & 1<<7))
		{
			return K_4;
		}				
		
		GPIO::set_r2();
		GPIO::clear_r3();		
		_delay_us(KEYBOARD_DELAY);
		
		tmp = I2C::read_register(EXPANDER_ADDR, GPIOA);
		if(!(tmp & 1<<4))
		{
			return K_PAGES;
		}
		if(!(tmp & 1<<5))
		{
			return K_9;
		}
		if(!(tmp & 1<<6))
		{
			return K_8;
		}
		if(!(tmp & 1<<7))
		{
			return K_7;
		}		
		
		GPIO::set_r3();
		GPIO::clear_r4();
		_delay_us(KEYBOARD_DELAY);
		
		tmp = I2C::read_register(EXPANDER_ADDR, GPIOA);
		if(!(tmp & 1<<4))
		{
			return K_ENTER;
		}
		if(!(tmp & 1<<5))
		{
			return K_DEL;
		}
		if(!(tmp & 1<<6))
		{
			return K_0;
		}
		if(!(tmp & 1<<7))
		{
			return K_C;
		}
		
		return K_NONE;
	}	
};



#endif /* KEYBOARD_H_ */