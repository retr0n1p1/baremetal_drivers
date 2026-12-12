#include "stm32f3xx.h"
#include <cstdint>
#include "timer.h"
#include "uart.h"
#include "i2c.h"
#include "ring_buffer.h"

int main() {
    __enable_irq();

   // RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
   // GPIOB->MODER &= ~(3U << (3 * 2));
   // GPIOB->MODER |=  (1U << (3 * 2));
   // GPIOB->ODR ^= (1U << 3);
    
    tim::init_72MHz();
    tim::init();
    tim::enable();
//    uint32_t cou = 0U;

    uart::init();
//    i2c::init();
//    tim::delay(100);
//    mpu::init();
//    mpu::RawImuData data{};
    
    int32_t tmp = 0;

    while(1){
        if(uart::lineReady()){
            tmp = uart::parseInt();
            uart::writeInt(tmp+111);
            uart::write("\n");
        }
        tim::delay(100);
    }
}

