/*
 * EEPROM.h
 *
 * Created: 19.05.2016 20:20:52
 *  Author: pasia
 */ 


#ifndef EEPROM_H_
#define EEPROM_H_

#include<avr/eeprom.h>

class EEPROM
{
public:

	static void write_byte(uint16_t addr, uint8_t data)
	{
		while(EECR & (1<<EEPE));
		EEAR = addr;
		EEDR = data;
		EECR |= (1<<EEMPE);
		EECR |= (1<<EEPE);
	}	
	
	static uint8_t read_byte(uint16_t addr)
	{
		while(EECR & (1<<EEPE));
		EEAR = addr;
		EECR |= (1<<EERE);
		return EEDR;
	}
	
	static void write_data(uint16_t addr, uint8_t* data, uint16_t num_bytes)
	{
		for(uint16_t i=0; i<num_bytes; i++)
			write_byte(addr + i, data[i]);
	}
	
	static void read_data(uint16_t addr, uint8_t* data, uint16_t num_bytes)
	{
		for(uint16_t i=0; i<num_bytes; i++)
			data[i] = read_byte(addr + i);
	}
};



#endif /* EEPROM_H_ */