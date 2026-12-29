/*
 * FM24CL64B.h
 *
 * Created: 24.05.2016 22:47:46
 *  Author: pasia
 */ 


#ifndef FM24CL64B_H_
#define FM24CL64B_H_

#include "../I2C/I2C.h"
#include "../PCF8583/PCF8583.h"
#include "../../Structures/Configuration.h"

#include <stdint.h>

enum LogCode
{
	DEVICE_RESET   = 0x00,
	COUNTERS_RESET = 0x01,	
};

struct LogEntry
{
	LogCode       log_code;
	Date          date;
	Configuration conf;	
};

#define LOG_INDEX_OFFSET   17
#define LOG_ENTRIES_OFFSET 19
#define FRAM_END           0x1FFF

#define MAX_NUM_OF_LOG_ENTRIES ((FRAM_END - LOG_ENTRIES_OFFSET) / sizeof(LogEntry))

class FM24CL64B
{
	uint8_t addr;	

	uint16_t logic_idx_to_physical_address(uint16_t logic_idx)
	{
		return LOG_ENTRIES_OFFSET + logic_idx * sizeof(LogEntry);
	}

public:

	FM24CL64B(uint8_t _addr);
	
	void write_counters();
	void read_counters();
	
	void write_log_index(uint16_t val);
	uint16_t read_log_index();
	
	void write_log_entry(const LogEntry& log_entry);
	LogEntry read_log_entry(uint16_t log_idx);
	LogEntry read_last_log_entry(uint16_t log_idx);
	
	void write_reboot_log_entry();
	void write_counters_reset_log_entry();
};



#endif /* FM24CL64B_H_ */