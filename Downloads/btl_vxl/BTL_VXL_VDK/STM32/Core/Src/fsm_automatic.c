

#include "fsm_automatic.h"
void init_automatic_mode() {

	if (Red_Counter != Green_Counter + Yellow_Counter) {
	        if(Red_Counter > Yellow_Counter)
	            Green_Counter = Red_Counter - Yellow_Counter;
	        else {
	            Red_Counter = 5; Yellow_Counter = 2; Green_Counter = 3;
	        }
	    }


	    if (TD1 == GREEN_STATE)
	    {
	    	TD2 = RED_STATE;
	        Green_tmp1  = Green_Counter;
	        Red_tmp2    = Red_Counter;

	       TrafficLight_TurnOn(RGB_tl1, GREEN_STATE);
	       TrafficLight_TurnOn(RGB_tl2, RED_STATE);
	    }
	    else
	    {
	    	TD1 = RED_STATE;
	    	TD2 = GREEN_STATE;
	        Red_tmp1    = Red_Counter;
	        Green_tmp2  = Green_Counter;
	        TrafficLight_TurnOn(RGB_tl1, RED_STATE);
	        TrafficLight_TurnOn(RGB_tl2, GREEN_STATE);
	    }
	    setTimer0(2000);
	    setTimer1(3000);
	    setTimer2(10000);
	    setTimer3(1000);
}


void fsm_automatic_run()
{
    if (system_state != NORMAL_STATE) return;

    // ====================================================
    // NÚT BẤM CHUYỂN SANG TUNNING
    // ====================================================
    if (is_button_pressed(0)) {
        system_state = TUNNING_STATE;
        setting_state = TUNNING_RED_STATE;
        Pre_Red = 2;
        is_button_pressed(1);
        is_button_pressed(2);
        setTimer0(250);
        blink = 0;
        lcd_clear_display();
        return;
    }

    // ====================================================
    //              XỬ LÝ LOGIC AUTO
    // ====================================================
    if (system_state == NORMAL_STATE) {
        if (timer2_flag) {
            timer2_flag = 0;

            // XỬ LÝ ĐÈN 1
            switch (TD1)
            {
                case RED_STATE:
                    Red_tmp1--;
                    if (Red_tmp1 <= 0) {
                    	Red_tmp1 = Red_Counter;
                        Green_tmp1 = Green_Counter;
                        TD1 = GREEN_STATE;
                        TrafficLight_TurnOn(RGB_tl1, GREEN_STATE);
                    } else {
                        TrafficLight_TurnOn(RGB_tl1, RED_STATE);
                    }
                    break;

                case GREEN_STATE:
                    Green_tmp1--;
                    if (Green_tmp1 <= 0) {
                        Green_tmp1 = Green_Counter;
                        Yellow_tmp1 = Yellow_Counter;
                        TD1 = YELLOW_STATE;
                        TrafficLight_TurnOn(RGB_tl1, YELLOW_STATE);
                    } else {
                        TrafficLight_TurnOn(RGB_tl1, GREEN_STATE);
                    }
                    break;

                case YELLOW_STATE:
                    Yellow_tmp1--;
                    if (Yellow_tmp1 <= 0) {
                        Yellow_tmp1 = Yellow_Counter;
                        Red_tmp1 = Red_Counter;
                        TD1 = RED_STATE;
                        TrafficLight_TurnOn(RGB_tl1, RED_STATE);
                    } else {
                        TrafficLight_TurnOn(RGB_tl1, YELLOW_STATE);
                    }
                    break;
            }

            // XỬ LÝ ĐÈN 2
            switch (TD2)
            {
                case RED_STATE:
                    Red_tmp2--;
                    if (Red_tmp2 <= 0) {
                        Red_tmp2 = Red_Counter;
                        Green_tmp2 = Green_Counter;
                        TD2 = GREEN_STATE;
                        TrafficLight_TurnOn(RGB_tl2, GREEN_STATE);
                    } else {
                        TrafficLight_TurnOn(RGB_tl2, RED_STATE);
                    }
                    break;

                case GREEN_STATE:
                    Green_tmp2--;
                    if (Green_tmp2 <= 0) {
                        Green_tmp2 = Green_Counter;
                        Yellow_tmp2 = Yellow_Counter;
                        TD2 = YELLOW_STATE;
                        TrafficLight_TurnOn(RGB_tl2, YELLOW_STATE);
                    } else {
                        TrafficLight_TurnOn(RGB_tl2, GREEN_STATE);
                    }
                    break;

                case YELLOW_STATE:
                    Yellow_tmp2--;
                    if (Yellow_tmp2 <= 0) {
                        Yellow_tmp2 = Yellow_Counter;
                        Red_tmp2 = Red_Counter;
                        TD2 = RED_STATE;
                        TrafficLight_TurnOn(RGB_tl2, RED_STATE);
                    } else {
                        TrafficLight_TurnOn(RGB_tl2, YELLOW_STATE);
                    }
                    break;
            }
            setTimer2(10000);
        }

        // --- PHẦN 2: XỬ LÝ MÀN HÌNH LCD  ---
        if (timer3_flag) {
            timer3_flag = 0;
            updateLCDBuffer();
            setTimer3(1000);
        }
    }
}
