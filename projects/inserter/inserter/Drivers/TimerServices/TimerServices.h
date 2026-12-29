/*
 * TimerServices.h
 *
 * Created: 15.05.2016 12:17:41
 *  Author: pasia
 */ 


#ifndef TIMERSERVICES_H_
#define TIMERSERVICES_H_

#include <avr/io.h>

class TimerServices
{
public:
	
	static void Init()
	{
		TCCR0A = 1<<WGM01;
		TCCR0B = 1<<CS01 | 1<<CS00;
		OCR0A = 116;
		TIMSK0 = 1<<OCIE0A;
	}
};



#endif /* TIMERSERVICES_H_ */