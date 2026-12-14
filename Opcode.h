#pragma once

#include <cstdint>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <cassert>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;



enum class Opcode : uint8_t{
        NOP = 0x00, //no operation, do nothing
        HLT = 0x01, //halt, stop executing
        MOV = 0x10, //Copy the contents of one register into another
        LDI = 0x11, //Place an actual number into a register
        LOAD = 0x12, //Read the value stored at a RAM address and copy it into a register
        STORE =  0x13, //Copy the contents of a register into a RAM address 

        ADD = 0X20, //add two values
        SUB = 0X21, //substract two values
        INC = 0X22, //increment value by 1
        DEC = 0X23, //decrement value by 1
        CMP = 0X24, // compare two values //this command doesn't store value but it does change status flags
        
        AND = 0X30, //Bitwise AND
        OR = 0X31, //Bitwise OR
        XOR = 0X32, //Bitwise XOR
        NOT = 0X33, //Invert all bits
        SHL = 0X34, //Shift bits to the left
        SHR = 0X35, //Shift bits to the right
        
        JMP = 0X40, //Jump unconditionally 
        JZ = 0X41, //Jump if zero flag is 1
        JNZ = 0X42, //Jump if zero flag is 0
        JC = 0X43, //Jump if carry flag is 1
        JNC = 0X44, //Jump if carry flag is 0
        JN = 0X45, //Jump if negative flag is 1
        JNN = 0X46, //Jump if negative flag is 0
        JV = 0X47, //Jump if overflow flag is 1
        JNV = 0X48, //Jump if overflow flag is 0

        PUSH = 0X50, //Copies a register's value onto the stack in RAM.
        POP = 0X51, //Retrieves a value from the stack and stores it in a register.
        CALL = 0X52, //Saves the return address onto the stack before jumping to a different instruction. (calls a subroutine)
        RET = 0X53 //Retrieves the saved return address and restores the Program Counter. (Return from a subroutine)

};

uint8_t instruction_size(Opcode op){

        switch(op){
                case Opcode::NOP:
                        return 1;
                case Opcode::HLT:
                        return 1;
                case Opcode::MOV: 
                        return 3;
                case Opcode::LDI:
                        return 3;
                case Opcode::LOAD:
                        return 3;
                case Opcode::STORE:
                        return 3;


                case Opcode::ADD: 
                        return 3;
                case Opcode::SUB:
                        return 3; 
                case Opcode::INC:
                        return 2;                
                case Opcode::DEC:
                        return 2;                
                case Opcode::CMP:
                        return 3;


                case Opcode::AND:
                        return 3;
                case Opcode::OR:
                        return 3;
                case Opcode::XOR:
                        return 3;
                case Opcode::NOT:
                        return 2;
                case Opcode::SHL:
                        return 3;
                case Opcode::SHR:
                        return 3;


                case Opcode::JMP:
                        return 2;
                case Opcode::JZ:
                        return 2;
                case Opcode::JNZ:
                        return 2;
                case Opcode::JC:
                        return 2;
                case Opcode::JNC:
                        return 2;
                case Opcode::JN:
                        return 2;
                case Opcode::JNN:
                        return 2;
                case Opcode::JV:
                        return 2;
                case Opcode::JNV:
                        return 2;

                case Opcode::PUSH:
                        return 2;
                case Opcode::POP:
                        return 2;
                case Opcode::CALL:
                        return 2;
                case Opcode::RET:
                        return 1;

                default:
                throw std::invalid_argument("Invalid Op code");

        };

}

struct Isa{
        Opcode opc = Opcode::NOP;
        uint8_t opr1 = 0;
        uint8_t opr2 = 0;
};

vector<uint8_t> encode(const Isa& inst){
        vector<uint8_t> instruc = {static_cast<uint8_t>(inst.opc), inst.opr1, inst.opr2};
        instruc.resize(instruction_size(inst.opc));
        return instruc;    
}

Isa decode(const vector<uint8_t>& values){
        Isa inst;
        Opcode opcode1 = static_cast<Opcode>(values.at(0)); 
        /*- values[0] — does not perform bounds checking.
        - values.at(0) — performs bounds checking and automatically 
        throws out_of_range if the element doesn't exist.*/
        size_t sz = instruction_size(opcode1);
        if(sz == values.size()){
                inst.opc = opcode1;
                if(sz >= 2){
                        inst.opr1 = values[1];
                }
                if(sz == 3){
                        inst.opr2 = values[2];
                }
        }else{
                throw length_error("Vector does not contain the size required.");
        }
        return inst;
}