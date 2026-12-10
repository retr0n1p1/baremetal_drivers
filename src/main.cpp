#include "stm32f3xx.h"
#include <cstdint>
#include "timer.h"
#include "uart.h"
#include "i2c.h"

int main() {
    __enable_irq();

   // RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
   // GPIOB->MODER &= ~(3U << (3 * 2));
   // GPIOB->MODER |=  (1U << (3 * 2));
   // GPIOB->ODR ^= (1U << 3);
    
    tim::init_72MHz();
    tim::init();
    tim::enable();
    uint32_t cou = 0U;

    uart::init();
    i2c::init();
    tim::delay(100);
    mpu::init();
    mpu::RawImuData data{};

    while(1){
        if((tim::millis() - cou) >= 500U){
            cou = tim::millis();
            mpu::readRaw(data);
            uart::writeInt(static_cast<int32_t>(data.ax));
            uart::write(" | ");
            uart::writeInt(static_cast<int32_t>(data.ay));
            uart::write(" | ");
            uart::writeInt(static_cast<int32_t>(data.az));
            uart::write(" | ");
            uart::writeInt(static_cast<int32_t>(data.temp));
            uart::write(" | ");
            uart::writeInt(static_cast<int32_t>(data.gx));
            uart::write(" | ");
            uart::writeInt(static_cast<int32_t>(data.gy));
            uart::write(" | ");
            uart::writeInt(static_cast<int32_t>(data.gz));
            uart::write("\n");
        }
    }
}

