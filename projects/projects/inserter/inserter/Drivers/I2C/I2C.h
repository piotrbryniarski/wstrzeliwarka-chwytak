/*
 * I2C.h
 *
 * Created: 13.05.2016 05:38:13
 *  Author: pasia
 */ 


#ifndef I2C_H_
#define I2C_H_

#include <avr/io.h>
#include <stdint.h>

#define ACK 1
#define NOACK 0

#define SLAVE_WRITE_QUERY_RESP 24
#define SLAVE_READ_QUERY_RESP  64

class I2C
{
public:	

	static void Start(void);
	static void Stop(void);

	static void Write(uint8_t data);
	static uint8_t Read(uint8_t ack);
	
	static void SlowMode();
	static void FastMode();
	
	static uint8_t read_register(uint8_t addr, uint8_t reg, uint8_t def=255);
	static void    write_register(uint8_t addr, uint8_t reg, uint8_t val);
	
};



#endif /* I2C_H_ */