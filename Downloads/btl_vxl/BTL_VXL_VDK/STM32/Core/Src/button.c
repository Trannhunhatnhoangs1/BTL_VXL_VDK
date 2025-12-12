
#include "button.h"

#define LONG_PRESS_TIME_COUNT       100
#define AUTO_INCREASE_TIME_COUNT    50

static int KeyReg0[BUTTON_COUNT] = {NOR_STATE, NOR_STATE, NOR_STATE, NOR_STATE};
static int KeyReg1[BUTTON_COUNT] = {NOR_STATE, NOR_STATE, NOR_STATE, NOR_STATE};
static int KeyReg2[BUTTON_COUNT] = {NOR_STATE, NOR_STATE, NOR_STATE, NOR_STATE};
static int KeyReg3[BUTTON_COUNT] = {NOR_STATE, NOR_STATE, NOR_STATE, NOR_STATE};

/* Long press detection */
static int TimeOutForKeyPress[BUTTON_COUNT] = {
    LONG_PRESS_TIME_COUNT, LONG_PRESS_TIME_COUNT,
    LONG_PRESS_TIME_COUNT, LONG_PRESS_TIME_COUNT
};
static int button_long_pressed[BUTTON_COUNT] = {0, 0, 0, 0};

/* Single press */
static int button_flag[BUTTON_COUNT] = {0, 0, 0, 0};

/* Auto-Increase */
int button_auto_increase[BUTTON_COUNT] = {0, 0, 0, 0};
static int auto_increase_counter[BUTTON_COUNT] = {0, 0, 0, 0};
static int button_is_holding[BUTTON_COUNT] = {0, 0, 0, 0};


static GPIO_TypeDef* BUTTON_PORTS[BUTTON_COUNT] = {
    BUTTON1_GPIO_Port,
    BUTTON2_GPIO_Port,
    BUTTON3_GPIO_Port,
    BUTTON4_GPIO_Port
};

static uint16_t BUTTON_PINS[BUTTON_COUNT] = {
    BUTTON1_Pin,
    BUTTON2_Pin,
    BUTTON3_Pin,
    BUTTON4_Pin
};

void button_init(void){
    for(int i = 0; i < BUTTON_COUNT; i++){
        KeyReg0[i] = KeyReg1[i] = KeyReg2[i] = KeyReg3[i] = NOR_STATE;
        TimeOutForKeyPress[i] = LONG_PRESS_TIME_COUNT;
        button_long_pressed[i] = 0;
        button_flag[i] = 0;
        button_auto_increase[i] = 0;
        auto_increase_counter[i] = 0;
        button_is_holding[i] = 0;
    }
}


static void subKeyProcess(int button_index){
    button_flag[button_index] = 1;
}


void getKeyInput(void){
    for(int i = 0; i < BUTTON_COUNT; i++){

        /* Shift registers for debounce */
        KeyReg2[i] = KeyReg1[i];
        KeyReg1[i] = KeyReg0[i];
        KeyReg0[i] = HAL_GPIO_ReadPin(BUTTON_PORTS[i], BUTTON_PINS[i]);


        if ((KeyReg1[i] == KeyReg0[i]) && (KeyReg1[i] == KeyReg2[i])){

            if (KeyReg2[i] != KeyReg3[i]) {

                KeyReg3[i] = KeyReg2[i];

                if (KeyReg3[i] == PRESSED_STATE){

                    TimeOutForKeyPress[i] = LONG_PRESS_TIME_COUNT;
                    subKeyProcess(i);
                    button_is_holding[i] = 0;
                    auto_increase_counter[i] = 0;

                } else {

                    button_long_pressed[i] = 0;
                    button_is_holding[i] = 0;
                    auto_increase_counter[i] = 0;
                    button_auto_increase[i] = 0;
                }
            }
            else {
                if (KeyReg3[i] == PRESSED_STATE) {

                    if (button_is_holding[i] == 0) {
                        /* Detect long press */
                        TimeOutForKeyPress[i]--;
                        if (TimeOutForKeyPress[i] <= 0) {
                            button_long_pressed[i] = 1;
                            button_is_holding[i] = 1;
                            auto_increase_counter[i] = AUTO_INCREASE_TIME_COUNT;
                        }
                    }
                    else {
                        auto_increase_counter[i]--;
                        if (auto_increase_counter[i] <= 0) {
                            auto_increase_counter[i] = AUTO_INCREASE_TIME_COUNT;
                            button_auto_increase[i] = 1;
                        }
                    }
                }
            }
        }
    }
}

int is_button_pressed(int i){
    if(i < 0 || i >= BUTTON_COUNT) return 0;
    if(button_flag[i]){
        button_flag[i] = 0;
        return 1;
    }
    return 0;
}

int is_button_pressed_1s(int i){
    if(i < 0 || i >= BUTTON_COUNT) return 0;
    if(button_long_pressed[i]){
        button_long_pressed[i] = 0;
        return 1;
    }
    return 0;
}

int is_button_auto_increase(int i){
    if(i < 0 || i >= BUTTON_COUNT) return 0;
    if(button_auto_increase[i]){
        button_auto_increase[i] = 0;
        return 1;
    }
    return 0;
}

int is_button_held(int i){
    if(i < 0 || i >= BUTTON_COUNT) return 0;
    return (KeyReg3[i] == PRESSED_STATE);
}
