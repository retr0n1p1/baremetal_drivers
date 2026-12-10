#pragma once
#include<cstdint>

extern "C" void SysTick_Handler();

class tim{
    friend void ::SysTick_Handler(void);
    public:
        static void init() noexcept;
        static void enable() noexcept;
        static void disable() noexcept;
        static uint32_t millis() noexcept;
        static void init_72MHz() noexcept;
        static void delay(uint32_t ms) noexcept;
    private:
        static void onTick() noexcept{
            counter = counter + 1;          
        }
        static constexpr uint32_t freq = 1000U;
        static inline uint32_t cpu_f = 8000000UL;
        static inline uint32_t load = (cpu_f/freq) - 1UL;
        static inline volatile uint32_t counter = 0; 
};
