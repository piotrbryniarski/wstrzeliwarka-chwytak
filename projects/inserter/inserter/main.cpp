/*
 * inserter.cpp
 *
 * Created: 12.05.2016 16:37:45
 * Author : pasia
 */ 

#include "config.h"

#include <avr/interrupt.h>

#include "Drivers/GPIO/GPIO_operations.h"
#include "Drivers/GPIO/Keyboard.h"
#include "Drivers/SPI/SPI.h"
#include "Drivers/I2C/I2C.h"
#include "Drivers/USART/USART.h"
#include "Drivers/MAX6951/MAX6951.h"
#include "Drivers/MCP23017/MCP23017.h"
#include "Drivers/PCF8583/PCF8583.h"
#include "Drivers/FM24CL64B/FM24CL64B.h"
#include "Drivers/TimerServices/TimerServices.h"
#include "Structures/Configuration.h"
#include "Structures/State.h"
#include "Procedures.h"

ISR(TIMER0_COMPA_vect)
{	
	handle_timer0_int();
}

ISR(PCINT0_vect)
{	
	handle_pcint0();
}

ISR(USART0_RX_vect)
{
	USART::in_queue[0][USART::in_queue_it[0]++] = (USART_Commands)UDR0;
	context.state->time_of_last_usart_activity[0] = msec;	
}

ISR(USART0_TX_vect)
{
	transmit_scheduled_usart_byte(0);
}

ISR(USART1_RX_vect)
{	
	USART::in_queue[1][USART::in_queue_it[1]++] = (USART_Commands)UDR1;	
	context.state->time_of_last_usart_activity[1] = msec;	
}

ISR(USART1_TX_vect)
{
	transmit_scheduled_usart_byte(1);
}

int main(void)
{		
	wdt_init();	
	
	GPIO::Init();	
	TimerServices::Init();
	USART::Init();
	
	SPI::InitMaster();	
	I2C::SlowMode();		
	
	MAX6951   led(GPIO::set_cs, GPIO::clear_cs);			
	MCP23017  expander(EXPANDER_ADDR);	
	PCF8583   rtc(RTC_ADDR);
	FM24CL64B fram(FRAM_ADDR);
			
	Keyboard::Init(&expander);		
	I2C::FastMode();
	
	Configuration conf;
	State         state;
	
	context.expander = &expander;
	context.led      = &led;
	context.rtc      = &rtc;
	context.fram     = &fram;
	context.conf     = &conf;
	context.state    = &state;			
	
	sei();			
	
	fram.read_counters();
	fram.write_reboot_log_entry();		
	
	startup_procedure();
	handle_entering_service_mode();
	update_expander_inputs();
	
    while (1) 
    {			
		fram.write_counters();
		
		handle_keyboard();
		update_current_time();				
		update_expander_inputs();				
		handle_decr_button();		
		handle_belt_button();		
		handle_insert_button();
		handle_inspection_drivers();
		handle_inspection_events_queue();			
		handle_usart_command();						
		start_stop_handling();		
		determine_machine_state();				
		schedule_ignoring_pulses();											
		
		display();								
		
		GPIO::toggle_wd();
    }
}
