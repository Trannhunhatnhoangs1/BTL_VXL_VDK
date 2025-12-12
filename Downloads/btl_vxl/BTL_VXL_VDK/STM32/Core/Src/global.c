/*
 * global.c
 *
 *  Created on: 9 Dec 2025
 *      Author: dell pro
 */


#include "global.h"


uint8_t system_state  = NORMAL_STATE;
uint8_t setting_state = TUNNING_RED_STATE;
uint8_t manual_state = MANUAL_WAIT;

uint8_t TD1  = RED_STATE;
uint8_t TD2  = GREEN_STATE;

uint8_t Pre_Red    = 1;
uint8_t Pre_Yellow = 1;
uint8_t Pre_Green  = 1;

uint8_t Red_Counter    = DURATION_RED;
uint8_t Yellow_Counter = DURATION_YELLOW;
uint8_t Green_Counter  = DURATION_GREEN;

uint8_t Red_tmp1    = DURATION_RED;
uint8_t Yellow_tmp1 = DURATION_YELLOW;
uint8_t Green_tmp1  = DURATION_GREEN;

uint8_t Red_tmp2    = DURATION_RED;
uint8_t Yellow_tmp2 = DURATION_YELLOW;
uint8_t Green_tmp2  = DURATION_GREEN;

uint16_t Manual_Wait_Counter = 0;
uint8_t Manual_Wait_Second = 0;

uint8_t num1 = 0;
uint8_t num2 = 0;

uint8_t is_switch = 1;

uint8_t blink = 1;

int index_led = 0;

btn_typedef       btn[N0_OF_BUTTONS];
RGB_TrafficLight_t RGB_tl1;
RGB_TrafficLight_t RGB_tl2;
