#include "../SERVICES/STD_TYPES.h"
#include "../HAL/LED/LED_interface.h"
#include "../MCAL/GPIO/GPIO_interface.h"
#include "../MCAL/EXT_INT/EXT_INT_interface.h"
volatile u8 Timer_Overflows = 0;
volatile u8 SW1_Press_Count = 0;
volatile u8 Blinking_Enabled = 1;

/* SW1 Logic */
void SW1_Action(void) {
    LED_Toggle(GPIO_PORTE, GPIO_PIN0); 

    TMR0 = 0;             
    Timer_Overflows = 0;  

    SW1_Press_Count++;
    if (SW1_Press_Count >= 4) {
        Blinking_Enabled = 0;           
        LED_Off(GPIO_PORTB, GPIO_PIN1); 
    }
}


void Timer_Action(void) {
    if (Blinking_Enabled == 1) {
        Timer_Overflows++;
        
        if (Timer_Overflows >= 31) {
            LED_Toggle(GPIO_PORTB, GPIO_PIN1); 
            Timer_Overflows = 0;
        }
    }
}

void main() {
    GPIO_Init();

    
    LED_Init(GPIO_PORTB, GPIO_PIN1);
    LED_Init(GPIO_PORTE, GPIO_PIN0);

   
    GPIO_SetPinDirection(GPIO_PORTB, GPIO_PIN4, GPIO_INPUT);

   
    EXT_INT0_Init();
    EXT_INT0_SetCallback(SW1_Action);

    TMR0_Init();
    TMR0_SetCallback(Timer_Action);

    
    EXT_INT0_Enable();
    TMR0_Enable();

    while (1) {
        
    }
}