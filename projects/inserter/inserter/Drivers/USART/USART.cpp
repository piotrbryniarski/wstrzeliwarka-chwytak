/*
 * USART.cpp
 *
 * Created: 23.05.2016 09:47:47
 *  Author: pasia
 */ 

#include "USART.h"

uint8_t USART::in_queue[2][MAX_USART_MSG_LENGTH] = {0};
uint8_t USART::in_queue_it[2] = {0};

uint8_t USART::out_queue[2][MAX_USART_MSG_LENGTH] = {0};
uint8_t USART::out_queue_it[2] = {0};