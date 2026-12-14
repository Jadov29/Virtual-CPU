#include <iostream>
#include "Cpu.h"

int main(){
    Cpu cpu;

    vector<uint8_t> program = {
        0x11, 0x00, 0x19,  // LDI R0, 25
        0x13, 0x00, 191,   // STORE R0, 191
        0x13, 0x00, 192,   // STORE R0, 192
        0x01               // HLT
    };

    cpu.load_program(program);

    try{
        cpu.run();
    }
    catch(const out_of_range& e){
        cout << e.what() << endl;
    }

    cout << "RAM[191]: " << static_cast<int>(cpu.get_ram(191)) << endl;
    cout << "RAM[192]: " << static_cast<int>(cpu.get_ram(192)) << endl;
    cout << "SP: " << static_cast<int>(cpu.get_sp()) << endl;

    return 0;
}