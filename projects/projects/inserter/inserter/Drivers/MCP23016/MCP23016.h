/*
 * MCP23016.h
 *
 * Created: 14.05.2016 08:52:06
 *  Author: pasia
 */ 


#ifndef MCP23016_H_
#define MCP23016_H_

#include "../I2C/I2C.h"
#include "../MAX6951/MAX6951.h"

enum MCP23016_registers
{
	GP0     = 0x00,
	GP1     = 0x01,
	OLAT0   = 0x02,
	OLAT1   = 0x03,
	IPOL0   = 0x04,
	IPOL1   = 0x05,
	IODIR0  = 0x06,
	IODIR1  = 0x07,
	INTCAP0 = 0x08,
	INTCAP1 = 0x09,
	IOCON0  = 0x0A,
};

class MCP23016
{
	uint8_t addr;	
	uint8_t curr_iodir1;
	uint8_t curr_gp0;

public:

	MCP23016(uint8_t _addr);	
	
	uint8_t get_start();
		
	void set_belt_as_input();
	void set_belt_as_output();
	uint8_t belt_is_output();
	
	void set_start_as_output();
	void set_start_as_input();
	
	void set_free_1();
	void clear_free_1();
	
	void set_free_2();
	void clear_free_2();
	
	void update_gp0();
	void update_iodir();
};


#endif /* MCP23016_H_ */