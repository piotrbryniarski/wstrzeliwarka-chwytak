/*
 * MAX6951.cpp
 *
 * Created: 13.05.2016 04:51:20
 *  Author: pasia
 */ 

#include "MAX6951.h"
#include "../../Structures/Context.h"

extern volatile Context context;

MAX6951::MAX6951(procedure_ptr _cs_set, procedure_ptr _cs_clear)
{
	cs_set   = _cs_set;
	cs_clear = _cs_clear;
	
	disp_eights();
	write_to_register(CONFIGURATION, 1<<0 | 1<<3 | 1<<2);
	write_to_register(INTENSITY,     0x07);
	write_to_register(SCAN_LIMIT,    _8_DIG);
}

void MAX6951::write_to_register(MAX6951_registers reg, uint8_t val, uint8_t do_sleep)
{
	cs_clear();	
	
	if(do_sleep)
	{
		_delay_us(SPI_DELAY_0);	
	}	
	
	SPI::TransmitByte(reg);	
	
	if(do_sleep)
	{
		_delay_us(SPI_DELAY_1);
	}
	
	SPI::TransmitByte(val);	
	
	if(do_sleep)
	{
		_delay_us(SPI_DELAY_2);
	}
	
	cs_set();
}

void MAX6951::enable_test_mode()
{
	write_to_register(DISPLAY_TEST, 0x01);
}
void MAX6951::disable_test_mode()
{
	write_to_register(DISPLAY_TEST, 0x00);
}

uint8_t MAX6951::int_to_reg_val(uint16_t num, uint8_t it)
{
	uint8_t tmp = num % 10;

	if(tmp == 0 && it > 0 && num/10 == 0)
	{
		return CH_NONE;
	}
	else
	{
		switch(tmp)
		{
			case 0:
				return CH_0;
				break;
			case 1:
				return CH_1;
				break;
			case 2:
				return CH_2;
				break;
			case 3:
				return CH_3;
				break;
			case 4:
				return CH_4;
				break;
			case 5:
				return CH_5;
				break;
			case 6:
				return CH_6;
				break;
			case 7:
				return CH_7;
				break;
			case 8:
				return CH_8;
				break;
			case 9:
				return CH_9;
				break;
		}
	}
	
	return CH_NONE;
}

void MAX6951::red_disp_number(uint16_t num, uint8_t blinking, uint8_t leading_zeros)
{
	uint8_t reg_val;
	MAX6951_registers dest_reg = blinking ? DIGIT_3_P0 : DIGIT_3;
	
	for(uint8_t it=0; it<4; it++)
	{
		reg_val = int_to_reg_val(num, it);
		
		if(reg_val == CH_NONE && it < leading_zeros)
			reg_val = CH_0;			
		
		write_to_register((MAX6951_registers)(dest_reg - it), reg_val);
		
		if(blinking)
			write_to_register((MAX6951_registers)(DIGIT_3_P1 - it), CH_NONE);
			
		num /= 10;
	}
}
void MAX6951::green_disp_number(uint16_t num, uint8_t blinking, uint8_t leading_zeros)
{
	uint8_t reg_val;
	MAX6951_registers dest_reg = blinking ? DIGIT_7_P0 : DIGIT_7;
	
	for(uint8_t it=0; it<4; it++)
	{		
		reg_val = int_to_reg_val(num, it);
		
		if(reg_val == CH_NONE && it < leading_zeros)
			reg_val = CH_0;		

		write_to_register((MAX6951_registers)(dest_reg - it), reg_val);
		
		if(blinking)
		{			
			write_to_register((MAX6951_registers)(DIGIT_7_P1 - it), CH_NONE);
		}
		
		num /= 10;
	}
}

void MAX6951::red_disp_none()
{
	for(int it=0; it<4; it++)
		write_to_register((MAX6951_registers)(DIGIT_0 + it), CH_NONE);
}
void MAX6951::green_disp_none()
{
	for(int it=0; it<4; it++)
		write_to_register((MAX6951_registers)(DIGIT_4 + it), CH_NONE);
}

void MAX6951::green_disp_step()
{
	write_to_register(DIGIT_4, 0b00001000);
	write_to_register(DIGIT_5, 0b00001000);
	write_to_register(DIGIT_6, 0b00000101);
	write_to_register(DIGIT_7, 0b00000001);
}
void MAX6951::green_disp_belt()
{
	write_to_register(DIGIT_4, 0b00000111, 1);
	write_to_register(DIGIT_5, 0b00000001, 1);
	write_to_register(DIGIT_6, 0b00000001, 1);
	write_to_register(DIGIT_7, 0b00110001, 1);
}
void MAX6951::green_disp_packet()
{
	write_to_register(DIGIT_4, 0b00000000);
	write_to_register(DIGIT_5, 0b00000000);
	write_to_register(DIGIT_6, 0b01001001);
	write_to_register(DIGIT_7, 0b00000000);	
}
void MAX6951::green_disp_removed()
{
	write_to_register(DIGIT_4, 0b00000000);
	write_to_register(DIGIT_5, 0b00000000);
	write_to_register(DIGIT_6, 0b01001000);
	write_to_register(DIGIT_7, 0b01001001);
}
void MAX6951::green_disp_packets()
{
	write_to_register(DIGIT_4, 0b00000000);
	write_to_register(DIGIT_5, 0b01001001);
	write_to_register(DIGIT_6, 0b01001001);
	write_to_register(DIGIT_7, 0b00000000);
}
void MAX6951::green_disp_filter()
{
	write_to_register(DIGIT_4, 0b00011000);
	write_to_register(DIGIT_5, 0b00000001);
	write_to_register(DIGIT_6, 0b00000001);
	write_to_register(DIGIT_7, 0b00001100);
}
void MAX6951::green_disp_run_mode()
{
	write_to_register(DIGIT_4_P0, 0b00000001);
	write_to_register(DIGIT_5_P0, 0b00001000);
	write_to_register(DIGIT_6_P0, 0b00000001);
	write_to_register(DIGIT_7_P0, 0b00001000);
	
	write_to_register(DIGIT_4_P1, 0b00001000);
	write_to_register(DIGIT_5_P1, 0b00000001);
	write_to_register(DIGIT_6_P1, 0b00001000);
	write_to_register(DIGIT_7_P1, 0b00000001);
}
void MAX6951::green_disp_init_skipped()
{
	write_to_register(DIGIT_4, 0b00001000);
	write_to_register(DIGIT_5, 0b00001000);
	write_to_register(DIGIT_6, 0b00011100);
	write_to_register(DIGIT_7, 0b00011100);
}
void MAX6951::green_disp_end_skipped()
{
	write_to_register(DIGIT_4, 0b00011100);
	write_to_register(DIGIT_5, 0b00011100);
	write_to_register(DIGIT_6, 0b00001000);
	write_to_register(DIGIT_7, 0b00001000);
}
void MAX6951::green_disp_reboot_skipped()
{
	write_to_register(DIGIT_4, 0b00000000);
	write_to_register(DIGIT_5, 0b00001000);
	write_to_register(DIGIT_6, 0b00011100);
	write_to_register(DIGIT_7, 0b00011100);
}
void MAX6951::green_disp_start_stop_flag()
{
	write_to_register(DIGIT_4_P0, 0b01111110);
	write_to_register(DIGIT_4_P1, 0b00110000);
	
	write_to_register(DIGIT_5, 0b00001101);
	write_to_register(DIGIT_6, 0b00001001);
	write_to_register(DIGIT_7, 0b00011001);
}
void MAX6951::green_disp_decr_mode_flag()
{
	write_to_register(DIGIT_4_P0, 0b01111110);
	write_to_register(DIGIT_4_P1, 0b00110000);
	
	write_to_register(DIGIT_5, 0b01100011);
	write_to_register(DIGIT_6, 0b01001000);
	write_to_register(DIGIT_7, 0b01001001);
}
void MAX6951::green_disp_double_cut_mode_flag()
{
	write_to_register(DIGIT_4_P0, 0b01111110);
	write_to_register(DIGIT_4_P1, 0b00110000);
	
	write_to_register(DIGIT_5, 0b10001000);
	write_to_register(DIGIT_6_P0, 0b10001010);
	write_to_register(DIGIT_6_P1, 0b10101010);
	write_to_register(DIGIT_7, 0b00001000);
}
/*
void MAX6951::green_disp_marking_time()
{
	write_to_register(DIGIT_4_P0, 0b10011000);
	write_to_register(DIGIT_4_P1, 0b10000000);
	
	write_to_register(DIGIT_5_P0, 0b00001100);
	write_to_register(DIGIT_5_P1, 0b00000000);
	
	write_to_register(DIGIT_6_P0, 0b10011000);
	write_to_register(DIGIT_6_P1, 0b10000000);
	
	write_to_register(DIGIT_7_P0, 0b00001100);
	write_to_register(DIGIT_7_P1, 0b00000000);
}
*/
void MAX6951::green_disp_error_pages()
{
	write_to_register(DIGIT_4, 0b01001111); // E
	write_to_register(DIGIT_5, 0b00000101); // r
	write_to_register(DIGIT_6, 0b00000101); // r
	write_to_register(DIGIT_7, 0b00000000);
}
void MAX6951::green_disp_work_mode()
{
	write_to_register(DIGIT_4, 0b00001111); // t
	write_to_register(DIGIT_5, 0b00000101); // r
	write_to_register(DIGIT_6, 0b00111011); // y
	write_to_register(DIGIT_7, 0b00011111); // b
}
void MAX6951::green_disp_counters_swapped()
{
	write_to_register(DIGIT_4_P0, 0b01111110);		
	write_to_register(DIGIT_4_P1, 0b00110000);
	
	write_to_register(DIGIT_5, 0b00110000);
	write_to_register(DIGIT_6, 0b01101101);
	write_to_register(DIGIT_7, 0b01111001);	
}

void MAX6951::disp_zeros()
{
	for(int it=0; it<8; it++)
		write_to_register((MAX6951_registers)(DIGIT_0 + it), CH_0);
}
void MAX6951::disp_eights()
{
	for(int it=0; it<8; it++)
		write_to_register((MAX6951_registers)(DIGIT_0 + it), CH_8);
}

void MAX6951::disp_del_time(uint8_t blinking)
{
	green_disp_step();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_DEL_TIME)
		red_disp_number(context.state->temp_input_value, blinking);	
	else
		red_disp_number(context.conf->del_time, blinking);
}

void MAX6951::disp_belt_len(uint8_t blinking)
{
	green_disp_belt();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_BELT_LEN)
		red_disp_number(context.state->temp_input_value, blinking);
	else
		red_disp_number(context.conf->belt_len, blinking);
}

void MAX6951::disp_packet_size(uint8_t blinking)
{
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_PACKET_SIZE)
	{
		if(context.state->temp_input_value < 10000)
		{
			green_disp_packet();		
			red_disp_number(context.state->temp_input_value, blinking);
		}
		else
		{
			red_disp_number(  context.state->temp_input_value / 1000, blinking);
			green_disp_number(context.state->temp_input_value % 1000, blinking, 3);
		}
	}	
	else
	{
		if(context.conf->packet_size < 10000)
		{
			green_disp_packet();
			red_disp_number(context.conf->packet_size, blinking);
		}
		else
		{
			red_disp_number(  context.conf->packet_size / 1000, blinking);
			green_disp_number(context.conf->packet_size % 1000, blinking, 3);
		}
	}
}

void MAX6951::disp_modulo_pages(uint8_t blinking)
{	
	if(context.state->modulo_pages > 9999 || context.conf->packet_size > 9999)
	{
		red_disp_number(context.state->modulo_pages / 1000, blinking);
		green_disp_number(context.state->modulo_pages % 1000, blinking, 3);
	}
	else
	{
		red_disp_number(context.conf->packet_size);
		green_disp_number(context.state->modulo_pages, blinking);	
	}	
}

void MAX6951::disp_total_pages(uint8_t blinking)
{	
	red_disp_number(context.state->total_pages / 1000, blinking);	
	green_disp_number(context.state->total_pages % 1000, blinking, 3);	
}

void MAX6951::disp_digital_filter(uint8_t blinking)
{
	green_disp_filter();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_DIGITAL_FILTER)
		red_disp_number(context.state->temp_input_value, blinking);
	else
		red_disp_number(context.conf->digital_filter, blinking);
}

void MAX6951::disp_init_skipped(uint8_t blinking)
{
	green_disp_init_skipped();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_INIT_IGNORED_PULSES)
		red_disp_number(context.state->temp_input_value, blinking);
	else
		red_disp_number(context.conf->init_ignored_pulses, blinking);
}

void MAX6951::disp_end_skipped(uint8_t blinking)
{
	green_disp_end_skipped();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_END_IGNORED_PULSES)
		red_disp_number(context.state->temp_input_value, blinking);
	else
		red_disp_number(context.conf->end_ignored_pulses, blinking);
}

void MAX6951::disp_reboot_skipped(uint8_t blinking)
{
	green_disp_reboot_skipped();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_REBOOT_IGNORED_PULSES)
		red_disp_number(context.state->temp_input_value, blinking);
	else
		red_disp_number(context.conf->reboot_ignored_pulses, blinking);
}

void MAX6951::disp_start_stop_flag()
{
	green_disp_start_stop_flag();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_START_STOP_FLAG)
		red_disp_number(context.state->temp_input_value, 1);
	else
		red_disp_number(context.conf->start_stop_trigger_shoot, 1);
}

void MAX6951::disp_decr_mode_flag()
{
	green_disp_decr_mode_flag();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_DECR_MODE_FLAG)
		red_disp_number(context.state->temp_input_value, 1);
	else
		red_disp_number(context.conf->decr_holding_enabled, 1);
}

void MAX6951::disp_counter_swapped_flag()
{
	green_disp_counters_swapped();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_COUNTERS_SWAPPED_FLAG)
		red_disp_number(context.state->temp_input_value, 1);
	else
		red_disp_number(context.conf->total_modulo_counters_swapped, 1);
}

void MAX6951::disp_double_cut_mode_flag()
{
	green_disp_double_cut_mode_flag();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_DOUBLE_CUT_MODE_FLAG)
	red_disp_number(context.state->temp_input_value, 1);
	else
	red_disp_number(context.conf->double_cut_mode_enabled, 1);
}

/*
void MAX6951::disp_marking_time()
{
	green_disp_marking_time();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_MARKING_TIME)
	red_disp_number(context.state->temp_input_value, 1);
	else
	red_disp_number(context.conf->marking_time, 1);
}
*/

void MAX6951::disp_error_pages(uint8_t blinking)
{
	green_disp_error_pages();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_ERROR_PAGES)
		red_disp_number(context.state->temp_input_value, blinking);
	else
		red_disp_number(context.conf->error_pages, blinking);
}

void MAX6951::disp_work_mode()
{
	green_disp_work_mode();
	if(context.state->temp_input_value != INVALID_INPUT_VALUE && context.state->input_mode == IM_WORK_MODE)
		red_disp_number(context.state->temp_input_value, 1);
	else
		red_disp_number(context.conf->work_mode, 1);
}

void MAX6951::disp_input_removed_pages()
{
	if(context.state->temp_input_value > 9999)
	{
		red_disp_number(context.state->temp_input_value / 1000, 1);
		green_disp_number(context.state->temp_input_value % 1000, 1, 3);
	}
	else
	{
		red_disp_number(context.state->temp_input_value, 1);
		green_disp_removed();		
	}	
}

void MAX6951::disp_removed_pages()
{
	if(context.state->removed_pages > 9999)
	{
		red_disp_number(context.state->removed_pages / 1000, 0);
		green_disp_number(context.state->removed_pages % 1000, 0, 3);
	}
	else
	{
		red_disp_number(context.state->removed_pages);
		green_disp_removed();
	}	
}

void MAX6951::disp_curr_packet_removed_pages()
{
	if(context.state->curr_packet_removed_pages > 9999)
	{
		red_disp_number(context.state->curr_packet_removed_pages / 1000, 0);
		green_disp_number(context.state->curr_packet_removed_pages % 1000, 0, 3);
	}
	else
	{
		red_disp_number(context.state->curr_packet_removed_pages);
		green_disp_removed();
	}
}

void MAX6951::disp_collected_packets()
{
	uint32_t collected_packets = context.state->total_pages / context.conf->packet_size;
	
	if(collected_packets > 9999)
	{
		red_disp_number(collected_packets / 1000, 0);
		green_disp_number(collected_packets % 1000, 0, 3);
	}
	else
	{
		red_disp_number(collected_packets);
		green_disp_packets();	
	}	
}

void MAX6951::disp_belt()
{
	write_to_register(DIGIT_4, 0b00001101);
	write_to_register(DIGIT_5, 0b00001001);
	write_to_register(DIGIT_6, 0b00001001);
	write_to_register(DIGIT_7, 0b00011001);
}