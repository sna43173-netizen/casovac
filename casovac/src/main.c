#include <stdbool.h>
#include <stm8s.h>
#include "main.h"
#include "daughterboard.h"
#include "milis.h"


void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);      // taktovani MCU na 16MHz
    init_milis();

    GPIO_Init(DB_LED6_PORT, DB_LED6_PIN, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIO_Init(DB_LED1_PORT, DB_LED1_PIN, GPIO_MODE_OUT_PP_LOW_SLOW);


        TIM3_TimeBaseInit(TIM3_PRESCALER_128, 37500 - 1);   // 300ms
        TIM3_Cmd(ENABLE);   //povolí/ spustí TIM3
        TIM3_ITConfig(TIM3_IT_UPDATE, ENABLE);  //udalost UPDATE u TIM3 zpusobí přerusení
        enableInterrupts();     //globalne povoli přerušovací system
}


int main(void)
{
    uint32_t time = 0;

    init();

    while (1) {
        if (milis() - time > 555){
            time = milis();
            REVERSE(DB_LED6);
        }
        
        
    }
}

/*-------------------------------  Assert -----------------------------------*/
#include "__assert__.h"
