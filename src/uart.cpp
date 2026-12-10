#include"uart.h"
#include"stm32f3xx.h"
#include<cstdint>
#include<cstddef>

void uart::init(uint32_t baudrate){
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    GPIOA->MODER &= ~(15U << 18);
    GPIOA->MODER |= (10U << 18);
    GPIOA->AFR[1] &= ~(255U << 4);
    GPIOA->AFR[1] |= (119U << 4);
    GPIOA->PUPDR &= ~(3U << 20);
    GPIOA->PUPDR |= (1U << 20);

    USART1->CR1 = 0UL;
    USART1->BRR = 72000000 / baudrate;
    USART1->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void uart::writeByte(uint8_t byte){
    while((USART1->ISR & USART_ISR_TXE) == 0U) {__NOP();}
    USART1->TDR = byte;
}

void uart::write(const char* str){
    if(str == nullptr) return;
    while(*str != '\0'){    
        writeByte(static_cast<uint8_t>(*str));
        ++str;
    }
}

void uart::writeInt(int32_t val){
    if(val < 0){
        writeByte(static_cast<uint8_t>('-'));
        val = -val;
    }
    if(val == 0){
        writeByte(static_cast<uint8_t>('0'));
        return;
    }
    uint32_t tmp = 1'000'000'000U;
    uint8_t tmp2 = 0U;
    bool flag = true;
    for(size_t i = 0; i<9; i++){
        tmp2 = val / tmp;
        val = val % tmp;
        tmp = tmp/10;        
        if(tmp2 == 0){
            if(flag) continue;
        }
        else{
            flag = false;
        }
        writeByte(static_cast<uint8_t>('0' + tmp2));
    }
    tmp2 = val;
    writeByte(static_cast<uint8_t>('0' + tmp2));
}

bool uart::available(){
    if((USART1->ISR & USART_ISR_RXNE) != 0U){
        return true;
    }
    else{
        return false;
    }
}

bool uart::readByte(uint8_t& byte){
    if((USART1->ISR  & USART_ISR_ORE) != 0U) USART1->ICR = USART_ICR_ORECF;
    if((USART1->ISR & USART_ISR_RXNE) != 0U){
        byte = static_cast<uint8_t>(USART1->RDR);
        return true;
    }
    else{
        return false;
    }
}










