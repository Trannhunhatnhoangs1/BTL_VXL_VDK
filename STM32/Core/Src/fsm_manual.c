#include "fsm_manual.h"
#define LCD_REFRESH_RATE 25
static uint8_t lcd_counter = 0;
void manual_init(void)
{
    manual_state = MANUAL_WAIT;
}
uint8_t wait_switch_flag = 0;
/*
 * FSM MANUAL :
 * BTN4 → vào MANUAL
 * BTN2 → đổi DO↔XANH
 * BTN1 → thoát MANUAL
 */
void fsm_manual_run(void)
{
    /* ================= THOÁT MANUAL (BTN1) ================= */
    if (system_state == MANUAL_STATE && is_button_pressed(0))
    {
        system_state = NORMAL_STATE;
        manual_state = MANUAL_WAIT;
        wait_switch_flag = 0;
        init_automatic_mode();
        timer2_flag = 0;
        return;
    }

    /* ================= VÀO MANUAL (BTN4) ================= */
    if (system_state == NORMAL_STATE && is_button_pressed(3))
    {
        system_state = MANUAL_STATE;
        manual_state = MANUAL_WAIT;

        Manual_Wait_Second = 0;
        setTimer0(1000);
        wait_switch_flag = 0;

        updateLCDBuffer();
        return;
    }
    if (system_state != MANUAL_STATE) return;

    /* ====================================================== */
    /*                     MANUAL MODE                        */
    /* ====================================================== */

    switch (manual_state)
    {
        case MANUAL_WAIT:
            if (timer0_flag)
            {
                timer0_flag = 0;
                Manual_Wait_Second++;

                if (Manual_Wait_Second >= MANUAL_WAIT_TIME)
                {
                    manual_state = MANUAL_SWITCH;
                }

                setTimer0(1000);
            }
            break;
        case MANUAL_SWITCH:

            if (is_button_pressed(1) && wait_switch_flag == 0)
            {
                wait_switch_flag = 1;
                setTimer1(3000);
            }

            if (wait_switch_flag && timer1_flag)
            {
                timer1_flag = 0;
                wait_switch_flag = 0;

                if (TD1 == RED_STATE) {
                	TD1 = GREEN_STATE;
                	TD2 = RED_STATE;
                } else {
                	TD1 = RED_STATE;
                	TD2 = GREEN_STATE;
                }
            }

            break;
    }

    /* ================== Cập nhật đèn ================== */
    if (TD1 == RED_STATE)
    {
        TrafficLight_TurnOn(RGB_tl1, RED_STATE);
        TrafficLight_TurnOn(RGB_tl2, GREEN_STATE);
    }
    else
    {
        TrafficLight_TurnOn(RGB_tl1, GREEN_STATE);
        TrafficLight_TurnOn(RGB_tl2, RED_STATE);
    }

    /* ================== Cập nhật LCD ================== */
    lcd_counter++;
        if (lcd_counter >= LCD_REFRESH_RATE)
        {
            lcd_counter = 0;
            updateLCDBuffer();
        }
}
