/*
 * I2C.cpp
 *
 * Created: 13.05.2016 05:50:22
 *  Author: pasia
 */ 

#include "I2C.h"
#include "../../Procedures.h"

#define BYTE_OP_DELAY       20
#define REG_OP_DELAY        20
#define MAX_NUM_OF_ATTEMPTS 3

#include <util/delay.h>

void I2C::Start(void)
{
	_delay_us(BYTE_OP_DELAY);
	TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
	while (!(TWCR & (1<<TWINT)));
	_delay_us(BYTE_OP_DELAY);
}

void I2C::Stop(void)
{
	_delay_us(BYTE_OP_DELAY);
	TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
	while ((TWCR & (1<<TWSTO)));
	_delay_us(BYTE_OP_DELAY);
}

void I2C::Write(uint8_t data)
{
	_delay_us(BYTE_OP_DELAY);
	TWDR = data;
	TWCR = (1<<TWINT) | (1<<TWEN);
	while (!(TWCR & (1<<TWINT)));
	_delay_us(BYTE_OP_DELAY);
}

uint8_t I2C::Read(uint8_t ack)
{
	_delay_us(BYTE_OP_DELAY);
	TWCR = ack
	? ((1 << TWINT) | (1 << TWEN) | (1 << TWEA))
	: ((1 << TWINT) | (1 << TWEN)) ;
	while (!(TWCR & (1<<TWINT)));
	_delay_us(BYTE_OP_DELAY);
	return TWDR;
}

void I2C::SlowMode()
{
	TWBR = 32;
	TWSR |= 1<<TWPS1 | 1<<TWPS0;
}
void I2C::FastMode()
{
	TWBR = 1;	
	TWSR |= 1<<TWPS1;
}

uint8_t I2C::read_register(uint8_t addr, uint8_t reg, uint8_t def)
{		
	uint8_t result;
	bool operation_successfull = false;
	uint8_t attempts = 0;	
	
	while(!operation_successfull && attempts < MAX_NUM_OF_ATTEMPTS)
	{		
		attempts++;
		_delay_us(REG_OP_DELAY);
		Start();
		Write(addr);
	
		if((TWSR & 0b11111000) != SLAVE_WRITE_QUERY_RESP)
		{
			Stop();
			SlowMode();			
			continue;
		}
	
		Write(reg);
		Start();
		Write(addr | 0x01);
		
		if((TWSR & 0b11111000) != SLAVE_READ_QUERY_RESP)
		{
			Stop();
			SlowMode();			
			continue;
		}
		
		result = Read(NOACK);
		Stop();
		
		operation_successfull = true;
	}
	
	FastMode();
	
	if(!operation_successfull)
	{
		return 0xFF;
	}	
	
	return result;
}

void I2C::write_register(uint8_t addr, uint8_t reg, uint8_t val)
{	
	bool operation_successfull = false;
	uint8_t attempts = 0;
	
	while(!operation_successfull && attempts < MAX_NUM_OF_ATTEMPTS)
	{		
		attempts++;
		_delay_us(REG_OP_DELAY);
		Start();
		Write(addr);
		
		if((TWSR & 0b11111000) != SLAVE_WRITE_QUERY_RESP)
		{
			Stop();
			SlowMode();
			continue;
		}
		
		Write(reg);
		Write(val);
		Stop();
		
		operation_successfull = true;
	}	
	
	FastMode();
}