#include <xc.h>
#include "../../SERVICES/STD_TYPES.h"
#include "../../SERVICES/BIT_MATH.h"
#include "../GPIO/GPIO_interface.h"
#include "EXT_INT_interface.h"
#include "EXT_INT_private.h"

static void (*EXTI0_CallBack)(void) = NULL_PTR;
static void (*TMR0_CallBack)(void) = NULL_PTR;

void EXT_INT0_Init(void) {
    GPIO_SetPinDirection(GPIO_PORTB, GPIO_PIN0, GPIO_INPUT);
    CLR_BIT(OPTION_REG, INTEDG); // Falling edge (for button to ground)
    CLR_BIT(INTCON, INTF);
}

void EXT_INT0_Enable(void) {
    SET_BIT(INTCON, INTE);
    SET_BIT(INTCON, GIE);
}

void EXT_INT0_SetCallback(void (*LocalPtr)(void)) {
    EXTI0_CallBack = LocalPtr;
}

void TMR0_Init(void) {
    CLR_BIT(OPTION_REG, T0CS); // Internal Clock
    CLR_BIT(OPTION_REG, PSA);  // Prescaler to Timer0
    SET_BIT(OPTION_REG, PS2);  // 1:256 Prescaler
    SET_BIT(OPTION_REG, PS1);
    SET_BIT(OPTION_REG, PS0);
    TMR0 = 0;
}

void TMR0_Enable(void) {
    SET_BIT(INTCON, T0IE);
    SET_BIT(INTCON, GIE);
}

void TMR0_SetCallback(void (*LocalPtr)(void)) {
    TMR0_CallBack = LocalPtr;
}

void __interrupt() ISR(void) {
    
    if (GET_BIT(INTCON, INTF) == 1) {
        if (EXTI0_CallBack != NULL_PTR) EXTI0_CallBack();
        CLR_BIT(INTCON, INTF);
    }
    
    if (GET_BIT(INTCON, T0IF) == 1) {
        if (TMR0_CallBack != NULL_PTR) TMR0_CallBack();
        CLR_BIT(INTCON, T0IF);
    }
}