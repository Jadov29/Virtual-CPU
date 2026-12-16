#pragma once

#include "Opcode.h"
#include "HWC.h"
#include "Instructions.h"
#include <cstdint>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <cassert>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

class Cpu{
    private:
        flags flag;
        Sp sp;
        Pc pc;
        Memory ram;
        Reg reg;
        Alu alu;
        bool halted;

    public:
        Cpu() : halted{false} {}

        void load_program (const vector<uint8_t>& program){
            if(program.size() > 192){
                throw length_error("program exceeds 192 bytes limit");
            }

            for(size_t i = 0; i < program.size(); i++){
                uint8_t prog = program[i];
                ram.write(static_cast<uint8_t>(i), prog);
            }

            pc.write(0);
            halted = false;
    
        } 

        vector<uint8_t> fetch(){
            vector<uint8_t> fetching = {};
            uint8_t opcode = ram.read(pc.read());
            uint8_t op = instruction_size(static_cast<Opcode>(opcode));
            for(int i = 0; i < op; i++){
                    fetching.push_back(ram.read(pc.read()));
                    pc.increment();
                }

            return fetching;

        }

        Isa decoding(){
            vector<uint8_t> fetched = fetch();
            Isa instruction = decode(fetched);
            return instruction;
        }

        void execute(const Isa& inst_set){
            switch(inst_set.opc){
                case Opcode::MOV:
                    mov(reg, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::NOP:
                    nop();
                    break;
                
                case Opcode::HLT:
                    hlt(halted);
                    break;
                
                case Opcode::LDI:
                    ldi(reg, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::LOAD:
                    load(ram, reg, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::STORE: 
                    store(ram, reg, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::ADD:
                    add(reg, alu, flag, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::SUB:
                    sub(reg, alu, flag, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::INC:
                    increment(reg, alu, flag, inst_set.opr1);
                    break;

                case Opcode::DEC:
                    decrement(reg, alu, flag, inst_set.opr1);
                    break;

                case Opcode::CMP:
                    compare(reg, alu, flag, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::AND:
                    b_and(alu, reg, flag, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::OR:
                    b_or(alu, reg, flag, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::XOR:
                    b_xor(alu, reg, flag, inst_set.opr1, inst_set.opr2);
                    break;


                case Opcode::NOT:
                    b_not(alu, reg, flag, inst_set.opr1);
                    break;

                case Opcode::SHL:
                    b_shiftL(alu, reg, flag, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::SHR:
                    b_shiftR(alu, reg, flag, inst_set.opr1, inst_set.opr2);
                    break;

                case Opcode::JMP:
                    jump(pc, inst_set.opr1);
                    break;

                case Opcode::JZ:
                    jumpz(pc, flag, inst_set.opr1);
                    break;

                case Opcode::JNZ:
                    jumpnz(pc, flag, inst_set.opr1);
                    break;    
            
                case Opcode::JC:
                    jumpc(pc, flag, inst_set.opr1);
                    break;

                case Opcode::JNC:
                    jumpnc(pc, flag, inst_set.opr1);
                    break;

                case Opcode::JN:
                    jumpn(pc, flag, inst_set.opr1);
                    break;

                case Opcode::JNN:
                    jumpnn(pc, flag, inst_set.opr1);
                    break;

                case Opcode::JV:
                    jumpv(pc, flag, inst_set.opr1);
                    break;

                case Opcode::JNV:
                    jumpnv(pc, flag, inst_set.opr1);
                    break;

                case Opcode::PUSH:
                    push(ram, reg, sp, inst_set.opr1);
                    break;

                case Opcode::POP:
                    pop(ram, reg, sp, inst_set.opr1);
                    break;

                case Opcode::CALL:
                    call(ram, pc, sp, inst_set.opr1);
                    break;

                case Opcode::RET:
                    ret(ram, pc, sp);
                    break;


                default:
                    throw invalid_argument("Invalid Opcode");
            }

        }

        void step(){
            if(halted){
                return;
            }
            vector<uint8_t> fetched = fetch();
            Isa decoding = decode(fetched);
            execute(decoding);
        }

        void run(size_t max_instructions = 10000){
            size_t counter = 0;
            while(!halted && counter < max_instructions){
                step();
                counter += 1;
            }
        }

        void reset(){
            ram.reset();
            reg.reset();
            pc.reset();
            sp.reset();
            flag.reset();
            halted = false;
        }

        bool get_halt() const{
            return halted;
        }

        uint8_t get_ram(uint8_t address) const{
            return ram.read(address);
        }
        
        uint8_t get_reg(size_t adr) const{
            return reg.read(adr);
        }

        uint8_t get_pc() const{
            return pc.read();
        }

        uint8_t get_sp() const{
            return sp.read();
        }

        uint8_t get_flag() const{
            return flag.read();
        }

};