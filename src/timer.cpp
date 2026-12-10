#include"timer.h"
#include"stm32f3xx.h"
#include<cstdint>

void tim::init(){
    load = (cpu_f/freq) - 1UL;
    SysTick->LOAD = load;
    SysTick->VAL = 0UL;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk;
}

void tim::init_72MHz(){
    RCC->CR |= RCC_CR_HSEON;
    while ((RCC->CR & RCC_CR_HSERDY) == 0U) {__NOP();}
    FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;
    RCC->CFGR2 &= ~RCC_CFGR2_PREDIV;
    RCC->CFGR = RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV2 |
        RCC_CFGR_PPRE2_DIV1 | RCC_CFGR_PLLSRC_HSE_PREDIV | RCC_CFGR_PLLMUL9;
    RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0U) {__NOP();}
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {__NOP();}
    SystemCoreClockUpdate();
    cpu_f = 72000000UL;
}

void tim::enable(){
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
}

void tim::disable(){
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
}

uint32_t tim::millis(){
    return counter;
}

extern "C" void SysTick_Handler(void){
    tim::onTick();
}

void tim::delay(uint32_t ms){
    const uint32_t start_time = millis();
    while((millis() - start_time) < ms){
        __WFI();
    }
}
