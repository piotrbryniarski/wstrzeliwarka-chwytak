/*
 * bootloader.cpp
 *
 * Created: 28.05.2016 18:00:18
 * Author : pasia
 */ 

#define F_CPU 7372800UL

#include <avr/io.h>
#include <avr/boot.h>
#include <avr/pgmspace.h>
#include <avr/wdt.h>

#include <util/delay.h>

#include <stdint.h>

#define UART_TIMEOUT 500

void send_byte_to_uart(const uint8_t data);

void toggle_watchdog()
{
	PORTA ^= 1<<PORTA1;
}

void jump_to_application()
{	
	PORTB |= 1<<PORTB1;
	asm volatile ("jmp 0" "\n\t" : :);
}

uint8_t get_byte_from_uart()
{
	uint32_t time_elapsed = 0;	
	
	while( !(UCSR0A & (1<<RXC0)) )
	{
		time_elapsed++;
		_delay_ms(1);
		toggle_watchdog();
		
		if(time_elapsed > UART_TIMEOUT && !(PINA & 1<<PINA0))
		{
			jump_to_application();
		}
	}
	return UDR0;
}

void send_byte_to_uart(const uint8_t data)
{	
	while (!(UCSR0A & 1<<UDRE0));	
	UDR0 = data;
}

uint32_t get_num_of_bytes()
{
	uint32_t num_of_bytes = 0;
	
	num_of_bytes = num_of_bytes * 10 + (get_byte_from_uart() - '0');
	num_of_bytes = num_of_bytes * 10 + (get_byte_from_uart() - '0');
	num_of_bytes = num_of_bytes * 10 + (get_byte_from_uart() - '0');
	num_of_bytes = num_of_bytes * 10 + (get_byte_from_uart() - '0');
	num_of_bytes = num_of_bytes * 10 + (get_byte_from_uart() - '0');
	
	send_byte_to_uart('r');
	
	return num_of_bytes;
}

void init_spi()
{
	SPCR0 |= (1 << SPE0) | (1 << MSTR0);
	SPCR0 &= ~((1<<SPR10)|(1<<SPR00));
	SPSR0 |= 1<<SPI2X0;
}

void spi_transmit_byte(uint8_t byte)
{
	SPDR0 = byte;
	while (!(SPSR0 & (1 << SPIF0)));	
}

void switch_display_off()
{
	init_spi();
	PORTB &= ~(1<<PORTB4);
	spi_transmit_byte(0x04);
	spi_transmit_byte(0x00);
	PORTB |= 1<<PORTB4;
	PORTB &= ~(1<<PORTB4);
	spi_transmit_byte(0x07);
	spi_transmit_byte(0x00);
	PORTB |= 1<<PORTB4;
}

void init_gpio()
{
	DDRB = 1<<DDB0 | 1<<DDB1 | 1<<DDB2 | 1<<DDB3 | 1<<DDB4 | 1<<DDB5 | 1<<DDB7;
	PORTB = 1<<PORTB4 | 1<<PORTB3 | 1<<PORTB0;
	
	DDRA = 1<<DDA1;
	PORTA = 1<<PORTA0;
}

int main(void)
{   
	MCUSR = 0;
	wdt_disable();		
	
	init_gpio();			
	
	switch_display_off();		
	
	UBRR0L = 47;
	UCSR0B = (1<<RXEN0) | (1<<TXEN0);
	UCSR0C = (3<<UCSZ00);
	
	UBRR1L = 47;
	UCSR1B = (1<<RXEN1) | (1<<TXEN1);
	UCSR1C = (3<<UCSZ10);	
	
	if(get_byte_from_uart() != 'u')
		jump_to_application();
	if(get_byte_from_uart() != 'p')
		jump_to_application();	
	if(get_byte_from_uart() != 'l')
		jump_to_application();
	if(get_byte_from_uart() != 'o')
		jump_to_application();
	if(get_byte_from_uart() != 'a')
		jump_to_application();
	if(get_byte_from_uart() != 'd')
		jump_to_application();
	
	uint32_t num_of_bytes = get_num_of_bytes();
	
	eeprom_busy_wait();
	boot_spm_busy_wait();
		
	for(uint32_t page_address = 0; page_address < num_of_bytes; page_address += SPM_PAGESIZE)
	{
		for(uint16_t byte_address = 0; byte_address < SPM_PAGESIZE; byte_address+=2)
		{
			uint16_t instruction = get_byte_from_uart();			
			send_byte_to_uart('k');
			
			instruction += (uint16_t)(get_byte_from_uart() << 8);
			send_byte_to_uart('k');
			
			boot_page_fill(byte_address, instruction);
		}	
			
		boot_page_write(page_address);
		boot_spm_busy_wait();
	}
		
	boot_rww_enable();
	
	jump_to_application();    
	
}

