#pragma once
#include <stdint.h>
#include "cpu_block.h"
#include "ppu_block.h"
#include <vector> 
#include <string>
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"

namespace NES {


    //Cartridge
    class CARTRIDGE {
    public:
        //Cartridge bits
        std::vector<uint8_t> ROM_BIN; //Contains the entire RFOM (from file)
 
        std::vector<uint8_t> PRG_ROM; //Contains the entire PRG ROM Chip
        std::vector<uint8_t> CHR_ROM; //Contains the ENTIRE CHR ROM chip. 
 
        std::vector<uint8_t> PRG_RAM; //Contains the entire PRG RAM Chip  .... if exists
        std::vector<uint8_t> CHR_RAM; //Contains the ENTIRE CHR RAM Chip. .... if exists
        
        uint8_t cart_mapper_number;

        bool nametable_arrangement;//0: vertical arrangement ("horizontal mirrored") (CIRAM A10 = PPU A11) 1: horizontal arrangement ("vertically mirrored") (CIRAM A10 = PPU A10)
        bool contains_battery;
        bool contains_trainer;
        bool alt_nametable_layout;

        bool LOAD_CARTRIDGE(const std::string &ROM_PATH);
        void iNES_parser(); //Parse iNES file into PRG, CHR, ROM, PROM, etc....

        uint8_t READ_PRG(uint16_t address); //Changes it's behavior based on the type of mapper being used.
        uint8_t READ_CHR(uint16_t address);
        void WRITE_CHR(uint16_t address, uint8_t data); //CHR RAM

        //void iNES_MOUNT(uint8_t prg_bank, uint8_t chr_bank); //Mount which banks?

    };

    //Input helpers for controller <-> CPU access
    class INPUT {
    public:
        //Write to this with SDL

        //$4016 controller 1, $4017 controller 2.

        uint8_t READ_CONT(uint8_t player);
        void  STROBE_CONT(uint8_t player);

    };

    //Hold data about the window
    class GUI_Container {
    public:
        const int ppu_fb_y = 240;
        const int ppu_fb_x = 256;
        int* gFrameBuffer;
        SDL_Window* sdl_window;
        SDL_Renderer* sdl_renderer;
        SDL_Texture* sdl_texture;
        uint32_t ppu_fb[240][256]; //store raw px data from PPU
        
        uint16_t WINDOW_WIDTH = ppu_fb_x; 
        uint16_t WINDOW_HEIGHT = ppu_fb_y;

        bool init();
        void render();

    };

    //System, CPU, PPU, ETC
    class SYS_NES {
    public:
        CPU_BLOCK CPU;
        PPU_BLOCK PPU;
        GUI_Container GUI;

        //The input system mystically worked when i moved it all to SYS_NES, i used to have an input class so whatever
        uint8_t button_A = 0;
        uint8_t button_B = 0;
        uint8_t button_SELECT = 0;
        uint8_t button_START = 0;
        uint8_t button_UP = 0;
        uint8_t button_DOWN = 0;
        uint8_t button_LEFT = 0;
        uint8_t button_RIGHT = 0;
        uint8_t player_number = 0;

        uint8_t shift;
        bool strobe;

        void cont_strobe(uint8_t data);
        uint8_t cont_read();        


        uint8_t RAM[2048]; //$000-07FF WRAM
        uint8_t VRAM[2048]; //$000-07FF VRAM (for PPU)
        uint8_t MMU[49119]; //$4020-FFFF MMU
        
        CARTRIDGE cartridge;

        bool load_palette(); //Load *.pal from same dir as emulator

        //$0000-$00FF - Zero page, fast access, only 8 bit addressing.
        //Remember that this is mirrored like 3 times.
        //https://www.nesdev.org/wiki/CPU_memory_map
        //last 49120 bytes cart data

        //BUS MAP15
        //Refer to block diag. on phone
        
    private:

        



        //no framebuffer, usual
    };
}

