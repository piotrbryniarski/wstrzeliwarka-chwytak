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
#include "../config.h"

enum WorkModes
{
	WM_IGNORE_ERRORS = 0x01, // errors (DP2/DP3) ignored - normal work cycle only
	WM_ERRORS_ONLY   = 0x02, // shooting only on errors - no normal work cycle
	WM_MIXED         = 0x03, // shooting on errors and on normal work cycle, shots queued
};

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
	uint16_t marking_time;			// time of inspection leds light (not used - marking disabled, kept for EEPROM layout)
	
	// service parameters
	
	uint8_t  digital_filter;        // minimal period (in ms) between pulses
	uint8_t  init_ignored_pulses;   // amount of ignored pulses during machine startup
	uint8_t  end_ignored_pulses;    // amount of subtracted pulses after machine turns off	
	
	// errors (DP2/DP3) parameters - added at the end to keep EEPROM layout
	
	uint8_t  work_mode;             // WorkModes
	uint8_t  error_pages;           // amount of pages after which error ends
	
	Configuration()
	{
		EEPROM::read_data(0, (uint8_t*)this, sizeof(Configuration));	
		
		// default values if EEPROM holds no valid data (e.g. after firmware update)
		if(work_mode < MIN_WORK_MODE_VALUE || work_mode > MAX_WORK_MODE_VALUE)
			work_mode = WM_IGNORE_ERRORS;
		if(error_pages == 0 || error_pages > MAX_ERROR_PAGES_VALUE)
			error_pages = DEFAULT_ERROR_PAGES;
	}
};

#endif /* CONFIGURATION_H_ */