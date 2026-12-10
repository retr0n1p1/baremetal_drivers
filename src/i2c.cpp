#include"i2c.h"
#include"stm32f3xx.h"
#include"timer.h"
#include<cstdint>

void i2c::init(){
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    GPIOB->MODER &= ~(15U << 12);
    GPIOB->MODER |= (10U << 12);
    GPIOB->AFR[0] &= ~(255U << 24);
    GPIOB->AFR[0] |= (68U << 24);
    GPIOB->OTYPER |= (3U << 6);
    GPIOB->PUPDR &= ~(15U << 12);
    GPIOB->PUPDR |= (5U << 12);

    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    I2C1->CR1 = 0UL;
    I2C1->TIMINGR = 0x00201D2BU;
    I2C1->CR1 |= I2C_CR1_PE;
}

bool i2c::writeReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data){
    while((I2C1->ISR & I2C_ISR_BUSY) != 0U){__NOP();}
    I2C1->CR2 = (static_cast<uint32_t>(dev_addr) << 1U)
          | (2UL << I2C_CR2_NBYTES_Pos)
          | I2C_CR2_AUTOEND
          | I2C_CR2_START;
    while((I2C1->ISR & I2C_ISR_TXIS) == 0U){
        if ((I2C1->ISR & I2C_ISR_NACKF) != 0U) {
            goto error;
        }
    }
    I2C1->TXDR = reg_addr;
    while((I2C1->ISR & I2C_ISR_TXIS) == 0U){
        if ((I2C1->ISR & I2C_ISR_NACKF) != 0U) {
            goto error;
        }
    }
    I2C1->TXDR = data;
    while((I2C1->ISR & I2C_ISR_STOPF) == 0U){__NOP();}
    I2C1->ICR = I2C_ICR_STOPCF;
    return true;
error:
    I2C1->ICR = I2C_ICR_NACKCF | I2C_ICR_STOPCF;
    return false;
}

bool i2c::readReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t* data, uint8_t len){
    while((I2C1->ISR & I2C_ISR_BUSY) != 0U){__NOP();}
    I2C1->CR2 = (static_cast<uint32_t>(dev_addr) << 1U)
          | (1UL << I2C_CR2_NBYTES_Pos)
          | I2C_CR2_START;
    while((I2C1->ISR & I2C_ISR_TXIS) == 0U){
        if((I2C1->ISR & I2C_ISR_NACKF) != 0U) goto error2;
    }
    I2C1->TXDR = reg_addr;
    while((I2C1->ISR & I2C_ISR_TC) == 0U){
        if((I2C1->ISR & I2C_ISR_NACKF) != 0U) goto error2;
    }
    I2C1->CR2 = (static_cast<uint32_t>(dev_addr) << 1U)
          | (static_cast<uint32_t>(len) << I2C_CR2_NBYTES_Pos)
          | I2C_CR2_RD_WRN
          | I2C_CR2_AUTOEND
          | I2C_CR2_START;
    for(uint8_t i = 0; i<len; i++){
        while((I2C1->ISR & I2C_ISR_RXNE) == 0U){__NOP();}
        data[i] = static_cast<uint8_t>(I2C1->RXDR);
    }
    while((I2C1->ISR & I2C_ISR_STOPF) == 0U){__NOP();}
    I2C1->ICR = I2C_ICR_STOPCF;
    return true;
error2:
    I2C1->ICR = I2C_ICR_NACKCF | I2C_ICR_STOPCF;
    return false;
}

bool mpu::init(){
    uint8_t tmp = 0U;
    i2c::readReg(0x68, 0x75, &tmp, 1);
    if(tmp != 0x68) return false;
    i2c::writeReg(0x68, 0x6B, 0x01);
    tim::delay(10);
    i2c::writeReg(0x68, 0x1A, 0x03);
    i2c::writeReg(0x68, 0x19, 0x04);
    i2c::writeReg(0x68, 0x1B, 0x18);
    i2c::writeReg(0x68, 0x1C, 0x10);
    return true;
}

bool mpu::readRaw(RawImuData& out){
    uint8_t buf[14];
    if(! i2c::readReg(0x68, 0x3B, buf, 14)) return false;
    out.ax = static_cast<int16_t>((static_cast<uint16_t>(buf[0]) << 8U) | buf[1]);
    out.ay = static_cast<int16_t>((static_cast<uint16_t>(buf[2]) << 8U) | buf[3]);
    out.az = static_cast<int16_t>((static_cast<uint16_t>(buf[4]) << 8U) | buf[5]);
    out.temp = static_cast<int16_t>((static_cast<uint16_t>(buf[6]) << 8U) | buf[7]);
    out.gx = static_cast<int16_t>((static_cast<uint16_t>(buf[8]) << 8U) | buf[9]);
    out.gy = static_cast<int16_t>((static_cast<uint16_t>(buf[10]) << 8U) | buf[11]);
    out.gz = static_cast<int16_t>((static_cast<uint16_t>(buf[12]) << 8U) | buf[13]);
    return true;
}















