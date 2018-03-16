typedef void(*procedure_ptr)();

#ifndef GPIO_H
#define GPIO_H

#include <avr/io.h>
#include <stdint.h>

#include "../MCP23017/MCP23017.h"

class GPIO
{	
	static void init_data_directions();
	static void init_outputs_to_default();
	static void init_pullups();
	static void init_io_interrupts();
	
public:

	static void Init();	
	
	static uint8_t get_motor();
	static void set_motor();
	static void clear_motor();

	static uint8_t get_gnd24();
	static void set_gnd24();
	static void clear_gnd24();

	static uint8_t get_cutter();
	static void set_cutter();
	static void clear_cutter();

	static uint8_t get_break();
	static void set_break();
	static void clear_break();
	
	static uint8_t get_cs();
	static void set_cs();
	static void clear_cs();
	
	static void set_drv1();
	static void clear_drv1();
	
	static void set_drv2();
	static void clear_drv2();
	
	static void set_drv3();
	static void clear_drv3();
	
	static uint8_t get_counter_active();

	static void set_r1();
	static void clear_r1();
	
	static void set_r2();
	static void clear_r2();
	
	static void set_r3();
	static void clear_r3();
	
	static void set_r4();
	static void clear_r4();
	
	static uint8_t get_pulse();
	static uint8_t get_int_exp();
	
	static void toggle_wd();
};

#endif