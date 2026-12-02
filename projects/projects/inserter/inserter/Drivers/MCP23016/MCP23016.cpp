/*
 * MCP23016.cpp
 *
 * Created: 14.05.2016 08:56:05
 *  Author: pasia
 */ 

#include "MCP23016.h"

#include "../../Procedures.h"

MCP23016::MCP23016(uint8_t _addr)
{
	addr = _addr;		
	curr_iodir1 = 0b11111111;
	I2C::read_register(addr, GP0); // dummy transfer for initiation
	I2C::write_register(addr, IODIR0, 0b11110000);	
	
	curr_gp0 = I2C::read_register(addr, GP0);
}

#define DEL_TIME 1

uint8_t MCP23016::get_start()
{	
	set_start_as_input();
	update_iodir();
	if(I2C::read_register(addr, GP1) & 1<<3)
	{
		return 1;
	}
	return 0;
}

void MCP23016::set_belt_as_output()
{
	curr_iodir1 &= ~(1<<1);
}
void MCP23016::set_belt_as_input()
{
	curr_iodir1 |= 1<<1;
}
uint8_t MCP23016::belt_is_output()
{
	if(curr_iodir1 & 1<<1)
		return 0;
	
	return 1;
}

void MCP23016::set_start_as_output()
{
	curr_iodir1 &= ~(1<<3);	
}
void MCP23016::set_start_as_input()
{
	curr_iodir1 |= 1<<3;	
}

void MCP23016::set_free_1()
{
	curr_gp0 |= 1<<3;	
}
void MCP23016::clear_free_1()
{
	curr_gp0 &= ~(1<<3);	 
}

void MCP23016::set_free_2()
{
	curr_gp0 |= 1<<2;	 
}
void MCP23016::clear_free_2()
{
	curr_gp0 &= ~(1<<2);		
}

void MCP23016::update_gp0()
{
	I2C::write_register(addr, GP0, curr_gp0);
}

void MCP23016::update_iodir()
{
	I2C::write_register(addr, IODIR1, curr_iodir1);	
}