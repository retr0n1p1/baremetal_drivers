#include"ring_buffer.h"
#include<cstdint>
#include<cstddef>

bool RingBuffer::push(uint8_t byte){
    size_t next = (begin + 1 == cap) ? 0 : begin + 1;
    if(next == end) return false;
    buffer[begin] = byte;
    begin = next;
    return true;
}

bool RingBuffer::pop(uint8_t& byte){
    if(begin == end) return false;
    byte = buffer[end];
    size_t next = (end + 1 == cap) ? 0 : end + 1;
    end = next;
    return true;
}

bool RingBuffer::isEmpty() const{
    if(begin == end) return true;
    else return false;
}

bool RingBuffer::contains(uint8_t byte) const{
    if(begin == end) return false;
    size_t endy = end;
    size_t next = 0;
    while(begin != endy){
        if(buffer[endy] == byte) return true;
        next = (endy + 1 == cap) ? 0 : endy + 1;
        endy = next;        
    }
    return false;
}

void RingBuffer::clear(){
    end = begin;
}
