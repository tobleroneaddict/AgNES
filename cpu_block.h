
#pragma once
#include <stdint.h>



namespace NES {
    class SYS_NES;
    class cartridge;
    class CPU_BLOCK {
    public: 
        SYS_NES* parent;
        //Registers
        uint8_t rA;  //Accumulator. Also can write to Status Register, after ALU ops.
        uint8_t rX;  //GP R, can be used to get a copy of the stack pointer or change its value.
        uint8_t rY;  //GP R  cannot do ^^^^^^^^^^^^ THAT
        uint16_t PC; //Program Counter
        uint8_t rSP; //Stack Pointer, holds low 8 bits of next position. does not store the 0x01.
        uint8_t rSR; //Status:

        //Interrupts
        bool NMI;
        //bool IRQ; //Please use HIT_IRQ(1);
        void HIT_IRQ(bool line); //Signal IRQ pin, electrically connected to the cartridge slot on hardware
        
        bool RESET = true; //do not remove `true`
        //WHAT HAPPENS?
                    /*
                    1. Recognize interrupt request has occurred.
            2. Complete execution of the current instruction.
            3. Push the program counter and status register on to the stack.
            4. Set the interrupt disable flag to prevent further interrupts.
            5. Load the address of the interrupt handling routine from the vector table into the program
            counter.
            6. Execute the interrupt handling routine.
            7. After executing a RTI (Return From Interrupt) instruction, pull the program counter and
            status register values from the stack.
            8. Resume execution of the program.
 
            */
        //Read Write pin
        bool RW;
        //Clock
        bool CLK;

        uint8_t cycles_taken; //How many cycles the previous instruction took the core.
        uint64_t total_cycles;
        //6 bits used by ALU.
        
        //https://www.nesdev.org/wiki/Status_flags

        void CPU_RESET();
        void CPU_CYCLE();
        void PRINT_DEBUG_REGISTERS();
        void PRINT_DEBUG_PC_PREVIEW(); //preview of PC and next 4 bytes in RAM.
        void PRINT_RAM_DUMP(uint16_t lo, uint16_t hi);
        bool debug = false; //print disassembly

        bool debug_test_flag; //Set this to high if u wanna break the program somewhere (say in an IRQ handler)

        uint8_t FETCH(uint16_t address); //Read Data Address
        void WRITE(uint16_t address, uint8_t data); //Write Data Address
        
    private:
        //Instruction banks
        void INT_ALU();     //Implemented
        void INT_CONTROL();
        void INT_RMW();
        void INT_DATA();

        
        

        //Flags
        void set_CARRY(bool state);
        void set_ZERO(bool state);
        void set_IntDIS(bool state);
        void set_DECIMAL(bool state);
        void set_OVERFLOW(bool state);
        void set_NEGATIVE(bool state);

        bool get_CARRY();
        bool get_ZERO();
        bool get_IntDIS();
        bool get_DECIMAL();
        bool get_OVERFLOW();
        bool get_NEGATIVE();
        

        bool done; //did it perform an instruction? if not, this helps you sniff out unimplemented ops
        bool page_crossed;

        //Indexed Addressing
        uint16_t ADDR_ZERO_PAGE_INDEXED_X(); //d,x
        uint16_t ADDR_ZERO_PAGE_INDEXED_Y(); //d,y
        uint16_t ADDR_ABSOLUTE_INDEXED_X();  //a,x
        uint16_t ADDR_ABSOLUTE_INDEXED_Y();  //a,y
        uint16_t ADDR_INDEXED_INDIRECT();    //(d,x)
        uint16_t ADDR_INDIRECT_INDEXED();    //(d,y)
        //Other Addressing
        uint16_t ADDR_IMPLICIT();             //?
        uint16_t ADDR_ACCUMULATOR();         //A
        uint16_t ADDR_ZERO_PAGE();           //(d)
        uint16_t ADDR_IMMEDIATE();           //(#i)
        uint16_t ADDR_ABSOLUTE();            //a
        uint16_t ADDR_RELATIVE();            //label
        uint16_t ADDR_INDIRECT();            //(a)
        
        bool IRQ;
        bool PCP(uint8_t OLD, uint8_t NEW); // PAGE CROSS PENALTY Did you cross a memory page?
        uint8_t op; //opcode
        
        void DEBUG_OUTPUT_OP();

        
        //pls implement openbus
    };
}

