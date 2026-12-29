/*
 * State.h
 *
 * Created: 15.05.2016 14:32:05
 *  Author: pasia
 */ 


#ifndef STATE_H_
#define STATE_H_

#include "../Drivers/GPIO/Keyboard.h"

enum InputModes
{
	IM_NONE                  = 0x00,
	IM_DEL_TIME              = 0x01,
	IM_BELT_LEN              = 0x02,
	IM_PACKET_SIZE           = 0x03,
	IM_DIGITAL_FILTER        = 0x04,
	IM_INIT_IGNORED_PULSES   = 0x05,
	IM_END_IGNORED_PULSES    = 0x06,	
	IM_DECR_AMOUNT           = 0x07,
	IM_START_STOP_FLAG       = 0x08,
	IM_DECR_MODE_FLAG        = 0x09,
	IM_COUNTERS_SWAPPED_FLAG = 0x0A,
	IM_DOUBLE_CUT_MODE_FLAG  = 0x0B,
	IM_REBOOT_IGNORED_PULSES = 0x0C,
	//IM_MARKING_TIME		 = 0x0D,
	IM_ERROR_PAGES			 = 0x0D,
	IM_WORK_MODE			 = 0x0E,
};

enum WorkStates
{
	WS_IDLE      = 0x00,
	WS_SHOOTING  = 0x01,
	WS_BREAKING  = 0x02,
	WS_CUTTING   = 0x03,
	WS_RELEASING = 0x04,
	//WS_MARKING	 = 0x05,
};

enum ExpanderInputs
{
	EI_INSERT			= 0x01,
	EI_BELT				= 0x02,
	EI_DECR				= 0x04,
	EI_COLOR_DEVIATION  = 0x10, //0x17 ?
	EI_PULL_ERRORS		= 0x20, //0x16 ?
	EI_PRESS			= 0x40, // DP2 - press signal, 1 -> 0 means error
	EI_CAMERA			= 0x80, // DP3 - camera signal, 1 -> 0 means error
};

enum MachineStates
{
	MS_IDLE       = 0x00,
	MS_STARTING   = 0x01,
	MS_RUNNING    = 0x02,
	MS_FINISHING  = 0x03,
};

enum InspectionStates
{ // higher number <=> higher queue priority
	IS_IDLE					 = 0x00,
	//IS_PULL_ERRORS			 = 0x01,
	//IS_COLOR_DEVIATION_UP    = 0x02,
	//IS_COLOR_DEVIATION_DOWN  = 0x03,
	//IS_COUNTER_ACTIVE_UP	 = 0x04,
	//IS_COUNTER_ACTIVE_DOWN	 = 0x05,
	IS_PACKET_FINISHED		 = 0x01, // normal work cycle shot (WM_MIXED)
	IS_ERROR_END			 = 0x02, // shot after error_pages without error
	IS_ERROR_START			 = 0x03, // shot on DP2/DP3 error
};

#define INVALID_INPUT_VALUE 10000000

struct State
{
	// running parameters
	
	uint64_t total_pages;
	uint32_t modulo_pages;
	uint32_t removed_pages;
	uint32_t curr_packet_removed_pages;
	
	uint8_t  pulses_left_to_be_ignored;
	
	// flags and states
	
	uint16_t started                         : 1; // mode of automatic shooting
	uint16_t machine_running                 : 1;
	uint16_t input_mode                      : 4;
	uint16_t belt_waiting_for_cut            : 1;
	uint16_t work_state                      : 3;
	uint16_t last_start_button_state         : 1;
	uint16_t pulse_detection_time_valid      : 1;
	uint16_t packet_finished_time_valid      : 1;
	uint16_t insert_pressed_time_valid       : 1;
	uint16_t last_motor_starting_time_valid  : 1;
	uint16_t nothing_else_to_print           : 1;
	uint16_t current_machine_state           : 2;
	uint16_t once_cut_already                : 1;
	uint16_t counters_recently_reset         : 1;
	
	uint16_t current_inspection_state		 : 3;
	uint16_t first_queued_inspection_state	 : 3;
	uint16_t second_queued_inspection_state	 : 3;
	//uint16_t last_counter_active_state		 : 1;
	//uint16_t counter_active_state			 : 1;
	//uint16_t last_color_deviation_state	 : 1;
	//uint16_t last_pull_errors_state		 : 1;
	
	// errors (DP2/DP3) handling - outside bit fields, modified in interrupt
	
	uint8_t  error_active;                  // error window open, ends after conf->error_pages without error
	uint8_t  pages_since_last_error;
	uint8_t  packet_finished_to_be_queued;  // WM_MIXED - set in interrupt, IS_PACKET_FINISHED added to queue in main loop
	
	// time informations necessary to switch between working states
	
	uint32_t time_of_last_motor_starting;        // WS_SHOOTING  -> WS_BREAKING
	uint32_t time_of_last_breaking_starting;	 // WS_BREAKING  -> WS_IDLE
	//uint32_t time_of_last_marking_starting;	 // WS_MARKING   -> WS_IDLE
	uint32_t time_of_last_belt_shooting;         // WS_IDLE      -> WS_CUTTING
	uint8_t  pulses_counted_since_shot;          // WS_IDLE      -> WS_CUTTING
	uint32_t time_of_last_cutting_starting;      // WS_CUTTING   -> WS_RELEASING
	uint32_t time_of_last_cutting_stop;          // WS_RELEASING -> WS_IDLE
		
	uint32_t last_pulse_detection_time;     // information necessary to determine if machine is running
	uint32_t last_packet_finish_time;       // information necessary to determine if belt should be displayed
	uint32_t last_check_of_start_time;      // information necessary to determine if start/stop button status should be checked
	uint32_t time_of_insert_pressed;        // information necessary to provide manual shoot functionality
	uint32_t time_of_decr_pressed;
	uint32_t time_of_last_decr_pressed;
	uint32_t time_of_last_usart_activity[2];	
	
	// variables used for keyboard input handling
	
	uint32_t  time_of_pressing_delete_button;	
	uint8_t   last_key_pressed;
	uint32_t  temp_input_value;
	
	// variables used for buttons handling
	
	uint8_t expander_inputs;
	uint8_t last_expander_inputs;
	
	uint8_t pulses_ignored_since_reboot;
	
	State()
	{
		total_pages                     = 0;
		modulo_pages                    = 0;
		removed_pages                   = 0;
		curr_packet_removed_pages       = 0;
		
		pulses_left_to_be_ignored       = 0;		
		
		started                         = 0;
		machine_running                 = 0;
		input_mode                      = 0;
		belt_waiting_for_cut            = 0;
		work_state                      = WS_IDLE;
		last_start_button_state         = 1;
		pulse_detection_time_valid      = 0;
		packet_finished_time_valid      = 0;
		insert_pressed_time_valid       = 0;
		last_motor_starting_time_valid  = 0;
		nothing_else_to_print           = 1;	
		current_machine_state           = MS_IDLE;
		once_cut_already                = 0;
		counters_recently_reset         = 0;
		
		current_inspection_state		= IS_IDLE;
		first_queued_inspection_state	= IS_IDLE;
		second_queued_inspection_state	= IS_IDLE;
		//last_counter_active_state		= 0;
		//counter_active_state			= 0;
		
		error_active					= 0;
		pages_since_last_error			= 0;
		packet_finished_to_be_queued	= 0;
				
		time_of_last_motor_starting     = 0;
		time_of_last_breaking_starting  = 0;
		time_of_last_belt_shooting      = 0;
		pulses_counted_since_shot       = 0; 
		time_of_last_cutting_starting   = 0;
		time_of_last_cutting_stop       = 0;
		
		last_pulse_detection_time       = 0;
		last_packet_finish_time         = 0;
		last_check_of_start_time        = 0;	
		time_of_insert_pressed          = 0;
		time_of_decr_pressed            = 0;
		time_of_last_decr_pressed       = 0;
		
		time_of_pressing_delete_button  = 0;
		last_key_pressed                = K_NONE;
		temp_input_value                = INVALID_INPUT_VALUE;		
		
		expander_inputs                 = 0;
		last_expander_inputs            = 0;		
		
		pulses_ignored_since_reboot     = 0;
	}
};



#endif /* STATE_H_ */