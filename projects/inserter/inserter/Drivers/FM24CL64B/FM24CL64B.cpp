/*
 * FM24CL64B.cpp
 *
 * Created: 24.05.2016 22:47:57
 *  Author: pasia
 */ 

#include "FM24CL64B.h"
#include "../../Procedures.h"


FM24CL64B::FM24CL64B(uint8_t _addr)
{
	addr = _addr;
}

void FM24CL64B::write_counters()
{
	I2C::Start();
	I2C::Write(FRAM_ADDR);
	I2C::Write(0x00);
	I2C::Write(0x00);
	
	uint8_t* ptr = (uint8_t*)context.state;
	
	for(uint8_t it = 0; it < 16; it++)
	{
		I2C::Write(*ptr);
		ptr++;
	}
	I2C::Stop();
}

void FM24CL64B::read_counters()
{
	I2C::Start();
	I2C::Write(FRAM_ADDR);
	I2C::Write(0x00);
	I2C::Write(0x00);
	
	I2C::Start();
	I2C::Write(FRAM_ADDR | 0x01);
	
	uint8_t* ptr = (uint8_t*)context.state;
	
	for(uint8_t it = 0; it < 16; it++)
	{
		if(it < 15)
		{
			*ptr = I2C::Read(ACK);	
			ptr++;
		}
		else
		{
			*ptr = I2C::Read(NOACK);
		}
		
	}
	I2C::Stop();
}

void FM24CL64B::write_log_index(uint16_t val)
{
	I2C::Start();
	I2C::Write(FRAM_ADDR);
	I2C::Write(LOG_INDEX_OFFSET >> 8);
	I2C::Write(LOG_INDEX_OFFSET % 256);
	I2C::Write(val >> 8);
	I2C::Write(val % 256);
	I2C::Stop();
}
uint16_t FM24CL64B::read_log_index()
{
	uint16_t res = 0;
	
	I2C::Start();
	I2C::Write(FRAM_ADDR);
	I2C::Write(LOG_INDEX_OFFSET >> 8);
	I2C::Write(LOG_INDEX_OFFSET % 256);
	
	I2C::Start();
	I2C::Write(FRAM_ADDR | 0x01);
	
	res = I2C::Read(ACK);
	res = (res << 8) + I2C::Read(NOACK);
	I2C::Stop();
	
	if(res >= MAX_NUM_OF_LOG_ENTRIES)
	{
		res = 0;
	}
	
	return res; 
}

void FM24CL64B::write_log_entry(const LogEntry& log_entry)
{
	uint16_t log_idx = read_log_index();
	uint16_t phys_addr = logic_idx_to_physical_address(log_idx);
	
	I2C::Start();
	I2C::Write(FRAM_ADDR);
	I2C::Write(phys_addr >> 8);
	I2C::Write(phys_addr % 256);
	
	uint8_t* ptr = (uint8_t*)&log_entry;
	
	for(uint8_t it = 0; it < sizeof(log_entry); it++)
	{
		I2C::Write(*ptr);
		ptr++;
	}
	I2C::Stop();
	
	log_idx++;
	
	if(log_idx == MAX_NUM_OF_LOG_ENTRIES)
	{
		log_idx = 0;		
	}
	
	write_log_index(log_idx);
}
LogEntry FM24CL64B::read_log_entry(uint16_t log_idx)
{
	LogEntry res;
	uint16_t phys_addr = logic_idx_to_physical_address(log_idx);
	
	I2C::Start();
	I2C::Write(FRAM_ADDR);
	I2C::Write(phys_addr >> 8);
	I2C::Write(phys_addr % 256);
	
	I2C::Start();
	I2C::Write(FRAM_ADDR | 0x01);
	
	uint8_t* ptr = (uint8_t*)&res;
	
	for(uint8_t it = 0; it < sizeof(LogEntry); it++)
	{
		if(it < (sizeof(LogEntry) - 1))
		{
			*ptr = I2C::Read(ACK);
			ptr++;
		}
		else
		{
			*ptr = I2C::Read(NOACK);
		}
		
	}
	I2C::Stop();
	
	return res;
}
LogEntry FM24CL64B::read_last_log_entry(uint16_t log_idx)
{
	uint16_t curr_log_idx = read_log_index();
	if(log_idx <= curr_log_idx)
	{
		return read_log_entry(curr_log_idx - log_idx);
	}
	else
	{
		return read_log_entry(MAX_NUM_OF_LOG_ENTRIES + curr_log_idx - log_idx);
	}
}

void FM24CL64B::write_reboot_log_entry()
{
	LogEntry log_entry;
	
	log_entry.log_code = DEVICE_RESET;
	log_entry.conf     = *context.conf;
	log_entry.date     = context.rtc->curr_time;	
	
	write_log_entry(log_entry);
}
void FM24CL64B::write_counters_reset_log_entry()
{
	LogEntry log_entry;
	
	log_entry.log_code = COUNTERS_RESET;
	log_entry.conf     = *context.conf;
	log_entry.date     = context.rtc->curr_time;
	
	write_log_entry(log_entry);
}