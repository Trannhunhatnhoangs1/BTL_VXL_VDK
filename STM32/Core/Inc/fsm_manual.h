/*
 * fsm_manual.h
 *
 *  Created on: 9 Dec 2025
 *      Author: dell pro
 */

#ifndef INC_FSM_MANUAL_H_
#define INC_FSM_MANUAL_H_
#include "button.h"
#include "software_timer.h"
#include "led_traffic.h"
#include "lcd_i2c.h"
#include"global.h"
#include "fsm_automatic.h"
void manual_init(void);
void fsm_manual_run(void);



#endif /* INC_FSM_MANUAL_H_ */
