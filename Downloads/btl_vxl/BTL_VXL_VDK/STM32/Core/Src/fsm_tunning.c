#include "fsm_tunning.h"


void blink_tunning_light() {
    if(system_state != TUNNING_STATE) return;

    if(timer0_flag) {
    	timer0_flag = 0;
        setTimer0(2000);
        blink = 1 - blink;
        switch(setting_state) {
            case TUNNING_RED_STATE:
                TrafficLight_Blink(RGB_tl1, RED_STATE);
                TrafficLight_Blink(RGB_tl2, RED_STATE);
                break;

            case TUNNING_YELLOW_STATE:
                TrafficLight_Blink(RGB_tl1, YELLOW_STATE);
                TrafficLight_Blink(RGB_tl2, YELLOW_STATE);
                break;

            case TUNNING_GREEN_STATE:
                TrafficLight_Blink(RGB_tl1, GREEN_STATE);
                TrafficLight_Blink(RGB_tl2, GREEN_STATE);
                break;
        }
    }
}


/**********************************************************
 *                FSM TUNNING FOR RED
 **********************************************************/
void fsm_tunning_red() {

    if(system_state == TUNNING_STATE && setting_state == TUNNING_RED_STATE) {

        // BUTTON 1 → THOÁT
        if(is_button_pressed(0)) {
            Pre_Red = Pre_Yellow = Pre_Green = 1;
            TD1 = RED_STATE;
            TD2 = GREEN_STATE;
            system_state = NORMAL_STATE;
            init_automatic_mode();
            updateLCDBuffer();
            return;
        }

        // BUTTON 2 → TĂNG GIÁ TRỊ
        if(is_button_auto_increase(1)) {
            Pre_Red++;
            if(Pre_Red >= 99) Pre_Red = 1;
        }
        else if(is_button_pressed(1)) {
            Pre_Red++;
            if(Pre_Red >= 99) Pre_Red = 1;
        }

        // BUTTON 3 → LƯU VÀ QUA STAGE TIẾP THEO
        if(is_button_pressed(2)) {
            Red_Counter = Pre_Red;
            setting_state = TUNNING_YELLOW_STATE;
            Pre_Red = 1;
        }
    }
}


/**********************************************************
 *                FSM TUNNING FOR YELLOW
 **********************************************************/
void fsm_tunning_yellow() {

    if(system_state == TUNNING_STATE && setting_state == TUNNING_YELLOW_STATE) {

        // BTN1 → THOÁT
        if(is_button_pressed(0)) {
            Pre_Red = Pre_Yellow = Pre_Green = 1;
            TD1 = RED_STATE;
            TD2 = GREEN_STATE;
            system_state = NORMAL_STATE;
            init_automatic_mode();
            updateLCDBuffer();
            return;
        }

        // BTN2 → TĂNG
        if(is_button_auto_increase(1)) {
            Pre_Yellow++;
            if(Pre_Yellow>= 99) Pre_Yellow = 1;
        }
        else if(is_button_pressed(1)) {
            Pre_Yellow++;
            if(Pre_Yellow >= 99) Pre_Yellow = 1;
        }

        // BTN3 → LƯU
        if(is_button_pressed(2)) {
            Yellow_Counter = Pre_Yellow;
            setting_state = TUNNING_GREEN_STATE;
            Pre_Yellow = 1;
        }
    }
}


/**********************************************************
 *                FSM TUNNING FOR GREEN
 **********************************************************/
void fsm_tunning_green() {

    if(system_state == TUNNING_STATE && setting_state == TUNNING_GREEN_STATE) {

        // BTN1 → THOÁT
        if(is_button_pressed(0)) {
            Pre_Red = Pre_Yellow = Pre_Green = 1;
            TD1 = RED_STATE;
            TD2 = GREEN_STATE;
            init_automatic_mode();
            system_state = NORMAL_STATE;
            return;
        }

        // BTN2 → TĂNG
        if(is_button_auto_increase(1)) {
            Pre_Green++;
            if(Pre_Green >= 99) Pre_Green = 1;
        }
        else if(is_button_pressed(1)) {
            Pre_Green++;
            if(Pre_Green >= 99) Pre_Green = 1;
        }

        // BTN3 → LƯU VÀ THOÁT
        if(is_button_pressed(2)) {
            Green_Counter = Pre_Green;
            Red_Counter = Yellow_Counter + Green_Counter;
            system_state = NORMAL_STATE;
            init_automatic_mode();
            updateLCDBuffer();
            Pre_Green = 1;
        }
    }
}


/**********************************************************
 *                      RUN
 **********************************************************/
void fsm_tunning_run() {
    if(system_state != TUNNING_STATE) return;
    blink_tunning_light();
    fsm_tunning_red();
    fsm_tunning_yellow();
    fsm_tunning_green();
    if (timer3_flag) {
           timer3_flag = 0;
           updateLCDBuffer();
           setTimer3(10000);
       }
}
