/*
 * Procedures.cpp
 *
 * Created: 15.05.2016 18:24:27
 *  Author: pasia
 */ 

#include "config.h"
#include "Procedures.h"
#include "Drivers/GPIO/Keyboard.h"
#include "Drivers/EEPROM/EEPROM.h"
#include "Drivers/USART/USART.h"

#include <avr/wdt.h> 
#include <avr/interrupt.h>

volatile Context  context;
volatile uint32_t msec = 0;
volatile uint8_t time_belt = 0;	// ZS bezpiecznik czasowy

void wdt_init()
{
	MCUSR = 0;	
	wdt_disable();
}

void software_reset()
{	
	wdt_enable(WDTO_15MS);
	while(1);
}

// marking (inspection leds) disabled - errors are only shot through the queue
/*
void start_inspection_marking()
{
	context.state->time_of_last_marking_starting = msec;
	switch(context.state->current_inspection_state)
	{
		case IS_COUNTER_ACTIVE_UP:
			GPIO::set_drv1();
			GPIO::clear_drv2();
			GPIO::clear_drv3();
		break;
		case IS_COUNTER_ACTIVE_DOWN:
			GPIO::clear_drv1();
			GPIO::set_drv2();
			GPIO::clear_drv3();
		break;
		case IS_COLOR_DEVIATION_UP:
			GPIO::set_drv1();
			GPIO::clear_drv2();
			GPIO::set_drv3();
		break;
		case IS_COLOR_DEVIATION_DOWN:
			GPIO::clear_drv1();
			GPIO::set_drv2();
			GPIO::set_drv3();
		break;
		case IS_PULL_ERRORS:
			GPIO::clear_drv1();
			GPIO::clear_drv2();
			GPIO::set_drv3();
		break;
	}
}
*/

void handle_timer0_int()
{

	msec++;
	msec = msec % TIME_MOD;	
	
	if(!GPIO::get_motor())	time_belt = 0;		// ZS bezpiecznik czasowy
	time_belt++;								// ZS bezpiecznik czasowy
	
	switch(context.state->work_state)
	{
		case WS_SHOOTING:
			if((context.state->last_motor_starting_time_valid && time_elapsed(context.state->time_of_last_motor_starting) > context.conf->belt_len) ||
			(context.state->insert_pressed_time_valid && time_elapsed(context.state->time_of_insert_pressed) > INSERT_ACTIVE_LENGTH) || (time_belt >= context.conf->belt_len)) // ZS bezpiecznik czasowy
			{			
				context.state->work_state                     = WS_BREAKING;
				context.state->time_of_last_breaking_starting = msec;
				context.state->last_motor_starting_time_valid = 0;
			
				GPIO::clear_motor();
				GPIO::clear_break();
				//start_inspection_marking();
			}
		break;
		case WS_BREAKING:
			if(time_elapsed(context.state->time_of_last_breaking_starting) > BREAKING_TIME)
			{
				//if(context.state->current_inspection_state == IS_IDLE) context.state->work_state = WS_IDLE;
				//else context.state->work_state = WS_MARKING;
				context.state->work_state = WS_IDLE; // current_inspection_state reset in handle_inspection_events_queue
				
				context.state->time_of_last_belt_shooting = msec;
				context.state->pulses_counted_since_shot  = 0; // pytanie: co jesli markujemy dluzej niz czas do odciecia? mozliwe, ze odetniemy przed koncem markowania?
			
				if(!context.state->insert_pressed_time_valid)
				{					
					context.expander->set_belt_as_output();
					context.state->belt_waiting_for_cut = 1;
				}
			
				GPIO::set_break();
				GPIO::set_gnd24();
			}
		break;
		//case WS_MARKING:
			//if(time_elapsed(context.state->time_of_last_marking_starting) > context.conf->marking_time)
			//{
				//context.state->current_inspection_state		= IS_IDLE;
				//context.state->work_state					= WS_IDLE;
				//
				//GPIO::clear_drv1();
				//GPIO::clear_drv2();
				//GPIO::clear_drv3();
			//}
		//break;
		case WS_CUTTING:
			if(time_elapsed(context.state->time_of_last_cutting_starting) > CUTTING_TIME)
			{
				context.state->work_state = WS_RELEASING;
				context.state->time_of_last_cutting_stop = msec;
			
				GPIO::set_gnd24();
				GPIO::clear_cutter();
			}
		break;
		case WS_RELEASING:
			if(time_elapsed(context.state->time_of_last_cutting_stop) > RELEASING_TIME)
			{							
				if(context.conf->double_cut_mode_enabled && !context.state->once_cut_already)
				{
					context.state->work_state                    = WS_CUTTING;
					context.state->time_of_last_cutting_starting = msec;
					context.state->once_cut_already              = 1;
					
					GPIO::clear_gnd24();
					GPIO::set_cutter();
				}
				else
				{
					context.state->work_state       = WS_IDLE;
					context.state->once_cut_already = 0;
				}
			}
		break;
		case WS_IDLE:
			if(context.state->belt_waiting_for_cut)
			{
				if(context.conf->del_time == 0) context.conf->del_time = 1;									 // 13.03.2017 blokada del_time == 0
				if(time_elapsed(context.state->time_of_last_belt_shooting) > 1000 * context.conf->del_time ||
				context.state->pulses_counted_since_shot >= context.conf->del_time)
				{
					context.state->work_state                    = WS_CUTTING;
					context.state->belt_waiting_for_cut          = 0;
					context.state->pulses_counted_since_shot     = 0;
					context.state->time_of_last_cutting_starting = msec;
				
					context.expander->set_belt_as_input();
				
					GPIO::clear_gnd24();
					GPIO::set_cutter();
				}
			}
		break;
	}
}

void handle_pcint0()
{	
	if(!GPIO::get_pulse())
		return;
	
	if(time_elapsed(context.state->last_pulse_detection_time) > context.conf->digital_filter)
	{
		context.state->last_pulse_detection_time  = msec;
		context.state->pulse_detection_time_valid = 1;		
		
		if(context.state->belt_waiting_for_cut)
			context.state->pulses_counted_since_shot++;
		
		if(context.state->started)
		{
			if(((context.state->current_machine_state == MS_IDLE || context.state->current_machine_state == MS_STARTING )
			    && context.conf->init_ignored_pulses > 0) || context.state->pulses_left_to_be_ignored > 0)
			{
				context.state->pulses_left_to_be_ignored--;
				return;
			}
			
			if(context.state->pulses_ignored_since_reboot < context.conf->reboot_ignored_pulses)
			{
				context.state->pulses_ignored_since_reboot++;				
			}
			else
			{
				context.state->modulo_pages++;	
				
				if(context.state->error_active && context.state->pages_since_last_error < MAX_ERROR_PAGES_VALUE)
					context.state->pages_since_last_error++;
			}			
			
			context.state->total_pages++;
			
			if(context.state->modulo_pages > context.conf->packet_size)
				context.state->modulo_pages = context.state->modulo_pages % context.conf->packet_size;		
			
			if(context.state->modulo_pages == context.conf->packet_size)
			{
				// error modes - shot of normal work cycle queued (WM_MIXED) or skipped (WM_ERRORS_ONLY)
				if(context.conf->work_mode != WM_IGNORE_ERRORS)
				{
					context.state->modulo_pages              = 0;
					context.state->curr_packet_removed_pages = 0;
					
					if(context.conf->work_mode == WM_MIXED)
					{
						context.state->last_packet_finish_time    = msec;
						context.state->packet_finished_time_valid = 1;
						context.state->packet_finished_to_be_queued = 1; // added to queue in handle_inspection_events_queue
					}
					return;
				}
				
				if(context.state->belt_waiting_for_cut)
					return;
				
				context.state->work_state                     = WS_SHOOTING;
				context.state->modulo_pages                   = 0;
				context.state->curr_packet_removed_pages      = 0;
				context.state->time_of_last_motor_starting    = msec;
				context.state->last_motor_starting_time_valid = 1;
				context.state->last_packet_finish_time        = msec;
				context.state->packet_finished_time_valid     = 1;
				context.state->insert_pressed_time_valid      = 0;
				
				if(context.state->nothing_else_to_print && context.state->input_mode == IM_NONE)
					context.led->disp_belt();
				
				GPIO::clear_gnd24();
				GPIO::set_motor();
			}
		}
	}	
}

void update_last_key_if_anything_pressed()
{
	Key key = Keyboard::GetKey();
	
	if(key != K_NONE)
		context.state->last_key_pressed = key;
}

void startup_procedure()
{
	uint32_t beg_time;
	
	context.led->disp_eights();
	beg_time = msec;
	while(time_elapsed(beg_time) < 1000) { GPIO::toggle_wd(); update_last_key_if_anything_pressed(); }
	context.led->disp_zeros();
	beg_time = msec;
	while(time_elapsed(beg_time) < 1000) { GPIO::toggle_wd(); update_last_key_if_anything_pressed(); }
	context.led->disp_del_time();
	beg_time = msec;
	while(time_elapsed(beg_time) < 2000) { GPIO::toggle_wd(); update_last_key_if_anything_pressed(); }
	context.led->disp_belt_len();
	beg_time = msec;
	while(time_elapsed(beg_time) < 2000) { GPIO::toggle_wd(); update_last_key_if_anything_pressed(); }
	context.led->disp_packet_size();
	beg_time = msec;
	while(time_elapsed(beg_time) < 2000) { GPIO::toggle_wd(); update_last_key_if_anything_pressed(); }
}

void handle_entering_service_mode()
{
	switch(context.state->last_key_pressed)
	{
	case K_DELAY:
		context.state->input_mode = IM_DIGITAL_FILTER;		
	break;
	case K_1:
		context.state->input_mode = IM_INIT_IGNORED_PULSES;
	break;
	case K_9:
		context.state->input_mode = IM_END_IGNORED_PULSES;
	break;
	}
}

uint32_t time_elapsed(const uint32_t& beg_time)
{
	return beg_time <= msec ? msec - beg_time : msec + TIME_MOD - beg_time;
}

void update_current_time()
{
	context.rtc->get_time();
}

void update_expander_inputs()
{
	context.state->last_expander_inputs = context.state->expander_inputs;
	context.state->expander_inputs = I2C::read_register(EXPANDER_ADDR, GPIOB);
	//context.state->last_counter_active_state = context.state->counter_active_state;
	//context.state->counter_active_state = GPIO::get_counter_active();
}

void handle_decr_button()
{
	if(time_elapsed(context.state->time_of_last_decr_pressed) < TIME_OF_DISPLAYING_REMOVED_PAGES)
	{
		context.led->disp_curr_packet_removed_pages();
		context.state->nothing_else_to_print = 0;
	}
	
	// button just pressed
	if(!(context.state->expander_inputs & EI_DECR) && (context.state->last_expander_inputs & EI_DECR))
	{		
		context.state->time_of_last_decr_pressed = msec;
		context.led->disp_curr_packet_removed_pages();
		context.state->nothing_else_to_print = 0;
		
		if(!context.conf->decr_holding_enabled)
		{		
			if(context.state->modulo_pages > 0)
			{
				context.state->modulo_pages--;
				context.state->removed_pages++;	
				context.state->curr_packet_removed_pages++;
			}		
		}
		else
		{			
			context.state->time_of_decr_pressed = msec;						
		}		
	}		
	
	if(context.conf->decr_holding_enabled)
	{
		// button held long
		if(!(context.state->expander_inputs & EI_DECR) 
			&& time_elapsed(context.state->time_of_decr_pressed) >= MODE_3_DECR_PRESSING_TIME)		
		{
			context.state->input_mode = IM_DECR_AMOUNT;
			context.state->temp_input_value = 0;
			context.state->nothing_else_to_print = 1;
		}
	
		// button just released after short time
		if((context.state->expander_inputs & EI_DECR) 
			&& !(context.state->last_expander_inputs & EI_DECR)			
			&& time_elapsed(context.state->time_of_decr_pressed) < MODE_3_DECR_PRESSING_TIME)
		{	
			if(context.state->modulo_pages > 0)
			{
				context.state->modulo_pages--;
				context.state->removed_pages++;
				context.state->curr_packet_removed_pages++;
			}					
		}
	}
}

void handle_insert_button()
{
	if(! (context.state->expander_inputs & EI_INSERT) && context.state->last_expander_inputs & EI_INSERT)
	{
		context.expander->set_belt_as_output();	
		context.state->belt_waiting_for_cut = 1;
	}
	
	if(context.state->expander_inputs & EI_INSERT)
	{
		if((context.state->insert_pressed_time_valid == 0 
		|| time_elapsed(context.state->time_of_insert_pressed) > (INSERT_ACTIVE_LENGTH + INSERT_PAUSE_LENGTH)) 
		&& context.state->work_state == WS_IDLE && !context.state->belt_waiting_for_cut)
		{
			context.state->work_state                = WS_SHOOTING;
			context.state->insert_pressed_time_valid = 1;
			context.state->time_of_insert_pressed    = msec;			
			
			GPIO::set_motor();
			GPIO::clear_gnd24();
		}
	}
	else
	{
		if(time_elapsed(context.state->time_of_insert_pressed) > (INSERT_ACTIVE_LENGTH + INSERT_PAUSE_LENGTH))
		{
			context.state->insert_pressed_time_valid = 0;			
		}
	}
}

static bool trigger_shoot()
{
	if(context.state->belt_waiting_for_cut || context.state->work_state != WS_IDLE)
	return false;
	
	context.state->work_state                     = WS_SHOOTING;
	context.state->last_motor_starting_time_valid = 1;
	context.state->time_of_last_motor_starting    = msec;
	context.state->insert_pressed_time_valid      = 0;
	
	GPIO::clear_gnd24();
	GPIO::set_motor();
	return true;
}

void add_inspection_state_to_queue(uint16_t new_state)
{
	uint8_t sreg = SREG; // queue bit fields share bytes with fields modified in interrupts
	cli();
	
	if(context.state->first_queued_inspection_state == IS_IDLE)
	{
		context.state->first_queued_inspection_state = new_state;
	}
	// higher state number = better
	else if(context.state->first_queued_inspection_state >= context.state->second_queued_inspection_state)
	{
		if(new_state > context.state->second_queued_inspection_state)
		{
			context.state->second_queued_inspection_state = new_state;
		}
	}
	else
	{
		if(new_state > context.state->first_queued_inspection_state)
		{
			context.state->first_queued_inspection_state = context.state->second_queued_inspection_state;
			context.state->second_queued_inspection_state = new_state;
		}
	}
	
	SREG = sreg;
}

void handle_inspection_drivers()
{
	// old inspection inputs (pull errors, color deviation, counter active) disabled
	//if ( !GPIO::get_counter_active() )
	//{
	//	// pull errors
	//	if( !(context.state->expander_inputs & EI_PULL_ERRORS) && context.state->last_expander_inputs & EI_PULL_ERRORS)
	//	{
	//		add_inspection_state_to_queue(IS_PULL_ERRORS);
	//	}
	//
	//	// color deviation
	//	if( !(context.state->expander_inputs & EI_COLOR_DEVIATION) && context.state->last_expander_inputs & EI_COLOR_DEVIATION)
	//	{
	//		add_inspection_state_to_queue(IS_COLOR_DEVIATION_UP);
	//	}
	//	if( (context.state->expander_inputs & EI_COLOR_DEVIATION) && !(context.state->last_expander_inputs & EI_COLOR_DEVIATION))
	//	{
	//		add_inspection_state_to_queue(IS_COLOR_DEVIATION_DOWN);
	//	}
	//}
	//
	//// counter active
	//if( !GPIO::get_counter_active() && context.state->last_counter_active_state)
	//{
	//	add_inspection_state_to_queue(IS_COUNTER_ACTIVE_UP);
	//}
	//if( GPIO::get_counter_active() && !context.state->last_counter_active_state)
	//{
	//	add_inspection_state_to_queue(IS_COUNTER_ACTIVE_DOWN);
	//}
	
	if(context.conf->work_mode == WM_IGNORE_ERRORS || !context.state->started)
	{
		context.state->error_active = 0;
		return;
	}
	
	uint8_t sreg = SREG; // pages_since_last_error is modified in interrupt
	cli();
	
	// error: press (DP2) or camera (DP3) signal 1 -> 0
	if( (!(context.state->expander_inputs & EI_PRESS)  && context.state->last_expander_inputs & EI_PRESS) ||
	    (!(context.state->expander_inputs & EI_CAMERA) && context.state->last_expander_inputs & EI_CAMERA) )
	{
		if(!context.state->error_active)
		{
			context.state->error_active = 1;
			add_inspection_state_to_queue(IS_ERROR_START);
		}
		
		// error repeated within error window - window starts again
		context.state->pages_since_last_error = 0;
	}
	
	// no error within error_pages - error ends
	if(context.state->error_active && context.state->pages_since_last_error >= context.conf->error_pages)
	{
		context.state->error_active = 0;
		add_inspection_state_to_queue(IS_ERROR_END);
	}
	
	SREG = sreg;
}

void handle_inspection_events_queue()
{
	uint8_t sreg = SREG; // queue bit fields share bytes with fields modified in interrupts
	cli();
	
	// packet finished in interrupt (WM_MIXED)
	if(context.state->packet_finished_to_be_queued)
	{
		context.state->packet_finished_to_be_queued = 0;
		add_inspection_state_to_queue(IS_PACKET_FINISHED);
	}
	
	// queued shot finished (belt already cut) - next one can be shot
	if(context.state->current_inspection_state != IS_IDLE && context.state->work_state == WS_IDLE && !context.state->belt_waiting_for_cut)
	{
		context.state->current_inspection_state = IS_IDLE;
	}
	
	if(context.state->current_inspection_state == IS_IDLE && context.state->first_queued_inspection_state != IS_IDLE)
	{
		if(trigger_shoot())
		{
			context.state->current_inspection_state = context.state->first_queued_inspection_state;
			context.state->first_queued_inspection_state = context.state->second_queued_inspection_state;
			context.state->second_queued_inspection_state = IS_IDLE;
		}
	}
	
	SREG = sreg;
}

void handle_belt_button()
{
	if(context.expander->belt_is_output())
	return;
	
	if(!(context.state->expander_inputs & EI_BELT) && context.state->last_expander_inputs & EI_BELT)
	{
		trigger_shoot();
	}
}

void handle_usart_command()
{
	for(uint8_t q_it = 0; q_it < 2; q_it++)
	{			
		// no message received
		if(USART::in_queue_it[q_it] == 0)
		{
			continue;
		}
			
		
		// message not fully registered yet
		if(USART::in_queue_it[q_it] < (USART::in_queue[q_it][0] + 2))
		{
			continue;	
		}
	
		// connection broken during message sending
		if(time_elapsed(context.state->time_of_last_usart_activity[q_it]) > USART_TIMEOUT)
		{
			USART::in_queue_it[q_it] = 0;
			continue;
		}				
	
		switch((USART_Commands)USART::in_queue[q_it][1])
		{
		case UC_RESET:
			software_reset();
		break;
		case UC_RD_CONFIG:
			for(uint8_t idx = 0; idx<sizeof(Configuration); idx++)
				USART::out_queue[q_it][sizeof(Configuration) - idx - 1] = ((uint8_t*)context.conf)[idx];
		
			USART::out_queue_it[q_it] = sizeof(Configuration);
			transmit_scheduled_usart_byte(q_it);
		break;
		case UC_WR_CONFIG:				
			for(uint8_t idx = 0; idx<sizeof(Configuration); idx++)
				((uint8_t*)context.conf)[idx] = USART::in_queue[q_it][idx+2];
			
			EEPROM::write_data(0, (uint8_t*)context.conf, sizeof(Configuration));
		break;
		case UC_RD_STATE:
			{
				uint8_t n_bytes = sizeof(context.state->total_pages) + sizeof(context.state->modulo_pages) + sizeof(context.state->removed_pages);
			
				for(uint8_t idx = 0; idx<n_bytes; idx++)
					USART::out_queue[q_it][n_bytes - idx - 1] = ((uint8_t*)context.state)[idx];
	
				USART::out_queue_it[q_it] = n_bytes;
				transmit_scheduled_usart_byte(q_it);
			}
		break;
		case UC_RD_DATE:		
			for(uint8_t idx = 0; idx<sizeof(Date); idx++)
				USART::out_queue[q_it][sizeof(Date) - idx - 1] = ((uint8_t*)&context.rtc->curr_time)[idx];	
		
			USART::out_queue_it[q_it] = sizeof(Date);
			transmit_scheduled_usart_byte(q_it);
		break;
		case UC_WR_DATE:			
			context.rtc->set_time( *( (Date*)&USART::in_queue[q_it][2]) );
		break;
		case UC_RD_LAST_LOG_ENTRY:
			{				
				uint16_t log_idx = (USART::in_queue[q_it][2] << 8) + USART::in_queue[q_it][3];
				LogEntry log_entry = context.fram->read_last_log_entry(log_idx);			
		
				for(uint8_t idx = 0; idx<sizeof(LogEntry); idx++)
					USART::out_queue[q_it][sizeof(LogEntry) - idx - 1] = ((uint8_t*)&log_entry)[idx];
			
				USART::out_queue_it[q_it] = sizeof(LogEntry);
				transmit_scheduled_usart_byte(q_it);
			}
		break;
		}
	
		USART::in_queue_it[q_it] = 0;
	}
}

void transmit_scheduled_usart_byte(uint8_t q_it)
{	
	if(USART::out_queue_it[q_it] > 0)
	{		
		USART::transmit_byte(USART::out_queue[q_it][--USART::out_queue_it[q_it]], q_it);		
	}
}

void start_stop_handling()
{
	if(time_elapsed(context.state->last_check_of_start_time) > START_CHECKING_INTERVAL)
	{
		context.state->last_check_of_start_time = msec;
		const uint8_t curr_state = context.expander->get_start();
		
		if(curr_state == 0 && context.state->last_start_button_state == 1)
		{
			context.state->started ^= 1;
			if(context.conf->start_stop_trigger_shoot)
				trigger_shoot();
		}
		
		context.state->last_start_button_state = curr_state;
		
		if(context.state->started)
		{
			context.expander->set_start_as_output();
			context.expander->update_iodir();
		}
		
	}
}

void determine_machine_state()
{
	if(time_elapsed(context.state->last_pulse_detection_time) > TIME_TO_CONSIDER_MACHINE_IDLE)
	{
		if(context.state->machine_running)
		{
			context.state->machine_running = 0;
			context.state->current_machine_state = MS_FINISHING;
			return;
		}
		context.state->pulse_detection_time_valid = 0;
		context.state->current_machine_state = MS_IDLE;
		return;
	}
	else if(context.state->pulse_detection_time_valid)
	{				
		if(!context.state->machine_running)
		{
			context.state->machine_running = 1;
			context.state->current_machine_state = MS_STARTING;
			return;
		}		
	}
	
	context.state->current_machine_state = MS_RUNNING;	
}

void schedule_ignoring_pulses()
{
	if(!context.state->started)
		return;
	
	switch(context.state->current_machine_state)
	{
		case MS_STARTING:
			context.state->pulses_left_to_be_ignored += context.conf->init_ignored_pulses;
		break;
		case MS_FINISHING:
			context.state->modulo_pages += context.conf->end_ignored_pulses;
		
			if(context.state->modulo_pages > context.conf->packet_size)
				context.state->modulo_pages = context.conf->packet_size;
		
			context.state->total_pages -= context.conf->end_ignored_pulses;
		
			if(context.state->total_pages < 0)
				context.state->total_pages = 0;
		break;
		default:
		break;
	}
}

void handle_keyboard()
{	
	Key key = Keyboard::GetKey();
	
	if(key != K_DEL && key != K_C)
	{
		context.state->counters_recently_reset = 0;
	}
	
	if(!context.state->input_mode)
	{
		switch(key)
		{
		case K_0:
			context.state->input_mode = IM_WORK_MODE;
		break;
		case K_1:
			if(context.conf->total_modulo_counters_swapped)
				context.led->disp_modulo_pages();
			else
				context.led->disp_total_pages();
			context.state->nothing_else_to_print = 0;
		break;
		case K_2:
			context.led->disp_removed_pages();
			context.state->nothing_else_to_print = 0;
		break;
		case K_3:
			context.led->disp_collected_packets();
			context.state->nothing_else_to_print = 0;
		break;
		case K_4:
			context.state->input_mode = IM_START_STOP_FLAG;			
		break;
		case K_5:
			context.state->input_mode = IM_DECR_MODE_FLAG;			
		break;
		case K_6:
			context.state->input_mode = IM_COUNTERS_SWAPPED_FLAG;			
		break;
		case K_7:
			context.state->input_mode = IM_DOUBLE_CUT_MODE_FLAG;
		break;
		case K_8:
			context.state->input_mode = IM_REBOOT_IGNORED_PULSES;
		break;
		case K_9:
			//context.state->input_mode = IM_MARKING_TIME;
			context.state->input_mode = IM_ERROR_PAGES;
		break;
		case K_DELAY:
			context.state->input_mode = IM_DEL_TIME;
		break;
		case K_LENGTH:
			context.state->input_mode = IM_BELT_LEN;
		break;
		case K_PAGES:
			context.state->input_mode = IM_PACKET_SIZE;
		break;
		case K_C:
			if(context.state->last_key_pressed == K_NONE)			
				context.state->time_of_pressing_delete_button = msec;						
			
			if(!context.state->counters_recently_reset)
			{			
				context.led->disp_modulo_pages(1);
				context.state->nothing_else_to_print = 0;
			
				if(time_elapsed(context.state->time_of_pressing_delete_button) >= TIME_OF_HOLDING_DEL_BUTTON)
				{	
					context.state->modulo_pages = 0;
					context.state->curr_packet_removed_pages = 0;
					context.state->nothing_else_to_print = 1;
				}
			}
		break;		
		case K_DEL:		
			if(context.state->last_key_pressed == K_NONE)
				context.state->time_of_pressing_delete_button = msec;				
			
			if(!context.state->counters_recently_reset)
			{					
				context.led->disp_total_pages(1);
				context.state->nothing_else_to_print = 0;
				
				if(time_elapsed(context.state->time_of_pressing_delete_button) >= TIME_OF_HOLDING_DEL_BUTTON)
				{
					context.state->total_pages = 0;
					context.state->modulo_pages = 0;					
					context.state->removed_pages = 0;
					context.state->curr_packet_removed_pages = 0;
					context.fram->write_counters_reset_log_entry();
					
					context.state->counters_recently_reset = 1;
					context.state->nothing_else_to_print = 1;
				}
			}
		break;
		default:
			context.state->nothing_else_to_print = 1;
		break;
		}		
	}
	else
	{
		if(context.state->last_key_pressed == K_NONE) 
		{	
			uint32_t max_input_value = 10000;
			
			switch(context.state->input_mode)
			{
			case IM_PACKET_SIZE:
				max_input_value = INVALID_INPUT_VALUE;
			break;
			case IM_DECR_AMOUNT:
				max_input_value = context.state->modulo_pages;
			break;
			}
			
			if(context.state->input_mode)
			
			if(key >= K_0 && key <= K_9 && context.state->temp_input_value == INVALID_INPUT_VALUE)
			{
				context.state->temp_input_value = key;
			}					
			else if((10*context.state->temp_input_value < max_input_value) && key >= K_0 && key <= K_9)
			{				
				context.state->temp_input_value = context.state->temp_input_value * 10 + key;			
			}
			
			if(key == K_DEL && context.state->temp_input_value != INVALID_INPUT_VALUE)
			{
				context.state->temp_input_value /= 10;
			}
		}
		
		if(key == K_ENTER && context.state->temp_input_value != INVALID_INPUT_VALUE)
		{
			switch(context.state->input_mode)
			{
				case IM_DEL_TIME:
					if(context.state->temp_input_value > (context.conf->packet_size - 1)
					   || context.state->temp_input_value > MAX_DEL_TIME_VALUE 
					   || context.state->temp_input_value == 0)
						break;
				    context.conf->del_time = context.state->temp_input_value;
				break;
				case IM_BELT_LEN:
					if(context.state->temp_input_value > MAX_BELT_LEN_VALUE || context.state->temp_input_value == 0)
						break;
					context.conf->belt_len = context.state->temp_input_value;
				break;
				case IM_PACKET_SIZE:
					if(context.state->temp_input_value > MAX_PACKET_SIZE_VALUE || context.state->temp_input_value == 0)
						break;
					context.conf->packet_size = context.state->temp_input_value;
					if(context.conf->del_time >= context.conf->packet_size)
						context.conf->del_time = context.conf->packet_size - 1;
				break;
				case IM_DIGITAL_FILTER:
					if(context.state->temp_input_value > MAX_DIGITAL_FILTER_VALUE || context.state->temp_input_value == 0)
						break;
					context.conf->digital_filter = context.state->temp_input_value;
				break;
				case IM_INIT_IGNORED_PULSES:
					if(context.state->temp_input_value > MAX_INIT_IGNORED_PULSES_VALUE)
						break;
					context.conf->init_ignored_pulses = context.state->temp_input_value;
				break;
				case IM_END_IGNORED_PULSES:
					if(context.state->temp_input_value > MAX_END_IGNORED_PULSES_VALUE)
						break;
					context.conf->end_ignored_pulses = context.state->temp_input_value;
				break;			
				case IM_REBOOT_IGNORED_PULSES:
					if(context.state->temp_input_value > MAX_REBOOT_IGNORED_PULSES_VALUE)
						break;
					context.conf->reboot_ignored_pulses = context.state->temp_input_value;
				break;	
				case IM_START_STOP_FLAG:
					if(context.state->temp_input_value > MAX_FLAG_VALUE)
						break;
					context.conf->start_stop_trigger_shoot = context.state->temp_input_value;
				break;
				case IM_DECR_MODE_FLAG:
					if(context.state->temp_input_value > MAX_FLAG_VALUE)
						break;
					context.conf->decr_holding_enabled = context.state->temp_input_value;
				break;
				case IM_COUNTERS_SWAPPED_FLAG:
					if(context.state->temp_input_value > MAX_FLAG_VALUE)
						break;
					context.conf->total_modulo_counters_swapped = context.state->temp_input_value;
				break;
				case IM_DOUBLE_CUT_MODE_FLAG:
					if(context.state->temp_input_value > MAX_FLAG_VALUE)
						break;
					context.conf->double_cut_mode_enabled = context.state->temp_input_value;
				break;
				//case IM_MARKING_TIME:
					//if(context.state->temp_input_value > MAX_MARKING_TIME_VALUE)
						//break;
					//context.conf->marking_time = context.state->temp_input_value;
				//break;
				case IM_ERROR_PAGES:
					if(context.state->temp_input_value > MAX_ERROR_PAGES_VALUE || context.state->temp_input_value == 0)
						break;
					context.conf->error_pages = context.state->temp_input_value;
				break;
				case IM_WORK_MODE:
					if(context.state->temp_input_value < MIN_WORK_MODE_VALUE || context.state->temp_input_value > MAX_WORK_MODE_VALUE)
						break;
					context.conf->work_mode = context.state->temp_input_value;
				break;
				case IM_DECR_AMOUNT:
					if(context.state->modulo_pages < context.state->temp_input_value)
					{
						context.state->removed_pages += context.state->modulo_pages;
						context.state->curr_packet_removed_pages += context.state->modulo_pages;
						context.state->modulo_pages = 0;
					}
					else
					{
						context.state->removed_pages += context.state->temp_input_value;
						context.state->curr_packet_removed_pages += context.state->temp_input_value;
						context.state->modulo_pages-= context.state->temp_input_value;					
					}
					
				break;
			}
			
			EEPROM::write_data(0, (uint8_t*)context.conf, sizeof(Configuration));
		}
		
		if(key == K_C || key == K_ENTER)
		{			
			context.state->input_mode       = IM_NONE;
			context.state->temp_input_value = INVALID_INPUT_VALUE;
		}		
	}
	
	context.state->last_key_pressed = key;
}

void display()
{
	if(context.state->nothing_else_to_print)
	{
		if(context.state->packet_finished_time_valid && context.state->input_mode == IM_NONE)
		{
			if(time_elapsed(context.state->last_packet_finish_time) > BELT_DISPLAY_TIME)
			{				
				context.state->packet_finished_time_valid = 0;
			}
			else
			{				
				context.led->disp_belt();
			}
		}
		else
		{
			switch(context.state->input_mode)
			{
				case IM_DEL_TIME:
					context.led->disp_del_time(1);
				break;
				case IM_BELT_LEN:
					context.led->disp_belt_len(1);
				break;
				case IM_PACKET_SIZE:
					context.led->disp_packet_size(1);
				break;
				case IM_DIGITAL_FILTER:
					context.led->disp_digital_filter(1);
				break;
				case IM_INIT_IGNORED_PULSES:
					context.led->disp_init_skipped(1);
				break;
				case IM_END_IGNORED_PULSES:
					context.led->disp_end_skipped(1);
				break;			
				case IM_REBOOT_IGNORED_PULSES:
					context.led->disp_reboot_skipped(1);
				break;					
				case IM_DECR_AMOUNT:
					context.led->disp_input_removed_pages();
				break;
				case IM_START_STOP_FLAG:
					context.led->disp_start_stop_flag();
				break;
				case IM_DECR_MODE_FLAG:
					context.led->disp_decr_mode_flag();
				break;
				case IM_COUNTERS_SWAPPED_FLAG:
					context.led->disp_counter_swapped_flag();		
				break;
				case IM_DOUBLE_CUT_MODE_FLAG:
					context.led->disp_double_cut_mode_flag();		
				break;
				//case IM_MARKING_TIME:
					//context.led->disp_marking_time();
				//break;
				case IM_ERROR_PAGES:
					context.led->disp_error_pages(1);
				break;
				case IM_WORK_MODE:
					context.led->disp_work_mode();
				break;
				case IM_NONE:
					if(context.conf->total_modulo_counters_swapped)
					{						
						context.led->disp_total_pages();
					}
					else
					{					
						context.led->disp_modulo_pages();
					}
				break;
			}	
		}
		
	}
}
