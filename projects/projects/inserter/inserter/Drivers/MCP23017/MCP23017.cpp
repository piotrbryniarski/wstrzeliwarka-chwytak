/*
 * MCP23017.cpp
 *
 * Created: 14.05.2016 08:56:05
 *  Author: pasia
 */ 

#include "MCP23017.h"

#include "../../Procedures.h"

MCP23017::MCP23017(uint8_t _addr)
{
	addr = _addr;
	curr_iodir[0] = 0b11110000;
	curr_iodir[1] = 0b11111111;
	
	uint8_t iocon[2] = {0b00000001, 0b00000001};
	
	I2C::write_register(addr, IODIRA, curr_iodir[0]);
	I2C::write_register(addr, IODIRB, curr_iodir[1]);	
	
	I2C::write_register(addr, IOCONA, iocon[0]);
	I2C::write_register(addr, IOCONB, iocon[1]);	
}

#define DEL_TIME 1

uint8_t MCP23017::get_start()
{	
	set_start_as_input();
	update_iodir();
	if(I2C::read_register(addr, GPIOB) & 1<<3)
	{
		return 1;
	}
	return 0;
}

void MCP23017::set_belt_as_output()
{
	curr_iodir[1] &= ~(1<<1);
}
void MCP23017::set_belt_as_input()
{
	curr_iodir[1] |= 1<<1;
}
uint8_t MCP23017::belt_is_output()
{
	if(curr_iodir[1] & 1<<1)
		return 0;
	
	return 1;
}

void MCP23017::set_start_as_output()
{
	curr_iodir[1] &= ~(1<<3);
}
void MCP23017::set_start_as_input()
{
	curr_iodir[1] |= 1<<3;	
}

void MCP23017::update_iodir()
{
	I2C::write_register(addr, IODIRA, curr_iodir[0]);
	I2C::write_register(addr, IODIRB, curr_iodir[1]);	
}

void MCP23017::activate_grab()
{
	curr_iodir[0] |= 1<<3;
}

void MCP23017::deactivate_grab()
{
	curr_iodir[0] &= ~(1<<3);
}
