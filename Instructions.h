#include "Opcode.h"
#include <cstdint>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <cassert>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

inline void mov(Reg& reg, uint8_t oper1, uint8_t oper2){
    size_t dest_reg = static_cast<size_t>(oper1);
    size_t src_reg = static_cast<size_t>(oper2);
    uint8_t value_to_move = reg.read(src_reg);
    reg.write(dest_reg, value_to_move); 
}

inline void ldi(Reg& reg, uint8_t oper1, uint8_t oper2){
    size_t dest_reg = static_cast<size_t>(oper1);
    reg.write(dest_reg, oper2);
}

inline void load(Memory& ram, Reg& reg, uint8_t oper1, uint8_t oper2){
    size_t dest_reg = static_cast<size_t>(oper1);
    size_t src_adr = static_cast<size_t>(oper2);
    uint8_t value_to_move = ram.read(src_adr);
    reg.write(dest_reg, value_to_move);
}

inline void store(Memory& ram, Reg& reg, uint8_t oper1, uint8_t oper2){
    size_t src_reg = static_cast<size_t>(oper1);
    size_t dest_adr = static_cast<size_t>(oper2);
    if( dest_adr >= 192){
        throw out_of_range("Cannot write to reserved stack memory");
    }
    uint8_t value_to_move = reg.read(src_reg);
    ram.write(dest_adr, value_to_move);
}

inline void add(Reg& reg, Alu& alu, flags& flag, uint8_t oper1, uint8_t oper2){
    size_t val1_index = oper1;
    size_t val2_index = oper2;
    uint8_t val1 = reg.read(val1_index);
    uint8_t val2 = reg.read(val2_index);
    int16_t res = static_cast<int8_t>(val1) + static_cast<int8_t>(val2);
    flag.set_overflow(res > 127 || res < -128);
    flag.set_carry((val1 + val2) > 255);
    flag.set_negative(static_cast<int8_t>(val1 + val2) < 0);
    flag.set_zero((static_cast<uint8_t>(val1 + val2)) == 0);
    reg.write(val1_index, (alu.add(val1, val2)));
}

inline void sub(Reg& reg, Alu& alu, flags& flag, uint8_t oper1, uint8_t oper2){
    size_t val1_index = oper1;
    size_t val2_index = oper2;
    uint8_t val1 = reg.read(val1_index);
    uint8_t val2 = reg.read(val2_index);
    int16_t res = static_cast<int8_t>(val1) - static_cast<int8_t>(val2);
    flag.set_overflow(res > 127 || res < -128);
    flag.set_carry((val1 - val2) < 0);
    flag.set_negative(static_cast<int8_t>(val1 - val2) < 0);
    flag.set_zero((static_cast<uint8_t>(val1 - val2)) == 0);
    reg.write(val1_index, (alu.sub(val1, val2)));
}

inline void increment(Reg& reg, Alu& alu, flags& flag, uint8_t oper1){
    size_t val1_index = oper1;
    uint8_t val1 = reg.read(val1_index);
    uint8_t result = alu.increment(val1);
    int16_t signed_result = static_cast<int8_t>(val1) + 1;
    flag.set_overflow(signed_result > 127 || signed_result < -128);
    flag.set_carry((val1 + 1) > 255);
    flag.set_negative(static_cast<int8_t>(result) < 0);
    flag.set_zero(result == 0);

    reg.write(val1_index, (alu.increment(val1)));
}

inline void decrement(Reg& reg, Alu& alu, flags& flag, uint8_t oper1){
    size_t val1_index = oper1;
    uint8_t val1 = reg.read(val1_index);

    uint8_t result = alu.decrement(val1);
    int16_t signed_result = static_cast<int8_t>(val1) - 1;

    flag.set_overflow(signed_result > 127 || signed_result < -128);
    flag.set_carry((val1 - 1) < 0);
    flag.set_negative(static_cast<int8_t>(result) < 0);
    flag.set_zero(result == 0);

    reg.write(val1_index, (alu.decrement(val1)));
}

inline void compare(Reg& reg, Alu& alu, flags& flag, uint8_t oper1, uint8_t oper2){
    size_t val1_index = oper1;
    size_t val2_index = oper2;
    uint8_t val1 = reg.read(val1_index);
    uint8_t val2 = reg.read(val2_index);
    uint8_t result = alu.cmp(val1, val2);
    int16_t signed_result = static_cast<int8_t>(val1) - static_cast<int8_t>(val2);
    flag.set_zero(result == 0x00);
    flag.set_carry(val1 < val2);
    flag.set_overflow(signed_result > 127 || signed_result < -128);
    flag.set_negative(static_cast<int8_t>(result) < 0);
}

inline void b_and(Alu& alu, Reg& reg, flags& flag, uint8_t oper1, uint8_t oper2){
    size_t val1_index = oper1;
    size_t val2_index = oper2;
    uint8_t val1 = reg.read(val1_index);
    uint8_t val2 = reg.read(val2_index);
    uint8_t result = alu.bit_and(val1, val2);
    int8_t signed_result = static_cast<int8_t>(result);
    flag.set_zero(result == 0);
    flag.set_carry(false);
    flag.set_overflow(false);
    flag.set_negative(signed_result < 0);
    reg.write(val1_index, result);
}

inline void b_or(Alu& alu, Reg& reg, flags& flag, uint8_t oper1, uint8_t oper2){
    size_t val1_index = oper1;
    size_t val2_index = oper2;
    uint8_t val1 = reg.read(val1_index);
    uint8_t val2 = reg.read(val2_index);
    uint8_t result = alu.bit_or(val1, val2);
    int8_t signed_result = static_cast<int8_t>(result);
    flag.set_zero(result == 0);
    flag.set_carry(false);
    flag.set_overflow(false);
    flag.set_negative(signed_result < 0);
    reg.write(val1_index, result);
}

inline void b_xor(Alu& alu, Reg& reg, flags& flag, uint8_t oper1, uint8_t oper2){
    size_t val1_index = oper1;
    size_t val2_index = oper2;
    uint8_t val1 = reg.read(val1_index);
    uint8_t val2 = reg.read(val2_index);
    uint8_t result = alu.bit_xor(val1, val2);
    int8_t signed_result = static_cast<int8_t>(result);
    flag.set_zero(result == 0);
    flag.set_carry(false);
    flag.set_overflow(false);
    flag.set_negative(signed_result < 0);
    reg.write(val1_index, result);
}

inline void b_not(Alu& alu, Reg& reg, flags& flag, uint8_t oper1){
    size_t val1_index = oper1;
    uint8_t val1 = reg.read(val1_index);
    uint8_t result = alu.bit_not(val1);
    int8_t signed_result = static_cast<int8_t>(result);
    flag.set_zero(result == 0);
    flag.set_carry(false);
    flag.set_overflow(false);
    flag.set_negative(signed_result < 0);
    reg.write(val1_index, result);
}

inline void b_shiftL(Alu& alu, Reg& reg, flags& flag, uint8_t oper1, size_t n1){
    size_t val1_index = oper1;
    uint8_t val1 = reg.read(val1_index);
    uint8_t result = alu.left_shift(val1, n1);
    int8_t signed_result = static_cast<int8_t>(result);
    flag.set_zero(result == 0);
    flag.set_overflow(false);
    flag.set_negative(signed_result < 0);
    if (n1 > 0){
        size_t bit_position= 8 - n1;
        uint8_t new_result = val1 >> bit_position;
        uint8_t carry_bit = new_result & 0x01;
        flag.set_carry(carry_bit);
    }
    reg.write(val1_index, result);
}

inline void b_shiftR(Alu& alu, Reg& reg, flags& flag, uint8_t oper1, size_t n1){
    size_t val1_index = oper1;
    uint8_t val1 = reg.read(val1_index);
    uint8_t result = alu.right_shift(val1, n1);
    int8_t signed_result = static_cast<int8_t>(result);
    flag.set_zero(result == 0);
    flag.set_overflow(false);
    flag.set_negative(signed_result < 0);
    if (n1 > 0){
        size_t bit_position= n1 - 1;
        uint8_t new_result = val1 >> bit_position;
        uint8_t carry_bit = new_result & 0x01;
        flag.set_carry(carry_bit);
    }
    reg.write(val1_index, result);
}

inline void jump(Pc& pc, uint8_t oper1){
    pc.write(oper1);
}

inline void jumpz(Pc& pc, flags& flag, uint8_t oper1){
    if(flag.get_zero()){
        pc.write(oper1);
    }
}

inline void jumpnz(Pc& pc, flags& flag, uint8_t oper1){
    if(!flag.get_zero()){
        pc.write(oper1);
    }
}

inline void jumpc(Pc& pc, flags& flag, uint8_t oper1){
    if(flag.get_cary()){
        pc.write(oper1);
    }
}

inline void jumpnc(Pc& pc, flags& flag, uint8_t oper1){
    if(!flag.get_cary()){
        pc.write(oper1);
    }
}

inline void jumpn(Pc& pc, flags& flag, uint8_t oper1){
    if(flag.get_negative()){
        pc.write(oper1);
    }
}

inline void jumpnn(Pc& pc, flags& flag, uint8_t oper1){
    if(!flag.get_negative()){
        pc.write(oper1);
    }
}

inline void jumpv(Pc& pc, flags& flag, uint8_t oper1){
    if(flag.get_overflow()){
        pc.write(oper1);
    }
}

inline void jumpnv(Pc& pc, flags& flag, uint8_t oper1){
    if(!flag.get_overflow()){
        pc.write(oper1);
    }
}

inline void call(Memory& ram, Pc& pc, Sp& sp, uint8_t oper1){
    if(sp.read() < 192){
        throw overflow_error("Stack overflow");
    }
    uint8_t return_adr = pc.read();
    ram.write(sp.read(), return_adr);
    sp.decrement();
    pc.write(oper1);
}

inline void ret(Memory& ram, Pc& pc, Sp& sp){
    if(sp.read() == 255){
        throw underflow_error("Stack underflow");
    }
    sp.increment();
    uint8_t ret_address = ram.read(sp.read());
    pc.write(ret_address);
}

inline void push(Memory& meme, Reg& reg, Sp& sp, uint8_t oper1){
    if(sp.read() < 192){
        throw overflow_error("Stack overflow");
    }
    size_t adr = oper1;
    uint8_t value = reg.read(adr);
    meme.write(sp.read(), value);
    sp.decrement();
}

inline void pop(Memory& meme, Reg& reg, Sp& sp, uint8_t oper1){
    if(sp.read() == 255){
        throw underflow_error("Stack underflow");
    }
    sp.increment();
    uint8_t value = meme.read(sp.read());
    reg.write(oper1, value);
}

inline void nop(){}

inline void hlt(bool& halted){
    halted = true;
}
