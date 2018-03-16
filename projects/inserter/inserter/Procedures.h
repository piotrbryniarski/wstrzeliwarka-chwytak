/*
 * Procedures.h
 *
 * Created: 15.05.2016 18:23:29
 *  Author: pasia
 */ 


#ifndef PROCEDURES_H_
#define PROCEDURES_H_

#include "Structures/Context.h"

extern volatile uint32_t msec;
extern volatile Context  context;


uint32_t time_elapsed(const uint32_t& beg_time);

void wdt_init();
void software_reset();

void handle_timer0_int();
void handle_pcint0();

void startup_procedure();
void handle_entering_service_mode();

void update_current_time();
void update_expander_inputs();
void handle_decr_button();
void handle_insert_button();
void handle_belt_button();
void handle_usart_command();
void handle_inspection_drivers();
void handle_inspection_events_queue();
void transmit_scheduled_usart_byte(uint8_t q_it);
void start_stop_handling();
void determine_machine_state();
void schedule_ignoring_pulses();
void handle_keyboard();
void display();



#endif /* PROCEDURES_H_ */