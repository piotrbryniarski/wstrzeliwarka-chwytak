/*
 * SPI.h
 *
 * Created: 12.05.2016 20:50:38
 *  Author: pasia
 */ 


#ifndef SPI_H_
#define SPI_H_

#include <avr/io.h>
#include <stdint.h>

#include "../GPIO/GPIO_operations.h"

enum SPI_Prescaler
{
	val_2,
	val_4,
	val_8,
	val_16,
	val_32,
	val_64,
	val_128,
};

class SPI
{
	static SPI_Prescaler prescaler;
	
	public:

	static void InitMaster();
	static void SetPrescaler(SPI_Prescaler prescaler);
	
	static char TransmitByte(uint8_t byte);
};

#endif /* SPI_H_ */