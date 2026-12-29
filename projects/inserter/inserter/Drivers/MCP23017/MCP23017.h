/*
 * MCP23017.h
 *
 * Created: 14.05.2016 08:52:06
 *  Author: pasia
 */ 


#ifndef MCP23017_H_
#define MCP23017_H_

#include "../I2C/I2C.h"
#include "../MAX6951/MAX6951.h"

enum MCP23017_registers
{
	IODIRA   = 0x00,
	IODIRB   = 0x01,	
	IPOLA    = 0x02,
	IPOLB    = 0x03,
	GPINTENA = 0x04,
	GPINTENB = 0x05,
	DEFVALA  = 0x06,
	DEFVALB  = 0x07,
	INTCONA  = 0x08,
	INTCONB  = 0x09,
	IOCONA   = 0x0A,
	IOCONB   = 0x0B,
	GPPUA    = 0x0C,
	GPPUB    = 0x0D,
	INTFA    = 0x0E,
	INTFB    = 0x0F,
	INTCAPA  = 0x10,
	INTCAPB  = 0x11,
	GPIOA    = 0x12,
	GPIOB    = 0x13,
	OLATA    = 0x14,
	OLATB    = 0x15,	

};

class MCP23017
{
	uint8_t addr;	
	uint8_t curr_iodir[2];	

public:

	MCP23017(uint8_t _addr);	
	
	uint8_t get_start();
		
	void set_belt_as_input();
	void set_belt_as_output();
	uint8_t belt_is_output();
	
	void set_start_as_output();
	void set_start_as_input();	
	
	void update_iodir();
	void activate_grab();
	void deactivate_grab();
};


#endif /* MCP23017_H_ */