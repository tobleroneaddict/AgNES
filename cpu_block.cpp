#include "cpu_block.h"
#include "stdio.h"
#include "SYS_NES.h"

#include "cycdata.h"
#include <thread>
#include <chrono>
namespace NES {
    
    //CPU_BLOCK::CPU_BLOCK() {
    //    
    //}
    
    //Data access
    //Data access
    //Data access
    //Data access
    //Data access
    //Data access
    
    //Read from Address
    uint8_t CPU_BLOCK::FETCH(uint16_t address) {


        if (address < 0x2000) { 
            uint16_t mirrored_ram = address % 0x800;
            uint8_t value = parent->RAM[mirrored_ram];
            return value;
            
        } else if (address >= 0x2000 && address <= 0x3FFF) { //PPU Registers, mirrored every 8 bytes: https://www.nesdev.org/wiki/PPU_registers
            //technically these are just $2000 - $2007 but they mirrored. Modulo op for this!
            return parent->PPU.PPU_REG_READ(0x2000 + ((address - 0x2000) % 8));
        } else if (address >= 0x4000 && address <= 0x401F) { //APU & I/O
            switch (address) {
                case 0x4000: //open bus behavior
                break;
                case 0x4001:
                break;
                case 0x4002:
                break;
                case 0x4003:
                break;
                case 0x4004:
                break;
                case 0x4005:
                break;
                case 0x4006:
                break;
                case 0x4007:
                break;
                case 0x4008:
                break;
                case 0x4009:
                break;
                case 0x400A:
                break;
                case 0x400B:
                break;
                case 0x400C:
                break;
                case 0x400D:
                break;
                case 0x400E:
                break;
                case 0x400F:
                break;
                case 0x4010:
                break;
                case 0x4011:
                break;
                case 0x4012:
                break;
                case 0x4013: //end of that shi 
                break;
                case 0x4014: //Open Bus
                break;
                case 0x4015: //Sound Channel & IRQ Status
                break;
                case 0x4016: //Joy 1 Data
                return parent->cont_read();
                //return parent->input_devices.READ_CONT(1);
                break;
                case 0x4017: //Joy 2 Data
                return 0; //fuck you 
                //return parent->input_devices.READ_CONT(2);
                break;
                default:
                    printf("unused test behavior. why are you reading from this?????????????\n"); //std::this_thread::sleep_for(std::chrono::milliseconds(20000000));
            }
            //printf("APUIO READ! ADD HANDLER. ADDY:$%04X\n",address);
        } else if (address >= 0x6000 && address <= 0x7FFF) { //CART RAM
            //printf("MEOWMEOMWOMOWQ\n%04x\n",address - 0x6000);
            return parent->cartridge.PRG_RAM[address - 0x6000];
        } else if (address >= 0x8000 && address <= 0xFFFF) { //CART PRG ROM
            
            
            //printf("%x\t",parent->cartridge.PRG_ROM[offset]);
            //printf("AT 0x%04x\n",address);
            return parent->cartridge.READ_PRG(address);
            //return parent->cartridge.PRG_ROM[offset];
        
        }
        else { printf("\nREAD: UNSUPPORTED ADDRESS AT%x\n",address); return 0;} //BAD ADDRESS
        return 0;
    }
    //Write to address
    void CPU_BLOCK::WRITE(uint16_t address,uint8_t data) {
        

        if (address < 0x2000) { 
            uint16_t mirrored_ram = address % 0x800;
            parent->RAM[mirrored_ram] = data;


        }  else if (address >= 0x2000 && address <= 0x3FFF) { //PPU Registers, mirrored every 8 bytes: https://www.nesdev.org/wiki/PPU_registers
            //technically these are just $2000 - $2007 but they mirrored. Modulo op for this!
            //printf("meow%04X,data:%X\n",address,data);
            parent->PPU.PPU_REG_WRITE(0x2000 + ((address - 0x2000) % 8),data);
        } else if (address >= 0x4000 && address <= 0x401F) { //APU & I/O
            switch (address) {
                case 0x4000: //start of audio
                break;
                case 0x4001:
                break;
                case 0x4002:
                break;
                case 0x4003:
                break;
                case 0x4004:
                break;
                case 0x4005:
                break;
                case 0x4006:
                break;
                case 0x4007:
                break;
                case 0x4008:
                break;
                case 0x4009:
                break;
                case 0x400A:
                break;
                case 0x400B:
                break;
                case 0x400C:
                break;
                case 0x400D:
                break;
                case 0x400E:
                break;
                case 0x400F:
                break;
                case 0x4010:
                break;
                case 0x4011:
                break;
                case 0x4012:
                break;
                case 0x4013: //end of audio
                break;
                case 0x4014: //OAM DMA
                    parent->PPU.PPU_REG_WRITE(address,data);
                break;
                case 0x4015: //Sound Channels Enable
                break;
                case 0x4016: //Joystick Strobe 
                    //idek atp ive rewritten the entire thing
                    parent->cont_strobe(data);

                break;
                case 0x4017: //Frame counter control
                break;
                default:
                    printf("unused test behavior. why are you witing to this?????????????\n"); //std::this_thread::sleep_for(std::chrono::milliseconds(20000000));
            }

            // printf("APUIO WRITE! ADD HANDLER. ADDY:$%04X\n",address);
            // if (address == 0x4016) {
            //     printf("CONTROLLER\n\n\n\n");
            //     std::this_thread::sleep_for(std::chrono::milliseconds(20000));
            // }
        } else if (address >= 0x6000 && address <= 0x7FFF) { //CART RAM
            printf("WRITE TO CART RAM NOT SUPPORTED\n");
            //return parent->cartridge.PRG_RAM[address - 0x6000];
        }
        else { printf("\nWRITE: UNSUPPORTED ADDRESS AT 0x%x",address);
            printf("\nCycle: 0x%08X\n\n\n",total_cycles);
            //std::this_thread::sleep_for(std::chrono::milliseconds(2000));

        }
      
    }

    //Indexed Addressing
    //Indexed Addressing
    //Indexed Addressing
    //Indexed Addressing
    //Indexed Addressing
    //Indexed Addressing


    uint16_t CPU_BLOCK::ADDR_ZERO_PAGE_INDEXED_X() {  // DONE
        uint8_t addr = PC++;
        return (addr+rX) & 0xFF;
    } //d,x
    uint16_t CPU_BLOCK::ADDR_ZERO_PAGE_INDEXED_Y() { //DONE
        uint8_t addr = PC++;
        return (addr+rY) & 0xFF;
    } //d,y
    uint16_t CPU_BLOCK::ADDR_ABSOLUTE_INDEXED_X() { //DONE
        uint8_t lo = FETCH(PC++);
        uint8_t hi = FETCH(PC++);
        uint16_t arg = (hi << 8) | lo;
        uint16_t out = arg + rX;
        page_crossed = PCP(arg,out);
        return out;
    }  //a,x
    uint16_t CPU_BLOCK::ADDR_ABSOLUTE_INDEXED_Y() { //DONE
        uint8_t lo = FETCH(PC++);
        uint8_t hi = FETCH(PC++);
        uint16_t arg = (hi << 8) | lo;
        uint16_t out = arg + rY;
       page_crossed = PCP(arg,out);
        return out;
    }  //a,y
    uint16_t CPU_BLOCK::ADDR_INDEXED_INDIRECT() { 
        uint8_t zp = FETCH(PC++);
        uint8_t lo = FETCH((zp + rX) & 0xFF);
        uint8_t hi = FETCH((zp + rX + 1) & 0xFF);
        //printf("doggy\n%X",(hi) | lo);
        //std::this_thread::sleep_for(std::chrono::milliseconds(20000));
        return (hi << 8) | lo;
    }    //(d,x)
    uint16_t CPU_BLOCK::ADDR_INDIRECT_INDEXED() {
        //I might be the new terry davis
        uint8_t zp = FETCH(PC++);
        uint8_t lo = FETCH(zp);
        uint8_t hi = FETCH((uint8_t)(zp + 1));
        uint16_t arg = (hi << 8) | lo;
        uint16_t out = arg + rY;
        page_crossed = PCP(arg,out);
        return out;
    }    //(d),y
    //Other Addressing
    uint16_t CPU_BLOCK::ADDR_IMPLICIT() { 
        return 0;
    }             //?
    uint16_t CPU_BLOCK::ADDR_ACCUMULATOR() {
        return 0;
    }         //A
    uint16_t CPU_BLOCK::ADDR_ZERO_PAGE() { //supposed to be the same..
        return FETCH(PC++); //Just retuns this
    }           //(d)
    uint16_t CPU_BLOCK::ADDR_IMMEDIATE() { //as this mf
        return PC++;
    }           //(#i)
    uint16_t CPU_BLOCK::ADDR_ABSOLUTE() { // DONE
        uint8_t lo = FETCH(PC++);
        uint8_t hi = FETCH(PC++);
        return (hi << 8) | lo;
    }            //a
    uint16_t CPU_BLOCK::ADDR_RELATIVE() {
        printf("REL ADDRESSING NOT IMPLEMENTED");
        //std::this_thread::sleep_for(std::chrono::milliseconds(2000000));
        return 0;
    }            //label
    uint16_t CPU_BLOCK::ADDR_INDIRECT() { 
        // 	The JMP instruction has a special indirect addressing mode that can jump to the address stored in a 16-bit pointer anywhere in memory. 
        //special jus for u <3
        uint16_t ptr = FETCH(PC++);
        ptr |= FETCH(PC++) << 8;
        uint16_t lo = FETCH(ptr);
        uint16_t hi = FETCH((ptr & 0xFF00) | ((ptr + 1) & 0x00FF)); // hardware bug wrap
        return (hi << 8) | lo;
        //printf("INDIRECT ADDRESSING NOT IMPLEMENTED");
        //std::this_thread::sleep_for(std::chrono::milliseconds(2000));

        //return 0;
    }            //(a)
    

    

    //Internal Decoders
    //Internal Decoders
    //Internal Decoders
    //Internal Decoders
    //Internal Decoders
    //Internal Decoders
    




    void CPU_BLOCK::INT_CONTROL() {
        uint16_t address;

        //BIT
        switch (op) {
            case 0x24: //BIT zp
            {
                uint16_t addr = ADDR_ZERO_PAGE();
                uint8_t val = FETCH(addr);
                uint8_t res = rA & val;
                set_ZERO(res == 0); set_OVERFLOW((val >> 6) & 0x1); set_NEGATIVE((val >> 7) & 0x1);
                done = true; 
            }
            break;
            case 0x2C: //BIT absolute
            {
                uint16_t addr = ADDR_ABSOLUTE();
                uint8_t val = FETCH(addr);
                uint8_t res = rA & val;
                set_ZERO(res == 0); set_OVERFLOW((val >> 6) & 0x1); set_NEGATIVE((val >> 7) & 0x1);
                done = true; 
            }
            break;
        }


        //Compare (can totally shrink this)
        switch (op) {
            case 0xC0: //CPY #i
            {
                uint16_t addr = ADDR_IMMEDIATE();
                uint8_t M = FETCH(addr);
            
                uint8_t result = rY - M;
            
                set_CARRY(rY >= M);
                set_ZERO(rY == M);
                set_NEGATIVE(result & 0x80);done = true;
            }
            break;
            case 0xC4: //CPY d
            {
                uint16_t addr = ADDR_ZERO_PAGE();
                uint8_t M = FETCH(addr);
            
                uint8_t result = rY - M;
            
                set_CARRY(rY >= M);
                set_ZERO(rY == M);
                set_NEGATIVE(result & 0x80);done = true;
            }
            break;
            case 0xCC: //CPY a
            {
                uint16_t addr = ADDR_ABSOLUTE();
                uint8_t M = FETCH(addr);
            
                uint8_t result = rY - M;
            
                set_CARRY(rY >= M);
                set_ZERO(rY == M);
                set_NEGATIVE(result & 0x80);done = true;
            }
            break;
            case 0xE0: //CPX #i
            {
                uint16_t addr = ADDR_IMMEDIATE();
                uint8_t M = FETCH(addr);
            
                uint8_t result = rX - M;
            
                set_CARRY(rX >= M);
                set_ZERO(rX == M);
                set_NEGATIVE(result & 0x80);done = true;
            }
            break;
            case 0xE4: //CPX d
            {
                uint16_t addr = ADDR_ZERO_PAGE();
                uint8_t M = FETCH(addr);
            
                uint8_t result = rX - M;
            
                set_CARRY(rX >= M);
                set_ZERO(rX == M);
                set_NEGATIVE(result & 0x80);done = true;
            }
            break;
            case 0xEC: //CPX a
            {
                uint16_t addr = ADDR_ABSOLUTE();
                uint8_t M = FETCH(addr);
            
                uint8_t result = rX - M;
            
                set_CARRY(rX >= M);
                set_ZERO(rX == M);
                set_NEGATIVE(result & 0x80);done = true;
            }
            break;
            
        }
        //BRANCHING
        bool try_branch = false; bool do_branch = false;
        switch (op) { //Branch  (These dont use that addressing routine)
            case 0x10: //BPL *+d
                do_branch = !get_NEGATIVE(); try_branch = true;done = true;
            break;
            case 0x30: //BMI *+d
                do_branch = get_NEGATIVE(); try_branch = true;done = true;
            break;
            case 0x50: //BVC *+d
                do_branch = !get_OVERFLOW(); try_branch = true;done = true;
            break;
            case 0x70: //BVS *+d
                do_branch = get_OVERFLOW(); try_branch = true;done = true;
            break;
            case 0x90: //BCC *+d
                do_branch = !get_CARRY(); try_branch = true;done = true;
             break;
            case 0xB0: //BCS *+d
                do_branch = get_CARRY(); try_branch = true;done = true;
             break;
            case 0xD0: //BNE *+d
                do_branch = !get_ZERO(); try_branch = true;done = true;
                break;
            case 0xF0: //BEQ *+d
                do_branch = get_ZERO(); try_branch = true;done = true;
             break;
        }
        if (try_branch) {
            //if (total_cycles > 0x71AA9E ) printf("!!1!!!!!!!!!!!!!!>>>>>0x%04X\n",PC);

            cycles_taken += 2; //WILL DIFFER
            int8_t offset = FETCH(PC++); //Needs to be outside the branching nest
            if (do_branch) {
                //if (total_cycles > 0x71AA9E ) printf("!!!!!!2!!!!!!!!!!>>>>>0x%04X\n",PC);

                //printf("\nOFFSET: %d\n",offset); //Print offset in decimal form
                cycles_taken++;
                uint16_t PC_OLD = PC;
                PC += offset;
                page_crossed = PCP(PC_OLD,PC);
                //if (page_crossed) cycles_taken++; //intentional =
                //if (total_cycles > 0x71AA9E ) printf("!!!!!!!!!3!!!!!!!>>>>>0x%04X\n",PC);
                
            }
            //if (total_cycles > 0x71AA9E ) printf("!!!!!!!!!!!!!!4!!>>>>>0x%04X\n",PC);
        }
        //GNIHCNARB

        switch (op) { //Control seg. Jumps & break
            case 0x00: //BRK break (Software IRQ)
            {done = true;
                //Push PC to stack
                //printf("! CPU ! Break hit.\n");
                //Interrupt stores PROCESSOR STATE!!!
                //PC++;
                uint16_t return_address = PC+1;
                WRITE(0x0100 + rSP,(return_address >> 8) & 0xFF);
                rSP--;
                WRITE(0x0100 + rSP,(return_address) & 0xFF);
                rSP--;
                //Push pStatus to stack
                WRITE(0x0100 + rSP,rSR | 0x10);
                rSP--;
                PC = 0xFFFE;
                set_IntDIS(1); //Interrupt Disable
                IRQ = true; //hit Sofware IRQ      
                //printf("should i signal the B flag?");
                rSR = rSR & ~(1 << 4) | (1 << 4);
                //cycles_taken += 7;
                uint16_t lo = FETCH(0xFFFE);
                uint16_t hi = FETCH(0xFFFF);

                PC = ((hi << 8) | lo);
            }
            break;
            case 0x20: //JSR a ( JUMP STORE RETURN) //THIS IS RIGHT!!!
            {done = true;
                //printf("About to JSR: sP:0x%02X\t",rSP);
                uint16_t addr = ADDR_ABSOLUTE();
                uint16_t return_addr = PC-1 ; //off by one errors fucked u up didnt they

                WRITE(0x0100 + rSP, (return_addr >> 8) & 0xFF);  
                rSP--;
                WRITE(0x0100 + rSP, return_addr & 0xFF);
                rSP--;
                //printf("JSR a: $%X\n\n",addr);
                //std::this_thread::sleep_for(std::chrono::milliseconds(500));

                PC =  addr;
            } break;
            case 0x40: //RTI return from Interrupt 
            { done = true;
                rSP++; //Interrupt stores PROCESSOR STATE!!!
                rSR = FETCH(0x0100 + rSP);
                rSR &= 0xEF; rSR |= 0x20;
                rSP++;
                uint8_t lo = FETCH(0x0100 + rSP);
                rSP++;
                uint8_t hi = FETCH(0x0100 + rSP);

                PC = ((hi << 8) | lo);
                //std::this_thread::sleep_for(std::chrono::milliseconds(2000000));
                //cycles_taken += 6;
            } break;
            case 0x60: //RTS return from Subroutine 
            { done = true;
                //printf("About to RTS: sP:0x%02X\t",rSP);
                rSP++;
                uint8_t lo = FETCH(0x0100 + rSP);
                rSP++;
                uint8_t hi = FETCH(0x0100 + rSP);
                uint16_t target = (((uint16_t)hi << 8) | lo)+1;//JSR already did -1 so ur good
                                                          // ^__       //yes you do monkey asshole
                //printf("RTS: $%X\n",target);
                //std::this_thread::sleep_for(std::chrono::milliseconds(250));

                PC = target; 
            } break;
            case 0x4C: //JMP absolute (one of these is an 0x8000 absolute rom thing like JSR)
            {done = true;
                //uint8_t lo = FETCH(0x0100 + PC);
                //uint8_t hi = FETCH(0x0100 + PC);
                //PC = ((uint16_t)hi << 8) | lo;
                PC = ADDR_ABSOLUTE();
                //cycles_taken += 1;
            }
            break;
            case 0x6C: //JMP (a) indirect (one of these is an 0x8000 absolute rom thing like JSR)
            {done = true;
                uint16_t meower = ADDR_INDIRECT();
                //uint8_t lo = FETCH(0x0100 + PC);
                //uint8_t hi = FETCH(0x0100 + PC);
                //PC = ((uint16_t)hi << 8) | lo;
                PC = meower;
                //printf("%04x\n",meower);
                //printf("FIX THIS AND THE CYCLES TAKNE AND ALLLLLL\n");
                //std::this_thread::sleep_for(std::chrono::milliseconds(2000));

                //cycles_taken += 5;
            }
            break;
        }
        switch (op) { //Control  +08 and +18.
            case 0x18: //CLC
                set_CARRY(0); //cycles_taken +=2;           
                done = true;break;
            case 0x38: //SEC
                set_CARRY(1); //cycles_taken +=2;           
                done = true;break;
            case 0x58: //CLI
                set_IntDIS(0); //cycles_taken +=2;           
                done = true;break;
            case 0x78: //SEI
                set_IntDIS(1); //cycles_taken +=2;           
                done = true;break;
            case 0x98: //TYA
                rA = rY;        //cycles_taken +=2;           
                done = true;break;
            case 0xB8: //CLV
                set_OVERFLOW(0); //cycles_taken +=2;            
                done = true;break;
            case 0xD8: //CLD
                set_DECIMAL(0);  //cycles_taken +=2;           
                done = true;break;
            case 0xF8: //SED
                set_DECIMAL(1);  //cycles_taken +=2;           
                done = true;break;
            case 0x08: //PHP
                WRITE(0x0100 + rSP, rSR);
                rSP--;
                //printf("PHP\n");
                //cycles_taken +=3;
            break;
            case 0x28: //PLP
                rSP++;
                rSR = FETCH(0x0100 + rSP);
                rSR |= 0x20;done = true;
                //printf("PLP\n");
                //The effect of changing this flag is delayed 1 instruction. 
                //Interrupt. COUDL THIS BE AN ISSUEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEE
                //^ lol prolly not
                //unless u want like cycle accurate emu but pls dont tell me you finna speedrun sum shit like
            //speedrn to hell twis
                //fr
        //sybau
                //cycles_taken +=4;
            break;
            case 0x48: //PHA
                WRITE(0x0100 + rSP,rA);
                rSP--;done = true;
                //printf("PHA\n");
                //cycles_taken +=3;
            break;
            case 0x68: //PLA
                rSP++;done = true;
                //printf("PLA\n");
                rA = FETCH(0x0100 + rSP);
                set_ZERO(rA == 0); set_NEGATIVE(rA & 0x80);
                //cycles_taken +=4;
            break;
            case 0x88: //DEY
                rY--; set_ZERO(rY == 0); set_NEGATIVE(rY & 0x80);done = true;
                //cycles_taken +=2; 
            break;
            case 0xA8: //TAY
                rY = rA; //cycles_taken +=2;
                set_ZERO(rY == 0);    set_NEGATIVE(rY & 0x80); done = true;
                break;
            break;
            case 0xC8: //INY
                rY++; set_ZERO(rY == 0); set_NEGATIVE(rY & 0x80);done = true;
                //cycles_taken +=2; 
            break;
            case 0xE8: //INX
                rX++; set_ZERO(rX == 0); set_NEGATIVE(rX & 0x80);done = true;
                //cycles_taken +=2; 
            break;
        }

        //make this switch case. LDY instructions
        if (op == 0xA0) {address = ADDR_IMMEDIATE();done = true; //LDY #i
            rY = FETCH(address);set_ZERO(rY == 0);    set_NEGATIVE(rY & 0x80);  return;
        } else
        if (op == 0xA4) {address = ADDR_ZERO_PAGE();done = true; //LDY d
            rY = FETCH(address);set_ZERO(rY == 0);    set_NEGATIVE(rY & 0x80);  return;
        } else
        if (op == 0xAC) {address = ADDR_ABSOLUTE();done = true;//LDY a
            rY = FETCH(address);set_ZERO(rY == 0);done = true;    set_NEGATIVE(rY & 0x80);  return;
        } else
        if (op == 0xB4) {address = ADDR_ZERO_PAGE_INDEXED_X(); //LDY d,x 
            rY = FETCH(address);set_ZERO(rY == 0);done = true;    set_NEGATIVE(rY & 0x80);  return;
        } else
        if (op == 0xBC) {address = ADDR_ABSOLUTE_INDEXED_X();  //LDY a,x
            rY = FETCH(address);set_ZERO(rY == 0);done = true;    set_NEGATIVE(rY & 0x80);  return;
        } 

        
        if (op == 0x84) {done = true;
            address = ADDR_ZERO_PAGE(); //STY d
            WRITE(address,rY); return;
            //cycles_taken+=3;
        } else
        if (op == 0x8C) {done = true;
            address = ADDR_ABSOLUTE(); //STY a
            WRITE(address,rY); return;
            //cycles_taken+=4; 
        } else
        if (op == 0x94) {done = true;
            address = ADDR_ZERO_PAGE_INDEXED_X(); //STY d,y 
            WRITE(address,rY); return;
            //cycles_taken+=4;
        }

    }

    void CPU_BLOCK::INT_ALU() {

        uint8_t hi = op & 0xF0; //high nibble of op code
        uint8_t is_odd = (hi >> 4) % 2; //get even/odd bc its split in the chart
        uint8_t lo = op & 0x0F; //low nibble of op code
        uint8_t inst = (hi - (is_odd * 0xF)) & 0xF0; //Fucked up and evil decoding logic
        uint8_t addressing_type = lo + (is_odd << 4); //More of that

        uint16_t address; //Operand address

        //This is really col I can cut down onl like 49 instructions by splittin them based on address mode x instruction type

        //Decode instruction DATA mod (Operand)
        switch (addressing_type) {
            case (0x01): address = ADDR_INDEXED_INDIRECT();    break;
            case (0x05): address = ADDR_ZERO_PAGE();           break;
            case (0x09): address = ADDR_IMMEDIATE();           break;
            case (0x0D): address = ADDR_ABSOLUTE();            break;
            case (0x11): address = ADDR_INDIRECT_INDEXED();    break;
            case (0x15): address = ADDR_ZERO_PAGE_INDEXED_X(); break;
            case (0x19): address = ADDR_ABSOLUTE_INDEXED_Y();  break;
            case (0x1D): address = ADDR_ABSOLUTE_INDEXED_X();  break;
        } 

        //Decode instruction TYPE
        //This decodes differently from the rest, it splits the high and low nybble
        switch (inst) {
            case (0x00) : //ORA
                rA |= FETCH(address);done = true;
                set_ZERO(rA == 0);    
                set_NEGATIVE(rA & 0x80); 
                if (page_crossed) { cycles_taken++; } //Page cross penalty
            break;
            case (0x20): //AND
                rA &= FETCH(address);done = true;
                set_ZERO(rA == 0);    
                set_NEGATIVE(rA & 0x80); 
                if (page_crossed) { cycles_taken++; } //Page cross penalty
            break;
            case (0x40): //EOR
                rA ^= FETCH(address);done = true;
                set_ZERO(rA == 0);    
                set_NEGATIVE(rA & 0x80); 
                if (page_crossed) { cycles_taken++; } //Page cross penalty
            break;
            case (0x60): //ADC 
            {
                uint8_t val_at_addr = FETCH(address);done = true;
                uint8_t old_rA = rA;
                uint16_t res = old_rA + val_at_addr + get_CARRY();
                uint8_t output = res & 0xFF;
                rA = output; //output

                //Overflow flag 
                //https://forums.nesdev.org/viewtopic.php?t=6331
                set_OVERFLOW((~(old_rA ^ val_at_addr) & (old_rA ^ output) & 0x80) != 0);
                
                set_CARRY(res > 0xFF);
                set_ZERO(rA == 0);    
                set_NEGATIVE(rA & 0x80); 
                //if (page_crossed) { cycles_taken++; } //Page cross penalty
            break; 
            }
            case (0x80): //STA
                WRITE(address,rA);done = true;
                
            break;
            case (0xA0): //LDA
            //(one of these is an 0x8000 absolute rom thing like JSR)                                   ----------^
                //printf("LDA, loading A to be %x\n",addrsess);
                rA = FETCH(address);done = true;
                //printf("%x\n\n\n\n",address);
                set_ZERO(rA == 0);    
                set_NEGATIVE(rA & 0x80); 
                if (page_crossed) { cycles_taken++; }
            break;
            case (0xC0): //CMP 
            {done = true;
                uint8_t can_a_nes_borrow_a_french_fry = 1 - get_CARRY();

                uint8_t val_at_addr = FETCH(address);
                uint8_t old_rA = rA;

                uint16_t res = rA - val_at_addr - can_a_nes_borrow_a_french_fry;
                uint8_t output = res & 0xFF;

                //Overflow flag
                set_OVERFLOW(((old_rA ^ rA) & (old_rA ^ val_at_addr) & 0x80) != 0);
                
                set_CARRY(rA >= val_at_addr);
                set_ZERO(rA == val_at_addr);    
                set_NEGATIVE((rA - val_at_addr) & 0x80);
                //set_NEGATIVE(rA & 0x80); 
                if (page_crossed) { cycles_taken++; }
            break;
            }
            case (0xE0): //SBC]
            {done = true;
                uint8_t can_a_nes_borrow_a_french_fry = 1 - get_CARRY();

                uint8_t val_at_addr = FETCH(address);
                uint8_t old_rA = rA;

                uint16_t res = rA - val_at_addr - can_a_nes_borrow_a_french_fry;
                uint8_t output = res & 0xFF;
                rA = output; //output

                //Overflow flag
                set_OVERFLOW(((old_rA ^ rA) & (old_rA ^ val_at_addr) & 0x80) != 0);
                
                set_CARRY(res < 0x100);
                //set_CARRY(res <= 0xFF);
                set_ZERO(rA == 0);    
                set_NEGATIVE(rA & 0x80); 
                
                

                if (page_crossed) { cycles_taken++; }
            break;
        }
        }

        

    }

    void CPU_BLOCK::INT_RMW() {

        uint16_t address; //Operand address

        //LDX
        if (op == 0xA2) {address = ADDR_IMMEDIATE();done = true;  //LDX #i
            rX = FETCH(address);set_ZERO(rX == 0);    set_NEGATIVE(rX & 0x80);  return;
        }
        if (op == 0xA6) {address = ADDR_ZERO_PAGE();done = true;//LDX d
            rX = FETCH(address); set_ZERO(rX == 0);    set_NEGATIVE(rX & 0x80);   return;
        } 
        if (op == 0xAE) {address = ADDR_ABSOLUTE();done = true; //LDX a
            rX = FETCH(address); set_ZERO(rX == 0);    set_NEGATIVE(rX & 0x80);  return;
        }
        if (op == 0xB6) {address = ADDR_ZERO_PAGE_INDEXED_Y();done = true;//LDX d,y 
            rX = FETCH(address); set_ZERO(rX == 0);    set_NEGATIVE(rX & 0x80);  return;
        } 
        if (op == 0xBE) {address = ADDR_ABSOLUTE_INDEXED_Y();done = true;  //LDX a,y
            rX = FETCH(address); set_ZERO(rX == 0);    set_NEGATIVE(rX & 0x80);  return;
        }
        
        //STX
        if (op == 0x86) {address = ADDR_ZERO_PAGE();done = true; //STX d
            WRITE(address,rX); return;
            //cycles_taken+=3;
        } 
        if (op == 0x8E) {address = ADDR_ABSOLUTE();done = true; //STX a
            WRITE(address,rX); return;
            //cycles_taken+=4;
        }
        if (op == 0x96) {address = ADDR_ZERO_PAGE_INDEXED_Y();done = true; //STX d,y 
            WRITE(address,rX); return;
            //cycles_taken+=4;
        } 

        //Txx
        switch (op) {
            case 0x8A:done = true; //TXA 
                rA = rX; //cycles_taken += 2;
                set_ZERO(rA == 0);    
                set_NEGATIVE(rA & 0x80); 
            break;
            case 0xAA:done = true; //TAX 
                rX = rA; //cycles_taken += 2;
                set_ZERO(rX == 0);    
                set_NEGATIVE(rX & 0x80); 
            break;
            case 0x9A: //TXS 
                rSP = rX; done = true;
            break;
            case 0xBA:done = true; //TSX 
                rX = rSP; //cycles_taken += 2;
                set_ZERO(rX == 0);    
                set_NEGATIVE(rX & 0x80); 
            break;
        }


        //ROL!!!
        switch (op) {
            case 0x2A: //ROL accum     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint8_t new_carry = (rA >> 7) & 1;

                rA = (rA << 1) | old_carry; //add back

                set_CARRY(new_carry);
                set_ZERO(rA == 0);
                set_NEGATIVE((rA >> 7) & 1);

                //cycles_taken += 2;
            }            break;
            case 0x26: //ROL zp     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint16_t addr = ADDR_ZERO_PAGE();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod >> 7) & 1;
                mod = (mod << 1) | (old_carry); //add back
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //cycles_taken += 5;
            }            break;
            case 0x2E: //ROL a     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint16_t addr = ADDR_ABSOLUTE();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod >> 7) & 1;
                mod = (mod << 1) | (old_carry); //add back
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //cycles_taken += 6;
            }            break;
            case 0x36: //ROL dx     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint16_t addr = ADDR_ZERO_PAGE_INDEXED_X();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod >> 7) & 1;
                mod = (mod << 1) | (old_carry); //add back
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //cycles_taken += 6;
            }            break;
            case 0x3E: //ROL ax     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint16_t addr = ADDR_ABSOLUTE_INDEXED_X();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod >> 7) & 1;
                mod = (mod << 1) | (old_carry); //add back
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //cycles_taken += 7;
            }            break;

        } 
        //ASL!!!
        switch (op) {
            case 0x0A: //accumulator
            {done = true;
                uint8_t new_carry = (rA >> 7) & 1;

                rA <<= 1;

                set_CARRY(new_carry);
                set_ZERO(rA == 0);
                set_NEGATIVE((rA >> 7) & 1);

                //cycles_taken += 2;
            }            break;
            case 0x06: //ASL zp     
            {done = true;
                uint16_t addr = ADDR_ZERO_PAGE();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod >> 7) & 1;
                mod = (mod << 1);
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                cycles_taken += 5;
            }            break;
            case 0x0E: //ASL a     
            {done = true;
                uint16_t addr = ADDR_ABSOLUTE();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod >> 7) & 1;
                mod = (mod << 1);
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //cycles_taken += 6;
            }            break;
            case 0x16: //ASL dx     
            {done = true;
                uint16_t addr = ADDR_ZERO_PAGE_INDEXED_X();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod >> 7) & 1;
                mod = (mod << 1);
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //cycles_taken += 6;
            }            break;
            case 0x1E: //ASL ax     
            {done = true;
                uint16_t addr = ADDR_ABSOLUTE_INDEXED_X();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod >> 7) & 1;
                mod = (mod << 1);
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //cycles_taken += 7;
            }            break;

        } 


        
        


        //ROR!!
        switch (op) {
            case 0x6A: //ROR accum     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint8_t new_carry = (rA) & 1;

                rA = (rA >> 1) | (old_carry << 7); //add back

                set_CARRY(new_carry);
                set_ZERO(rA == 0);
                set_NEGATIVE((rA >> 7) & 1);

                //cycles_taken += 2;
            }
            break;

            case 0x66: //ROR zp     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint16_t addr = ADDR_ZERO_PAGE();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod) & 1;
                mod = (mod >> 1) | (old_carry << 7); //add back
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //////cycles_taken += 5;
            }            break;
            case 0x6E: //ROR a     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint16_t addr = ADDR_ABSOLUTE();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod) & 1;
                mod = (mod >> 1) | (old_carry << 7); //add back
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                cycles_taken += 6;
            }            break;
            case 0x76: //ROR dx     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint16_t addr = ADDR_ZERO_PAGE_INDEXED_X();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod) & 1;
                mod = (mod >> 1) | (old_carry << 7); //add back
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //cycles_taken += 6;
            }            break;
            case 0x7E: //ROR ax     
            {done = true;
                uint8_t old_carry = get_CARRY(); //borrow dat carry
                uint16_t addr = ADDR_ABSOLUTE_INDEXED_X();
                uint8_t mod = FETCH(addr);                uint8_t new_carry = (mod) & 1;
                mod = (mod >> 1) | (old_carry << 7); //add back
                set_CARRY(new_carry);set_ZERO(mod == 0); set_NEGATIVE((mod >> 7) & 1);
                WRITE(addr,mod);
                //cycles_taken += 7;
            }            break;

        }


        //SHIFT!, Rotate
        switch (op) {
            case 0x4A: //LSR accum     
            {done = true;
                set_CARRY(rA & 0x1);
                rA = rA >> 1;
                set_ZERO(rA == 0);
                set_NEGATIVE(0);
                //cycles_taken +=2;

            }
            break;
            case 0x46: //LSR zp   
            {done = true;
                uint16_t addr = ADDR_ZERO_PAGE();
                uint8_t mod = FETCH(addr);

                set_CARRY(mod & 1);
                mod = mod >> 1;
                set_ZERO(mod == 0);
                set_NEGATIVE(0);
                WRITE(addr,mod);
                //cycles_taken += 5;

            }
            break;
            case 0x56: //LSR zp,x  
            {done = true;
                uint16_t addr = ADDR_ZERO_PAGE_INDEXED_X();
                uint8_t mod = FETCH(addr);
                
                set_CARRY(mod & 1);
                mod = mod >> 1;
                set_ZERO(mod == 0);
                set_NEGATIVE(0);
                WRITE(addr,mod);
                //cycles_taken += 6;

            }
                       
            break;
            case 0x4E: //LSR abs       
            {done = true;
                uint16_t addr = ADDR_ABSOLUTE();
                uint8_t mod = FETCH(addr);
                
                set_CARRY(mod & 1);
                mod = mod >> 1;
                set_ZERO(mod == 0);
                set_NEGATIVE(0);
                WRITE(addr,mod);
                //cycles_taken += 6;

            }
            break;
            case 0x5E: //LSR abs,x        
            {done = true;
                uint16_t addr = ADDR_ABSOLUTE_INDEXED_X();
                uint8_t mod = FETCH(addr);
                
                set_CARRY(mod & 1);
                mod = mod >> 1;
                set_ZERO(mod == 0);
                set_NEGATIVE(0);
                WRITE(addr,mod);
                //cycles_taken += 7;

            }
            break;
        }





        //DecInc    (PLEASE COMAPCT IT)
        //dont feel like it ^_^
        switch (op) {
            case 0xCA: //DEX
                rX--; set_ZERO(rX == 0); set_NEGATIVE(rX & 0x80);done = true;
                //cycles_taken +=2; 
            break;
            case 0xC6: //DEC d    (zp)
                {
                uint16_t address = ADDR_ZERO_PAGE();
                uint8_t val = FETCH(address);
                val--; set_ZERO(val == 0); set_NEGATIVE(val & 0x80);done = true;
                WRITE(address,val);
                //cycles_taken +=5; 
                }
            break;
            case 0xE6: //INC d    (zp)
                {
                uint16_t address = ADDR_ZERO_PAGE();
                uint8_t val = FETCH(address);
                val++; set_ZERO(val == 0); set_NEGATIVE(val & 0x80);done = true;
                WRITE(address,val);
                //cycles_taken +=5; 
                }
            break;
            case 0xEE: //INC a    (zp)
                {
                
                uint16_t address = ADDR_ABSOLUTE();
                uint8_t val = FETCH(address);
                val++; set_ZERO(val == 0); set_NEGATIVE(val & 0x80);done = true;
                WRITE(address,val);
                //cycles_taken +=5; 
                }
            break;
            case 0xCE: //DEC a    (zp)
                {
                uint16_t address = ADDR_ABSOLUTE();
                uint8_t val = FETCH(address);
                val--; set_ZERO(val == 0); set_NEGATIVE(val & 0x80);done = true;
                WRITE(address,val);
                //cycles_taken +=5; 
                }
            break;
            case 0xD6: //DEC d,x    (zp)
                {
                uint16_t address = ADDR_ZERO_PAGE_INDEXED_X();
                uint8_t val = FETCH(address);
                val--; set_ZERO(val == 0); set_NEGATIVE(val & 0x80);done = true;
                WRITE(address,val);
                //cycles_taken +=5; 
                }
            break;
            case 0xF6: //INC d,x    (zp)
                {
                uint16_t address = ADDR_ZERO_PAGE_INDEXED_X();
                uint8_t val = FETCH(address);
                val++; set_ZERO(val == 0); set_NEGATIVE(val & 0x80);done = true;
                WRITE(address,val);
                //cycles_taken +=5; 
                }
            break;
            case 0xFE: //INC a,x    (zp)
                {
                uint16_t address = ADDR_ABSOLUTE_INDEXED_X();
                uint8_t val = FETCH(address);
                val++; set_ZERO(val == 0); set_NEGATIVE(val & 0x80);done = true;
                WRITE(address,val);
                //cycles_taken +=5; 
                }
            break;
            case 0xDE: //DEC a,x    (zp)
                {
                uint16_t address = ADDR_ABSOLUTE_INDEXED_X();
                uint8_t val = FETCH(address);
                val--; set_ZERO(val == 0); set_NEGATIVE(val & 0x80);done = true;
                WRITE(address,val);
                cycles_taken +=5; 
                }
            break;



        }

    }

    void CPU_BLOCK::INT_DATA() {

    }

    
    //HELPERS
    void CPU_BLOCK::CPU_RESET() {
        printf("RESET!\n");
        RESET = true;
        // uint8_t lo = FETCH(0xFFFC);
        // uint8_t hi = FETCH(0xFFFD);
        // PC = (hi << 8) | lo;
        // //cycles_taken += 7;
        //Jump to address in $FFFC and $FFFD. 16 bit.
    }

    //Do not set IRQ by setting irq = true! this ensures B flag is cleared, which is the only way software can distinguish between
    //A BRK and a hardware IRQ.
    void CPU_BLOCK::HIT_IRQ(bool line) {
        if (line) {
            rSR = rSR & ~(1 << 4) | (0 << 4); //Clear the BRK;
            IRQ = true;
        } else {
            //Should i make this IRQ = false? it might fuck with the BRK command........ maybe.
            //We'll have to do some testing to see if that happens or if im legitimately crazy.
        }
    }

    //Page Cross Penalty
    bool CPU_BLOCK::PCP(uint8_t OLD, uint8_t NEW) {
        if ((OLD & 0xFF00) != (NEW & 0xFF00)) { return true; } return false;
    }







    //CYCLER




    //CYCLER

    //Main Cycler
    void CPU_BLOCK::CPU_CYCLE() {
        page_crossed = 0;        cycles_taken = 0;      done = false;

        //if (total_cycles > 0x71AA9E ) printf("STARTOFCYC>>>>>0x%04X\n",PC);
        
        //Interrupt vectors:
        //NMI:     $FFFA    //Triggered by the PPU VBlank
        //RESET:   $FFFC    
        //IRQ/BRK: $FFFE    //INT Requet, Maskable, Disableable with SEI, Enalbe with CLI.
        //Read more about this, alot off things can trigger it.

        

        //Funny, LDA(d),y is 0xB1, because its 0xA0 +11 offset.
        //uint8_t meow = 0xB1; //opcode
                    
        if (NMI || IRQ || RESET) {
            
            uint8_t n_rSR = rSR;

            //Handle software IRQ!
            if (FETCH(PC) == 0x00) {
                n_rSR |= (1 << 4); //set B fag
            } else {
                n_rSR &= ~(1 << 4); //Clear B flag
            }


            //Push PC to stack
            WRITE(0x0100 + rSP, (PC >> 8) & 0xFF);
            rSP--;
            WRITE(0x0100 + rSP, PC & 0xFF);
            rSP--;
            //Push Status
            WRITE(0x0100 + rSP, n_rSR);
            rSP--;
            uint16_t target; //goto vector targetzzzz
            
            //Set intDIS flag
            set_IntDIS(true);

            if (RESET) {
                target = FETCH(0xFFFC) | (FETCH(0xFFFD) << 8); printf("RST\n"); 
            }
            if (NMI)   {
                target = FETCH(0xFFFA) | (FETCH(0xFFFB) << 8); //printf("NMI\n");
            }
            if (IRQ)   { //IRQ/BRK
                target = FETCH(0xFFFE) | (FETCH(0xFFFF) << 8); printf("IRQ/BRK at Cy:%04x\n",total_cycles);
                
            }

                        
            PC = target;
            NMI = IRQ = RESET = false; //Clear Interrupts
            cycles_taken += 7;
            //PRINT_DEBUG_REGISTERS();

        }
        else
        {
            //if (debug) PRINT_DEBUG_PC_PREVIEW(); //Print something like >$0607  [TH]     IS     IS      RA      M!

            this->op = FETCH(PC); //READ THE OPCODE!!! BUT dont advance it.

            //printf("%d\n",cycdata[op][1]);

            cycles_taken += cycdata[op][1]; //Cycle table
            
            //if (total_cycles >= 0x071AAC3D) {
            //Do something like this to test for a point at cycle
            if (debug) {
            //if (total_cycles >= 0x73018c){ 
            //if (total_cycles > 0x0070B2D5) {
            //if (total_cycles >= 0x48484848484848480070C4A9) {
            //if (total_cycles >= 0x0077AE16) { //wait stupid
                if (PC != 0x800A && PC != 0x800D) {
                    PRINT_DEBUG_PC_PREVIEW(); 
                    DEBUG_OUTPUT_OP(); printf("\tCycle: 0x%08X",total_cycles); 
                    printf("\n");
                    PRINT_DEBUG_REGISTERS();
                    printf("_____RESULT__BELOW_____________\n");
                }
            }

            //NOW PC IS DATA


            PC++; //SUPER IMPORTANT BY THE WAY advance PC counter to data!

            //Opcode Matrix : pre-decoding [CNT,ALU,RMW,DAT]
            uint8_t nib = this->op & 0xF;
            
            //printf("\t: optype:");
            //Check if this is an CONTROL op
            if (nib == 0x0 || nib == 0x4 || nib == 0x8 || nib == 0xC) { 
                INT_CONTROL();
            }
            //Check if this is an ALU op
            if (nib == 0x1 || nib == 0x5 || nib == 0x9 || nib == 0xD) { 
                INT_ALU();
                //printf("ALU\n");
            }
            //Check if this is an Read Modify Write op
            if (nib == 0x2 || nib == 0x6 || nib == 0xA || nib == 0xE) { 
                INT_RMW();
                //printf("RMW\n");
            }
            //Check if this is an MOVEMENT op
            if (nib == 0x3 || nib == 0x7 || nib == 0xB || nib == 0xF) { 
                INT_DATA();
                //printf("DAT\n");
            }

            

            if (!done) {  //unimplemented addys
                PRINT_DEBUG_PC_PREVIEW();
                printf("! WARN ! Inst: 0x%02X not supported!.. Dumbass\n\n",op);
                printf("SLEEPING 20\n.\n.\n.\n");
                PRINT_DEBUG_REGISTERS();
                printf(".\n%08X",total_cycles);
                printf(".\n");
                PRINT_RAM_DUMP(0,0x100);
                printf("\n");
                //std::this_thread::sleep_for(std::chrono::milliseconds(200000000));   
            }

        }

        //Advance PPU by cycles taken (might add 513 cycles for OAMDMA)
        for (int i = 0; i < cycles_taken; i++) {
            //Run 3 ppu cycles per
            for (int ppu_steps = 0; ppu_steps < 3; ppu_steps++) {
                parent->PPU.PPU_STEP();
            }
        }

        total_cycles += cycles_taken;

        //        printf("END ON PC:%04X",PC);
        
        
        //if (total_cycles > 0x71AA9E ) printf("ENDOFCYC>>>>>0x%04X\n",PC);

        
    }


    //Flag helpers
    //Flag helpers
    //Flag helpers
    //Flag helpers
    //Flag helpers
    //Flag helpers


    void CPU_BLOCK::set_CARRY(bool state) {
        rSR = rSR & ~(1 << 0) | (state << 0);
    }
    void CPU_BLOCK::set_ZERO(bool state) {
        rSR = rSR & ~(1 << 1) | (state << 1);
    }
    void CPU_BLOCK::set_IntDIS(bool state) {
        rSR = rSR & ~(1 << 2) | (state << 2);
    }
    void CPU_BLOCK::set_DECIMAL(bool state) {
        rSR = rSR & ~(1 << 3) | (state << 3);
    }
    void CPU_BLOCK::set_OVERFLOW(bool state) {
        rSR = rSR & ~(1 << 6) | (state << 6);
    }
    void CPU_BLOCK::set_NEGATIVE(bool state) {
        rSR = rSR & ~(1 << 7) | (state << 7);
    }

    bool CPU_BLOCK::get_CARRY()    { return rSR      & 0x01;}
    bool CPU_BLOCK::get_ZERO()     { return rSR >> 1 & 0x01;}
    bool CPU_BLOCK::get_IntDIS()   { return rSR >> 2 & 0x01;}
    bool CPU_BLOCK::get_DECIMAL()  { return rSR >> 3 & 0x01;}
    bool CPU_BLOCK::get_OVERFLOW() { return rSR >> 6 & 0x01;}
    bool CPU_BLOCK::get_NEGATIVE() { return rSR >> 7 & 0x01;}



    //Debug
    //Debug
    //Debug
    //Debug
    //Debug
    //Debug

    void CPU_BLOCK::PRINT_RAM_DUMP(uint16_t lo, uint16_t hi) {
        printf("\t");
        for (int i = 0; i <= 0xF;i++) {
            printf("+%x \t",i);
            
        } printf("\n");
        for (int y = lo; y <= hi;y+= 16) {
            printf("$%04x\t",y);
            for (int i = 0; i < 16;i++) {
                printf("%02X\t",FETCH(i+y));
                
            } printf("\n");
        }
        printf("\n");
    }

    void CPU_BLOCK::PRINT_DEBUG_REGISTERS() {
        printf("Registers:\n");
        printf("X: %02x",rX);
        printf(" | Y: %02x",rY);
        printf(" | A: %02x\n",rA);
        printf("PC: %04x",PC);
        printf(" | SP: %04x\n",rSP);
        printf("C:%x\t",get_CARRY());
        printf("Z:%x\t",get_ZERO());
        printf("I:%x\t",get_IntDIS());
        printf("D:%x\t",get_DECIMAL());
        printf("O:%x\t",get_OVERFLOW());
        printf("N:%x\t",get_NEGATIVE());
        printf("\n");

    }
    
    void CPU_BLOCK::PRINT_DEBUG_PC_PREVIEW() {
        printf(">$%04X",PC);
        printf("\t{%02X}\t",FETCH(PC));
        printf(" %02X\t",FETCH(PC+1));
        printf(" %02X\t",FETCH(PC+2));
        printf(" %02X\t",FETCH(PC+3));
        printf(" %02X\t | ",FETCH(PC+4));
    }


    //I ripped this method straight out of chatgpt bc im not going typing isntructions for 3 hours
    void CPU_BLOCK::DEBUG_OUTPUT_OP() {
        static const char *table[256] = {
            /* 0x00 */ "0x00: BRK",
            /* 0x01 */ "0x01: ORA (d,x)",
            /* 0x02 */ "0x02: XXX",
            /* 0x03 */ "0x03: XXX",
            /* 0x04 */ "0x04: NOP (d)",
            /* 0x05 */ "0x05: ORA d",
            /* 0x06 */ "0x06: ASL d",
            /* 0x07 */ "0x07: XXX",
            /* 0x08 */ "0x08: PHP",
            /* 0x09 */ "0x09: ORA #imm",
            /* 0x0A */ "0x0A: ASL A",
            /* 0x0B */ "0x0B: XXX",
            /* 0x0C */ "0x0C: NOP a",
            /* 0x0D */ "0x0D: ORA a",
            /* 0x0E */ "0x0E: ASL a",
            /* 0x0F */ "0x0F: XXX",
    
            /* 0x10 */ "0x10: BPL rel",
            /* 0x11 */ "0x11: ORA (d),y",
            /* 0x12 */ "0x12: XXX",
            /* 0x13 */ "0x13: XXX",
            /* 0x14 */ "0x14: NOP d,x",
            /* 0x15 */ "0x15: ORA d,x",
            /* 0x16 */ "0x16: ASL d,x",
            /* 0x17 */ "0x17: XXX",
            /* 0x18 */ "0x18: CLC",
            /* 0x19 */ "0x19: ORA a,y",
            /* 0x1A */ "0x1A: XXX",
            /* 0x1B */ "0x1B: XXX",
            /* 0x1C */ "0x1C: NOP a,x",
            /* 0x1D */ "0x1D: ORA a,x",
            /* 0x1E */ "0x1E: ASL a,x",
            /* 0x1F */ "0x1F: XXX",
    
            /* 0x20 */ "0x20: JSR a",
            /* 0x21 */ "0x21: AND (d,x)",
            /* 0x22 */ "0x22: XXX",
            /* 0x23 */ "0x23: XXX",
            /* 0x24 */ "0x24: BIT d",
            /* 0x25 */ "0x25: AND d",
            /* 0x26 */ "0x26: ROL d",
            /* 0x27 */ "0x27: XXX",
            /* 0x28 */ "0x28: PLP",
            /* 0x29 */ "0x29: AND #imm",
            /* 0x2A */ "0x2A: ROL A",
            /* 0x2B */ "0x2B: XXX",
            /* 0x2C */ "0x2C: BIT a",
            /* 0x2D */ "0x2D: AND a",
            /* 0x2E */ "0x2E: ROL a",
            /* 0x2F */ "0x2F: XXX",
    
            /* 0x30 */ "0x30: BMI rel",
            /* 0x31 */ "0x31: AND (d),y",
            /* 0x32 */ "0x32: XXX",
            /* 0x33 */ "0x33: XXX",
            /* 0x34 */ "0x34: NOP d,x",
            /* 0x35 */ "0x35: AND d,x",
            /* 0x36 */ "0x36: ROL d,x",
            /* 0x37 */ "0x37: XXX",
            /* 0x38 */ "0x38: SEC",
            /* 0x39 */ "0x39: AND a,y",
            /* 0x3A */ "0x3A: XXX",
            /* 0x3B */ "0x3B: XXX",
            /* 0x3C */ "0x3C: NOP a,x",
            /* 0x3D */ "0x3D: AND a,x",
            /* 0x3E */ "0x3E: ROL a,x",
            /* 0x3F */ "0x3F: XXX",
    
            /* 0x40 */ "0x40: RTI",
            /* 0x41 */ "0x41: EOR (d,x)",
            /* 0x42 */ "0x42: XXX",
            /* 0x43 */ "0x43: XXX",
            /* 0x44 */ "0x44: NOP d",
            /* 0x45 */ "0x45: EOR d",
            /* 0x46 */ "0x46: LSR d",
            /* 0x47 */ "0x47: XXX",
            /* 0x48 */ "0x48: PHA",
            /* 0x49 */ "0x49: EOR #imm",
            /* 0x4A */ "0x4A: LSR A",
            /* 0x4B */ "0x4B: XXX",
            /* 0x4C */ "0x4C: JMP a",
            /* 0x4D */ "0x4D: EOR a",
            /* 0x4E */ "0x4E: LSR a",
            /* 0x4F */ "0x4F: XXX",
    
            /* 0x50 */ "0x50: BVC rel",
            /* 0x51 */ "0x51: EOR (d),y",
            /* 0x52 */ "0x52: XXX",
            /* 0x53 */ "0x53: XXX",
            /* 0x54 */ "0x54: NOP d,x",
            /* 0x55 */ "0x55: EOR d,x",
            /* 0x56 */ "0x56: LSR d,x",
            /* 0x57 */ "0x57: XXX",
            /* 0x58 */ "0x58: CLI",
            /* 0x59 */ "0x59: EOR a,y",
            /* 0x5A */ "0x5A: XXX",
            /* 0x5B */ "0x5B: XXX",
            /* 0x5C */ "0x5C: NOP a,x",
            /* 0x5D */ "0x5D: EOR a,x",
            /* 0x5E */ "0x5E: LSR a,x",
            /* 0x5F */ "0x5F: XXX",
    
            /* 0x60 */ "0x60: RTS",
            /* 0x61 */ "0x61: ADC (d,x)",
            /* 0x62 */ "0x62: XXX",
            /* 0x63 */ "0x63: XXX",
            /* 0x64 */ "0x64: NOP d",
            /* 0x65 */ "0x65: ADC d",
            /* 0x66 */ "0x66: ROR d",
            /* 0x67 */ "0x67: XXX",
            /* 0x68 */ "0x68: PLA",
            /* 0x69 */ "0x69: ADC #imm",
            /* 0x6A */ "0x6A: ROR A",
            /* 0x6B */ "0x6B: XXX",
            /* 0x6C */ "0x6C: JMP (a)",
            /* 0x6D */ "0x6D: ADC a",
            /* 0x6E */ "0x6E: ROR a",
            /* 0x6F */ "0x6F: XXX",
    
            /* 0x70 */ "0x70: BVS rel",
            /* 0x71 */ "0x71: ADC (d),y",
            /* 0x72 */ "0x72: XXX",
            /* 0x73 */ "0x73: XXX",
            /* 0x74 */ "0x74: NOP d,x",
            /* 0x75 */ "0x75: ADC d,x",
            /* 0x76 */ "0x76: ROR d,x",
            /* 0x77 */ "0x77: XXX",
            /* 0x78 */ "0x78: SEI",
            /* 0x79 */ "0x79: ADC a,y",
            /* 0x7A */ "0x7A: XXX",
            /* 0x7B */ "0x7B: XXX",
            /* 0x7C */ "0x7C: NOP a,x (JMP abs,x unofficial)",
            /* 0x7D */ "0x7D: ADC a,x",
            /* 0x7E */ "0x7E: ROR a,x",
            /* 0x7F */ "0x7F: XXX",
    
            /* 0x80 */ "0x80: NOP #imm",
            /* 0x81 */ "0x81: STA (d,x)",
            /* 0x82 */ "0x82: XXX",
            /* 0x83 */ "0x83: XXX",
            /* 0x84 */ "0x84: STY d",
            /* 0x85 */ "0x85: STA d",
            /* 0x86 */ "0x86: STX d",
            /* 0x87 */ "0x87: XXX",
            /* 0x88 */ "0x88: DEY",
            /* 0x89 */ "0x89: XXX",
            /* 0x8A */ "0x8A: TXA",
            /* 0x8B */ "0x8B: XXX",
            /* 0x8C */ "0x8C: STY a",
            /* 0x8D */ "0x8D: STA a",
            /* 0x8E */ "0x8E: STX a",
            /* 0x8F */ "0x8F: XXX",
    
            /* 0x90 */ "0x90: BCC rel",
            /* 0x91 */ "0x91: STA (d),y",
            /* 0x92 */ "0x92: XXX",
            /* 0x93 */ "0x93: XXX",
            /* 0x94 */ "0x94: STY d,x",
            /* 0x95 */ "0x95: STA d,x",
            /* 0x96 */ "0x96: STX d,y",
            /* 0x97 */ "0x97: XXX",
            /* 0x98 */ "0x98: TYA",
            /* 0x99 */ "0x99: STA a,y",
            /* 0x9A */ "0x9A: TXS",
            /* 0x9B */ "0x9B: XXX",
            /* 0x9C */ "0x9C: XXX",
            /* 0x9D */ "0x9D: STA a,x",
            /* 0x9E */ "0x9E: XXX",
            /* 0x9F */ "0x9F: XXX",
    
            /* 0xA0 */ "0xA0: LDY #imm",
            /* 0xA1 */ "0xA1: LDA (d,x)",
            /* 0xA2 */ "0xA2: LDX #imm",
            /* 0xA3 */ "0xA3: XXX",
            /* 0xA4 */ "0xA4: LDY d",
            /* 0xA5 */ "0xA5: LDA d",
            /* 0xA6 */ "0xA6: LDX d",
            /* 0xA7 */ "0xA7: XXX",
            /* 0xA8 */ "0xA8: TAY",
            /* 0xA9 */ "0xA9: LDA #imm",
            /* 0xAA */ "0xAA: TAX",
            /* 0xAB */ "0xAB: XXX",
            /* 0xAC */ "0xAC: LDY a",
            /* 0xAD */ "0xAD: LDA a",
            /* 0xAE */ "0xAE: LDX a",
            /* 0xAF */ "0xAF: XXX",
    
            /* 0xB0 */ "0xB0: BCS rel",
            /* 0xB1 */ "0xB1: LDA (d),y",
            /* 0xB2 */ "0xB2: XXX",
            /* 0xB3 */ "0xB3: XXX",
            /* 0xB4 */ "0xB4: LDY d,x",
            /* 0xB5 */ "0xB5: LDA d,x",
            /* 0xB6 */ "0xB6: LDX d,y",
            /* 0xB7 */ "0xB7: XXX",
            /* 0xB8 */ "0xB8: CLV",
            /* 0xB9 */ "0xB9: LDA a,y",
            /* 0xBA */ "0xBA: TSX",
            /* 0xBB */ "0xBB: XXX",
            /* 0xBC */ "0xBC: LDY a,x",
            /* 0xBD */ "0xBD: LDA a,x",
            /* 0xBE */ "0xBE: LDX a,y",
            /* 0xBF */ "0xBF: XXX",
    
            /* 0xC0 */ "0xC0: CPY #imm",
            /* 0xC1 */ "0xC1: CMP (d,x)",
            /* 0xC2 */ "0xC2: XXX",
            /* 0xC3 */ "0xC3: XXX",
            /* 0xC4 */ "0xC4: CPY d",
            /* 0xC5 */ "0xC5: CMP d",
            /* 0xC6 */ "0xC6: DEC d",
            /* 0xC7 */ "0xC7: XXX",
            /* 0xC8 */ "0xC8: INY",
            /* 0xC9 */ "0xC9: CMP #imm",
            /* 0xCA */ "0xCA: DEX",
            /* 0xCB */ "0xCB: XXX",
            /* 0xCC */ "0xCC: CPY a",
            /* 0xCD */ "0xCD: CMP a",
            /* 0xCE */ "0xCE: DEC a",
            /* 0xCF */ "0xCF: XXX",
    
            /* 0xD0 */ "0xD0: BNE rel",
            /* 0xD1 */ "0xD1: CMP (d),y",
            /* 0xD2 */ "0xD2: XXX",
            /* 0xD3 */ "0xD3: XXX",
            /* 0xD4 */ "0xD4: NOP d,x",
            /* 0xD5 */ "0xD5: CMP d,x",
            /* 0xD6 */ "0xD6: DEC d,x",
            /* 0xD7 */ "0xD7: XXX",
            /* 0xD8 */ "0xD8: CLD",
            /* 0xD9 */ "0xD9: CMP a,y",
            /* 0xDA */ "0xDA: XXX",
            /* 0xDB */ "0xDB: XXX",
            /* 0xDC */ "0xDC: NOP a,x",
            /* 0xDD */ "0xDD: CMP a,x",
            /* 0xDE */ "0xDE: DEC a,x",
            /* 0xDF */ "0xDF: XXX",
    
            /* 0xE0 */ "0xE0: CPX #imm",
            /* 0xE1 */ "0xE1: SBC (d,x)",
            /* 0xE2 */ "0xE2: XXX",
            /* 0xE3 */ "0xE3: XXX",
            /* 0xE4 */ "0xE4: CPX d",
            /* 0xE5 */ "0xE5: SBC d",
            /* 0xE6 */ "0xE6: INC d",
            /* 0xE7 */ "0xE7: XXX",
            /* 0xE8 */ "0xE8: INX",
            /* 0xE9 */ "0xE9: SBC #imm",
            /* 0xEA */ "0xEA: NOP",
            /* 0xEB */ "0xEB: XXX",
            /* 0xEC */ "0xEC: CPX a",
            /* 0xED */ "0xED: SBC a",
            /* 0xEE */ "0xEE: INC a",
            /* 0xEF */ "0xEF: XXX",
    
            /* 0xF0 */ "0xF0: BEQ rel",
            /* 0xF1 */ "0xF1: SBC (d),y",
            /* 0xF2 */ "0xF2: XXX",
            /* 0xF3 */ "0xF3: XXX",
            /* 0xF4 */ "0xF4: NOP d,x",
            /* 0xF5 */ "0xF5: SBC d,x",
            /* 0xF6 */ "0xF6: INC d,x",
            /* 0xF7 */ "0xF7: XXX",
            /* 0xF8 */ "0xF8: SED",
            /* 0xF9 */ "0xF9: SBC a,y",
            /* 0xFA */ "0xFA: XXX",
            /* 0xFB */ "0xFB: XXX",
            /* 0xFC */ "0xFC: NOP a,x",
            /* 0xFD */ "0xFD: SBC a,x",
            /* 0xFE */ "0xFE: INC a,x",
            /* 0xFF */ "0xFF: XXX"
        };
    
        // print the preformatted string (every element already starts with "0xNN: ...")
        printf("%s", table[op]);
    }
}
