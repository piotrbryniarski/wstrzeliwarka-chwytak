/*
 * config.h
 *
 * Created: 14.05.2016 15:17:56
 *  Author: pasia
 */ 


#ifndef CONFIG_H_
#define CONFIG_H_

#define F_CPU    7372800UL

#define SPI_DELAY_0 20
#define SPI_DELAY_1 20
#define SPI_DELAY_2 20

// constants used for input validation

#define MAX_FLAG_VALUE                         1
#define MAX_DEL_TIME_VALUE                     150
#define MAX_BELT_LEN_VALUE                     200
#define MAX_PACKET_SIZE_VALUE                  9999999
#define MAX_DIGITAL_FILTER_VALUE               100
#define MAX_INIT_IGNORED_PULSES_VALUE          10
#define MAX_END_IGNORED_PULSES_VALUE           10
#define MAX_REBOOT_IGNORED_PULSES_VALUE        100
//#define MAX_MARKING_TIME_VALUE	               2000
#define MIN_WORK_MODE_VALUE                    1
#define MAX_WORK_MODE_VALUE                    3
#define MAX_ERROR_PAGES_VALUE                  250


#define TIME_MOD                   1000000     // maximum distinguishable amount of time [ms]
#define TIME_OF_HOLDING_DEL_BUTTON 2000        // time necessary to hold function button in order to reset counter (modulo/total) [ms]
#define MODE_3_DECR_PRESSING_TIME  1000        // time necessary to hold DECR button in order to use extended decr mode [ms]

// process parameters

#define BREAKING_TIME              50          // [ms]
#define BELT_DISPLAY_TIME          300         // [ms]
#define TIME_UNTIL_AUTO_CUT        5000        // [ms]
#define CUTTING_TIME               50          // [ms] 50      env 35
#define RELEASING_TIME             100         // [ms] 100     env 25

#define INSERT_ACTIVE_LENGTH       20          // time of inserting ribbon during holding INSERT button
#define INSERT_PAUSE_LENGTH        400         // time of pause between pulses of ribbon inserting during holding INSERT button
#define DEFAULT_ERROR_PAGES        20          // default amount of pages after which error (DP2/DP3) ends

// addresses

#define EXPANDER_ADDR 0b01000010
#define RTC_ADDR      0b10100010
#define FRAM_ADDR     0b10100100

// internal parameters

#define START_CHECKING_INTERVAL           5       // [ms]
#define TIME_TO_CONSIDER_MACHINE_IDLE     2000    // [ms]
#define TIME_OF_DISPLAYING_REMOVED_PAGES  1500    // [ms]
#define MAX_USART_MSG_LENGTH              100
#define USART_TIMEOUT                     1000    // [ms]

#endif /* CONFIG_H_ */