/*
 * UART.h
 *
 * Created: 19.05.2016 21:13:13
 *  Author: pasia
 */ 


#ifndef USART_H_
#define USART_H_

#include "../../config.h"

#include <avr/io.h>
#include <stdint.h>

enum USART_Commands
{
	UC_RESET             = 0x00,
	UC_RD_CONFIG         = 0x01,
	UC_WR_CONFIG         = 0x02,
	UC_RD_STATE          = 0x03,
	UC_RD_DATE           = 0x04,
	UC_WR_DATE           = 0x05,
	UC_RD_LAST_LOG_ENTRY = 0x06,
};

class USART
{
public:

	static uint8_t in_queue[2][MAX_USART_MSG_LENGTH];
	static uint8_t in_queue_it[2];
	
	static uint8_t out_queue[2][MAX_USART_MSG_LENGTH];
	static uint8_t out_queue_it[2];

	static void Init()
	{
		UBRR0L = 47;
		UCSR0B = (1<<RXEN0) | (1<<TXEN0) | (1<<RXCIE0) | (1<<TXCIE0);
		UCSR0C = (3<<UCSZ00);
		
		UBRR1L = 47;
		UCSR1B = (1<<RXEN1) | (1<<TXEN1) | (1<<RXCIE1) | (1<<TXCIE1);
		UCSR1C = (3<<UCSZ10);
		
		for(uint8_t q_it = 0; q_it < 2; q_it++)
		{
			for(uint8_t it = 0; it < MAX_USART_MSG_LENGTH; it++)
				in_queue[q_it][it] = 0;
				
			in_queue_it[q_it] = 0;
		}	
	}	
	
	static void transmit_byte(uint8_t data, uint8_t usart_idx)
	{	
		switch(usart_idx)
		{
			case 0:				
				while ( !( UCSR0A & (1<<UDRE0)) );
				UDR0 = data;
			break;
			case 1:				
				UDR1 = data;
			break;
			default:
			break;
		}		
	}
	
	static void transmit_data(uint8_t* data, uint16_t num_bytes, uint8_t usart_idx)
	{
		for(uint16_t i=0; i<num_bytes; i++)		
			transmit_byte(data[i], usart_idx);
	}
};



#endif /* USART_H_ */