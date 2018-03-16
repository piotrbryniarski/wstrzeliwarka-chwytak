/*
 * Configuration.h
 *
 * Created: 15.05.2016 14:31:45
 *  Author: pasia
 */ 


#ifndef CONFIGURATION_H_
#define CONFIGURATION_H_

#include <stdint.h>

#include "../Drivers/EEPROM/EEPROM.h"

struct Configuration
{
	uint8_t  start_stop_trigger_shoot      : 1;
	uint8_t  decr_holding_enabled          : 1;
	uint8_t  total_modulo_counters_swapped : 1;
	uint8_t  double_cut_mode_enabled       : 1;
	uint8_t  del_time;
	uint16_t belt_len;
	uint32_t packet_size;
	uint8_t  reboot_ignored_pulses; // amount of pulses ignored after reboot
	uint16_t marking_time;			// time of inspection leds light
	
	// service parameters
	
	uint8_t  digital_filter;        // minimal period (in ms) between pulses
	uint8_t  init_ignored_pulses;   // amount of ignored pulses during machine startup
	uint8_t  end_ignored_pulses;    // amount of subtracted pulses after machine turns off	
	
	Configuration()
	{
		EEPROM::read_data(0, (uint8_t*)this, sizeof(Configuration));	
	}
};

#endif /* CONFIGURATION_H_ */