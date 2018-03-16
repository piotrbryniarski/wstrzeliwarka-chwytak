/*
 * GPIO_operations.cpp
 *
 * Created: 12.05.2016 16:43:13
 *  Author: pasia
 */ 

#include "GPIO_operations.h"
#include "../../Procedures.h"

void GPIO::Init()
{
	init_data_directions();
	init_outputs_to_default();
	init_pullups();
	init_io_interrupts();
}

void GPIO::init_data_directions()
{	
	MCUCR |= 1<<JTD;
	MCUCR |= 1<<JTD;
	
	DDRB = 1<<DDB0 | 1<<DDB1 | 1<<DDB2 | 1<<DDB3 | 1<<DDB4 | 1<<DDB5 | 1<<DDB7;
	DDRA = 1<<DDA1 | 1<<DDA4 | 1<<DDA5 | 1<<DDA6 | 1<<DDA7;
	DDRD = 1<<DDD1 | 1<<DDD3;	
	DDRC = 1<<DDC2 | 1<<DDC3 | 1<<DDC4;	
}
void GPIO::init_outputs_to_default()
{
	GPIO::set_break();
	GPIO::set_gnd24();
	GPIO::clear_motor();
	GPIO::clear_cutter();
	GPIO::set_cs();
	
	GPIO::clear_drv1();
	GPIO::clear_drv2();
	GPIO::clear_drv3();
}
void GPIO::init_pullups()
{
	PORTA = 1<<PORTA0;	
	PORTC = 1<<PORTC5;
}

void GPIO::init_io_interrupts()
{
	PCICR = 1<<PCIE0;
	PCMSK0 = 1<<PCINT0;
}

uint8_t GPIO::get_motor()
{
	if(PINB & 1<<PORTB2)
	{
		return 1;
	}
	
	return 0;
}
void GPIO::set_motor()
{
	if(get_break())
	{
		PORTB |= 1<<PORTB2;		
	}
}
void GPIO::clear_motor()
{
	PORTB &= ~(1<<PORTB2);	
}

uint8_t GPIO::get_gnd24()
{
	if(PINB & 1<<PORTB3)
	{
		return 1;
	}
	
	return 0;
}
void GPIO::set_gnd24()
{
	PORTB |= 1<<PORTB3;
}
void GPIO::clear_gnd24()
{
	PORTB &= ~(1<<PORTB3);
}

uint8_t GPIO::get_cutter()
{
	if(PINB & 1<<PORTB1)
	{
		return 1;
	}
	
	return 0;
}
void GPIO::set_cutter()
{
	PORTB |= 1<<PORTB1;	
}
void GPIO::clear_cutter()
{
	PORTB &= ~(1<<PORTB1);	
}

uint8_t GPIO::get_break()
{
	if(PINB & 1<<PORTB0)
	{
		return 1;
	}
	
	return 0;
}
void GPIO::set_break()
{
	PORTB |= 1<<PORTB0;
}
void GPIO::clear_break()
{
	if(!get_motor())
	{
		PORTB &= ~(1<<PORTB0);
	}	
}

uint8_t GPIO::get_cs()
{
	if(PINB | 1<<PORTB4)
	{
		return 1;
	}
	
	return 0;
}
void GPIO::set_cs()
{
	PORTB |= 1<<PORTB4;
}
void GPIO::clear_cs()
{
	PORTB &= ~(1<<PORTB4);
}

void GPIO::set_drv1()
{
	PORTC |= 1<<PORTC2;
}
void GPIO::clear_drv1()
{
	PORTC &= ~(1<<PORTC2);
}


void GPIO::set_drv2()
{
	PORTC |= 1<<PORTC4;
}
void GPIO::clear_drv2()
{
	PORTC &= ~(1<<PORTC4);
}

void GPIO::set_drv3()
{
	PORTC |= 1<<PORTC3;
}
void GPIO::clear_drv3()
{
	PORTC &= ~(1<<PORTC3);
}

uint8_t GPIO::get_counter_active()
{
	if(PINC & 1<<PORTC5)
	{
		return 1;
	}

	return 0;
}

void GPIO::set_r1()
{
	PORTA |= 1<<PORTA4;
}
void GPIO::clear_r1()
{
	PORTA &= ~(1<<PORTA4);
}

void GPIO::set_r2()
{
	PORTA |= 1<<PORTA5;
}
void GPIO::clear_r2()
{
	PORTA &= ~(1<<PORTA5);
}

void GPIO::set_r3()
{
	PORTA |= 1<<PORTA6;
}
void GPIO::clear_r3()
{
	PORTA &= ~(1<<PORTA6);
}

void GPIO::set_r4()
{
	PORTA |= 1<<PORTA7;
}
void GPIO::clear_r4()
{
	PORTA &= ~(1<<PORTA7);
}

uint8_t GPIO::get_pulse()
{
	if(PINA & 1<<PINA0)
	{		
		return 1;
	}
	return 0;
}
uint8_t GPIO::get_int_exp()
{
	if(PINA & 1<<PINA2)
	{
		return 1;
	}
	return 0;
}

void GPIO::toggle_wd()
{
	PORTA ^= 1<<PORTA1;
}