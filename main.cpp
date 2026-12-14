#include "Cpu.h"
#include <iostream>
#include <vector>

void print_state(const Cpu& cpu){
    std::cout << "R0: " << static_cast<int>(cpu.get_reg(0)) << std::endl;
    std::cout << "R1: " << static_cast<int>(cpu.get_reg(1)) << std::endl;
    std::cout << "RAM[100]: " << static_cast<int>(cpu.get_ram(100)) << std::endl;
    std::cout << "RAM[255]: " << static_cast<int>(cpu.get_ram(255)) << std::endl;
    std::cout << "RAM[0]: " << static_cast<int>(cpu.get_ram(0)) << std::endl;
    std::cout << "PC: " << static_cast<int>(cpu.get_pc()) << std::endl;
    std::cout << "SP: " << static_cast<int>(cpu.get_sp()) << std::endl;
    std::cout << "Flags: " << static_cast<int>(cpu.get_flag()) << std::endl;
    std::cout << "Halted: " << std::boolalpha << cpu.get_halt() << std::endl;
}

int main(){
    Cpu cpu;

    std::vector<uint8_t> program = {
        0x11, 0x00, 0x19, // LDI R0, 25
        0x11, 0x01, 0x19, // LDI R1, 25
        0x24, 0x00, 0x01, // CMP R0, R1
        0x13, 0x00, 0x64, // STORE R0, 100
        0x50, 0x00,       // PUSH R0
        0x01              // HLT
    };

    cpu.load_program(program);
    cpu.run();

    std::cout << "Before reset:" << std::endl;
    print_state(cpu);

    cpu.reset();

    std::cout << "\nAfter reset:" << std::endl;
    print_state(cpu);

    return 0;
}