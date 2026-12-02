/*
 * SPI.cpp
 *
 * Created: 12.05.2016 20:50:15
 *  Author: pasia
 */ 

#include "SPI.h"
#include "../../config.h"

#include <util/delay.h>

SPI_Prescaler SPI::prescaler = val_2;

void SPI::InitMaster()
{	
	SPCR0 |= (1 << SPE0) | (1 << MSTR0);
	
	SetPrescaler(prescaler);
}

void SPI::SetPrescaler(SPI_Prescaler prescaler)
{
	switch(prescaler)
	{
		case val_2:
		SPCR0 &= ~((1<<SPR10)|(1<<SPR00));
		SPSR0 |= 1<<SPI2X0;
		break;
		case val_4:
		SPCR0 &= ~((1<<SPR10)|(1<<SPR00));
		SPSR0 &= ~(1<<SPI2X0);
		break;
		case val_8:
		SPCR0 &= ~((1<<SPR10));
		SPCR0 |= (1<<SPR00);
		SPSR0 |= 1<<SPI2X0;
		break;
		case val_16:
		SPCR0 &= ~((1<<SPR10));
		SPCR0 |= (1<<SPR00);
		SPSR0 &= ~(1<<SPI2X0);
		break;
		case val_32:
		SPCR0 &= ~((1<<SPR00));
		SPCR0 |= (1<<SPR10);
		SPSR0 |= 1<<SPI2X0;
		break;
		case val_64:
		SPCR0 &= ~((1<<SPR00));
		SPCR0 |= (1<<SPR10);
		SPSR0 &= ~(1<<SPI2X0);
		break;
		case val_128:
		SPCR0 |= ((1<<SPR10)|(1<<SPR00));
		SPSR0 &= ~(1<<SPI2X0);
		break;
	}
	
	SPI::prescaler = prescaler;
}

uint8_t clear_spif()
{
	uint8_t dummy = SPSR0;
	dummy = SPDR0;
	SPCR0 |= (1 << SPE0) | (1 << MSTR0);
	return dummy;
}

char SPI::TransmitByte(uint8_t byte)
{	
	SPDR0 = byte;
	while (!(SPSR0 & (1 << SPIF0)));
	return SPDR0;
}