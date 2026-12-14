#include "HWC.h"
#include <iostream>
#include <cstdint>
#include <vector>
#include <cassert>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

class flags{
    private:
        uint8_t state;
    
    public:
        //default constructor
        flags() : state{} {}

        //set_zero()
        void set_zero(bool value){
            if(value){
                state = state | 0x01;
            }else{
                state = state & ~0x01;
            }
        }

        //set_carry()
        void set_carry(bool value){
            if(value){
                state = state | 0x02;
            }else{
                state = state & ~0x02;
            }
        }

        //set_negative()
        void set_negative(bool value){
            if(value){
                state = state | 0x04;
            }else{
                state = state & ~0x04;
            }
        }

        //set_overflow()
        void set_overflow(bool value){
            if(value){
                state = state | 0x08;
            }else{
                state = state & ~0x08;
            }
        }

        //get_zero()
        uint8_t get_zero() const{
            return state & 1;
        }

        //get_cary()
        uint8_t get_cary() const{
            return (state >> 1) & 1;
        }

        //get_negative()
        uint8_t get_negative() const{
            return (state >> 2) & 1;
        }

        //get_overflow()
        uint8_t get_overflow() const{
            return (state >> 3) & 1;
        }

        //read()
        uint8_t read() const{
            return state;
        }

        //reset()
        void reset(){
            state = 0;
        }

        //dump()
        void dump(){
            cout << "The Z flag is set to: " << static_cast<int>(get_zero()) << "\n";
            cout << "The C flag is set to: " << static_cast<int>(get_cary()) << "\n";
            cout << "The N flag is set to: " << static_cast<int>(get_negative()) << "\n";
            cout << "The V flag is set to: " << static_cast<int>(get_overflow());
        }

};

class Alu{
    private:

    public:
        //add()
        uint8_t add(uint8_t op1, uint8_t op2){
            return op1 + op2;
        }

        //sub()
        uint8_t sub(uint8_t op1, uint8_t op2){
            return op1 - op2;
        }

        //increment
        uint8_t increment(uint8_t op1){
            return op1 += 1;
        }

        //decrement
        uint8_t decrement(uint8_t op1){
            return op1 -= 1;
        }

        //bit_and()
        uint8_t bit_and(uint8_t op1, uint8_t op2){
            return op1 & op2;
        }

        //bit_or()
        uint8_t bit_or(uint8_t op1, uint8_t op2){
            return op1 | op2;
        }

        //bit_xor()
        uint8_t bit_xor(uint8_t op1, uint8_t op2){
            return op1 ^ op2;
        }

        //bit_not()
        uint8_t bit_not(uint8_t op1){
            return ~op1;
        }

        //left shift
        uint8_t left_shift(uint8_t op1, size_t n){
            if(n < 8){
                return op1 << n;
            }else{
                throw out_of_range("out of bounds shift");
            }
        }

        //right shift
        uint8_t right_shift(uint8_t op1, size_t n){
            if(n < 8){
                return op1 >> n;
            }else{
                throw out_of_range("out of bounds shift");
            }
        }

        //cmp()
        uint8_t cmp(uint8_t oper1, uint8_t oper2){
            return sub(oper1, oper2);
        }


};

class Sp{
    private:
        uint8_t stpr;


    public:
        //default constructor
        Sp() : stpr{255} {}

        //read()
        uint8_t read() const{
            return stpr;
        }

        //write()
        void write(const uint8_t adr){
            stpr = adr;
        }  

        //increment
        void increment(){
            stpr += 1;
        }

        //decrement
        void decrement(){
            stpr -= 1;
        }

        //reset()
        void reset(){
            stpr = 255;
        } 

        //dump()
        void dump() const{
            cout << "The address is: " << static_cast<int>(stpr) << "\n";
        }

};

class Pc{
    private:
        uint8_t ins;
    public:
        //default constructor
        Pc() : ins{} {}

        //read()
        uint8_t read() const{
            return ins;
        }

        //write
        void write(const uint8_t new_ins){
            ins = new_ins;
        }

        //increment 
        void increment(){
            ins += 1;
        }

        //reset
        void reset(){
            ins = 0x00;
        }

        //dump
        void dump() const{
            cout << static_cast<int>(ins);
        }

};

class Reg{
    private:
        uint8_t regarr[16];

    public:
        //default constructor
        Reg() : regarr{} {}

        //read()
        uint8_t read(const size_t ind) const{
            if(ind < 16){
                return regarr[ind];
            }else{
                throw out_of_range("Invalid register identifier");
            }
        }

        //write()
        void write(const size_t adr, const uint8_t val){
            if(adr < 16){
                regarr[adr] = val;
            }else{
                throw out_of_range("Invalid register identifier");
            }
        }

        //reset()
        void reset(){
            for(size_t i = 0; i < 16; i++){
                regarr[i] = 0x00;
            }
        }

        //dump()
        void dump() const{
            for(size_t i = 0; i < 16; i++){
                cout << "Value: " << static_cast<int>(regarr[i]) << " is at index " << i << "\n";
            }
        }

};

class Memory{
    private:
        uint8_t bts[256]; 

    public:
        //default constructor
        Memory() : bts{} {}

        //parametrized constructor
        Memory(const uint8_t (&arr1)[256]){
            for(size_t i = 0; i < 256; i++){
                bts[i] = arr1[i];
            }
        } 

        //read()
        uint8_t read(const uint8_t num) const{
            return bts[num];
        }

        //write()
        void write(const uint8_t adr, const uint8_t val){
            bts[adr] = val;
        }

        //reset()
        void reset(){
            for(size_t i = 0; i < 256; i++){
                bts[i] = 0x00;
            }
        }

        //dump()
        void dump() const{
            for(size_t i = 0; i < 256; i++){
                cout << "Value: " << static_cast<int>(bts[i]) << " is stored at address: " << i << "\n"; 
                /*The problem is that uint8_t is typically treated as an unsigned char by cout.
                For example, if bts[i] contains 65, it will typically print A instead of 65.*/
            }
        }

};



int main() {
    /*
     Pc pc;
    pc.write(254);

    pc.increment();
    assert(pc.read() == 255);

    pc.increment();
    assert(pc.read() == 0);
    cout << "All PC tests passed!\n";

    Reg roar;
    try{
        roar.write(17, 26);
    }catch (const out_of_range& e){
        cout << e.what();
    }

    Memory ram;

    for(size_t i = 0; i < 256; i++){
        assert(ram.read(i) == 0);
    }

    ram.write(10, 50);
    assert(ram.read(10) == 50);

    ram.write(0,100);
    ram.write(255, 200);

    assert(ram.read(0) == 100);
    assert(ram.read(255) == 200);

    ram.write(10,75);
    assert(ram.read(10) == 75);

    ram.reset();

    for(size_t i = 0; i < 256; i++){
        assert(ram.read(i) == 0);
    }

    uint8_t arr[256]{};
    arr[20] = 150;

    Memory ram2(arr);
    assert(ram2.read(20) == 150);

    cout << "ALL RAM TESTED!\n";*/

    return 0;

};