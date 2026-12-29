/*
 * MAX6951.h
 *
 * Created: 12.05.2016 21:01:06
 *  Author: pasia
 */ 


#ifndef MAX6951_H_
#define MAX6951_H_

#include "../GPIO/GPIO_operations.h"
#include "../SPI/SPI.h"

enum MAX6951_registers
{
	NO_OP           = 0x00,
	DECODE_MODE     = 0x01,
	INTENSITY       = 0x02,
	SCAN_LIMIT      = 0x03,
	CONFIGURATION   = 0x04,
	DISPLAY_TEST    = 0x07,
	DIGIT_0_P0      = 0x20,	
	DIGIT_1_P0      = 0x21,
	DIGIT_2_P0      = 0x22,
	DIGIT_3_P0      = 0x23,
	DIGIT_4_P0      = 0x24,
	DIGIT_5_P0      = 0x25,
	DIGIT_6_P0      = 0x26,
	DIGIT_7_P0      = 0x27,
	DIGIT_0_P1      = 0x40,
	DIGIT_1_P1      = 0x41,
	DIGIT_2_P1      = 0x42,
	DIGIT_3_P1      = 0x43,
	DIGIT_4_P1      = 0x44,
	DIGIT_5_P1      = 0x45,
	DIGIT_6_P1      = 0x46,
	DIGIT_7_P1      = 0x47,
	DIGIT_0         = 0x60,
	DIGIT_1         = 0x61,
	DIGIT_2         = 0x62,
	DIGIT_3         = 0x63,
	DIGIT_4         = 0x64,
	DIGIT_5         = 0x65,
	DIGIT_6         = 0x66,
	DIGIT_7         = 0x67,
};

enum MAX6951_scan_limit
{
	_1_DIG         = 0x00,	
	_2_DIG         = 0x01,
	_3_DIG         = 0x02,
	_4_DIG         = 0x03,
	_5_DIG         = 0x04,
	_6_DIG         = 0x05,
	_7_DIG         = 0x06,
	_8_DIG         = 0x07,
};

enum MAX6951_font
{
	CH_NONE = 0b00000000,
	CH_0    = 0b01111110,
	CH_1    = 0b00110000,
	CH_2    = 0b01101101,
	CH_3    = 0b01111001,
	CH_4    = 0b00110011,
	CH_5    = 0b01011011,
	CH_6    = 0b01011111,
	CH_7    = 0b01110000,
	CH_8    = 0b01111111,
	CH_9    = 0b01111011,	
};

class MAX6951
{
	procedure_ptr cs_set, cs_clear;
	
	uint8_t int_to_reg_val(uint16_t num, uint8_t it);
	
	void green_disp_step();
	void green_disp_belt();
	void green_disp_packet();
	void green_disp_removed();
	void green_disp_packets();
	void green_disp_filter();
	void green_disp_run_mode();
	void green_disp_init_skipped();
	void green_disp_end_skipped();
	void green_disp_reboot_skipped();
	void green_disp_start_stop_flag();
	void green_disp_decr_mode_flag();
	void green_disp_double_cut_mode_flag();
	void green_disp_counters_swapped();
	//void green_disp_marking_time();
	void green_disp_error_pages();
	void green_disp_work_mode();
	
public:

	MAX6951(procedure_ptr _cs_set, procedure_ptr _cs_clear);	
	
	void write_to_register(MAX6951_registers reg, uint8_t val, uint8_t do_sleep=0);
	
	void enable_test_mode();
	void disable_test_mode();
	
	void red_disp_number(uint16_t num, uint8_t blinking=0, uint8_t leading_zeros=0);
	void green_disp_number(uint16_t num, uint8_t blinking=0, uint8_t leading_zeros=0);	
	
	void red_disp_none();
	void green_disp_none();	
	
	void disp_zeros();
	void disp_eights();
	void disp_del_time(uint8_t blinking=0);
	void disp_belt_len(uint8_t blinking=0);
	void disp_packet_size(uint8_t blinking=0);
	void disp_modulo_pages(uint8_t blinking=0);
	void disp_total_pages(uint8_t blinking=0);
	void disp_digital_filter(uint8_t blinking=0);
	void disp_init_skipped(uint8_t blinking=0);
	void disp_end_skipped(uint8_t blinking=0);
	void disp_reboot_skipped(uint8_t blinking=0);
	void disp_start_stop_flag();
	void disp_decr_mode_flag();
	void disp_counter_swapped_flag();
	void disp_double_cut_mode_flag();
	void disp_input_removed_pages();
	void disp_removed_pages();
	void disp_curr_packet_removed_pages();
	void disp_collected_packets();
	//void disp_marking_time();
	void disp_error_pages(uint8_t blinking=0);
	void disp_work_mode();
	
	void disp_belt();
};



#endif /* MAX6951_H_ */