#include "SYS_NES.h"
#include "cpu_block.h"
#include <vector> 
#include <string>
#include <iostream>
#include <fstream>
#include <filesystem>
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include <iostream> //Louis IO stream

namespace NES {

    void SYS_NES::cont_strobe(uint8_t data) {
        strobe = data;
        if (strobe) {
            shift = 0;
        }

    }
    uint8_t SYS_NES::cont_read() {
        uint8_t buttons = 
        (button_A      << 0) |(button_B      << 1) |(button_SELECT << 2) |
        (button_START  << 3) |(button_UP     << 4) |(button_DOWN   << 5) |
        (button_LEFT   << 6) |(button_RIGHT  << 7);

        if (!strobe) shift++;
        uint8_t louis = (buttons >> shift) & 0x1; //get first bit
        //printf("%02x\n",louis);
        return louis;
    }

    //Initialize our SDL window
    bool GUI_Container::init() {
        gFrameBuffer = new int[WINDOW_WIDTH * WINDOW_HEIGHT];
        sdl_window = SDL_CreateWindow("AgNES", ppu_fb_x, ppu_fb_y,SDL_WINDOW_RESIZABLE);
        
        sdl_renderer = SDL_CreateRenderer(sdl_window, NULL);

        sdl_texture = SDL_CreateTexture(sdl_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH, WINDOW_HEIGHT);
        SDL_SetTextureScaleMode(sdl_texture,SDL_SCALEMODE_NEAREST);
        if (!gFrameBuffer || !sdl_window || !sdl_renderer || !sdl_texture) {
            return 0;
        } else {
            return 1;
        } //g++ didnt like the ternary version of this
        
    }
    //Render frame
    void GUI_Container::render() {
        void* pixels;
        int pitch;
        //Copy our completed data
        SDL_LockTexture(sdl_texture,nullptr,&pixels,&pitch);
        memcpy(pixels,ppu_fb,ppu_fb_y*ppu_fb_x*sizeof(uint32_t));
        SDL_UnlockTexture(sdl_texture);
        SDL_RenderClear(sdl_renderer);
        SDL_RenderTexture(sdl_renderer,sdl_texture,nullptr,nullptr);
        SDL_RenderPresent(sdl_renderer);
        //SDL_GL_SwapWindow(sdl_window);
    }


    //load any *.pal from the wd
    bool SYS_NES::load_palette() {
        //Find .pal file
        const size_t MAX_SIZE = 192;
        std::string PAL_PATH;

        //Look for palette file
        for (auto const & entry : std::filesystem::recursive_directory_iterator("./"))
        {
                if (entry.is_regular_file() && entry.path().extension() == ".pal")
                    PAL_PATH = entry.path().string();
        }

        std::ifstream pal(PAL_PATH, std::ios::binary | std::ios::ate); //binary mode, and at the END to help with filesize tattle
        std::streamsize size = pal.tellg();

        //Test if File Exists
        if (!pal.is_open()) {
            printf("no .pal file found!\n");return false;} 

        //Check if bigger than 192N
        if (size > MAX_SIZE) { printf("Palette file too big!\n");return false;  }
        
        uint8_t data[192]; //raw .pal data
        pal.seekg(0, std::ios::beg); //beginning of file
        pal.read(reinterpret_cast<char*>(data), sizeof(data));

        //Fill it into PPU's pallete storage
        //[R,G,B],[R,G,B]....
        uint32_t c; //Colour
        uint8_t r;uint8_t g;uint8_t b; //values 2 write

        for (int n = 0; n < 64; n++) {
            r = data[n * 3];                   g = data[(n * 3)+1];               b = data[(n * 3)+2];
            c = 0;
            c |= r;
            c |= g << 8;
            c |= b << 16;
            c |= 0xFFu << 24;

            PPU.palette_LUT[n] = c;
        }

        return true;
    }

    
    //Load a cartridge to RAM
    bool CARTRIDGE::LOAD_CARTRIDGE(const std::string &ROM_PATH) {
        const size_t MAX_SIZE = 1024*512;

        printf("Reading ROM from: %s\n",ROM_PATH.c_str());

        std::ifstream rom(ROM_PATH, std::ios::binary | std::ios::ate); //binary mode, and at the END to help with filesize tattle
        std::streamsize size = rom.tellg();

        //Test if File Exists
        if (!rom.is_open()) {
            printf("Rom Failed to open!\n");
            return false;
        } 

        //Check if bigger than 512KB
        if (size > MAX_SIZE) { printf("Rom too big!\n");
            return false;
        }

        //Squeeze
        ROM_BIN.resize(size);
        rom.seekg(0, std::ios::beg); //beginning of file
        rom.read(reinterpret_cast<char*>(ROM_BIN.data()),size);

        //Good to go :3 time to parse!!!!
        iNES_parser();

        return true;
    }

    //Parse iNES file into PRG, CHR, ROM, PROM, etc....
    void CARTRIDGE::iNES_parser() {

        //Check if not NES file
        if (!(ROM_BIN[0] == 'N' && ROM_BIN[1] == 'E' && ROM_BIN[2] == 'S' && ROM_BIN[3] == 0x1A)) {
            printf("Not a valid iNES file!"); return;
        }

        //NES Cart
        //Will always contain at least one PRG ROM, may be a PRG RAM for data.
        //Some carts have CHR ROM, fixed tile data.
        //CHR RAMhas data copied rom PRG ROM to CHR RAMb y CPU
        //PPU can only see 8KiB of tile data


        //https://cese.ewi.tudelft.nl/software-fundamentals/part-2/ines.html
        uint8_t size_PRG     = ROM_BIN[4]; //in 16 KB units, # of PRG ROMs
        uint8_t size_CHR     = ROM_BIN[5]; //in 8 KB units, 0 means CHR RAM instead of CHR ROM. Assume CHR ram is 8kb, most game will work fine.
        uint8_t cart_info    = ROM_BIN[6];
        uint8_t nes_2_flag7  = ROM_BIN[7];  
        uint8_t prg_ram_size = ROM_BIN[8];
        uint8_t tv_system    = ROM_BIN[9];
        uint8_t flag10       = ROM_BIN[10];

        //cart_info
        nametable_arrangement = cart_info & 0x01;//0: vertical arrangement ("horizontal mirrored") (CIRAM A10 = PPU A11) 1: horizontal arrangement ("vertically mirrored") (CIRAM A10 = PPU A10)
        contains_battery = cart_info >> 1  & 0x01;
        contains_trainer = cart_info >> 2  & 0x01;
        alt_nametable_layout = cart_info >> 3  & 0x01;
        cart_mapper_number = (nes_2_flag7 & 0xF0) | (cart_info >> 4);

        //printf("MAPPER NUMBER: %d\n",cart_mapper_number);



        //printf("Cartridge has %d PRG Bank(s).\n",size_PRG);

        //Fill PRG, CHR with.
        size_t offset = 16;
        if (contains_trainer) {offset += 512; printf("Cartridge contains TRAINER.");}
        size_t PRG_ROM_SIZE = size_PRG * 16384;
        size_t CHR_ROM_SIZE = size_CHR * 8192;
        
        //Size up this soab
        PRG_ROM.resize(PRG_ROM_SIZE);

        CHR_ROM.resize(CHR_ROM_SIZE);


        std::copy(ROM_BIN.begin() + offset, ROM_BIN.begin() + offset + PRG_ROM_SIZE, PRG_ROM.begin()); //Copy ROM_BIN's program rom into the PRG_ROM. Independent of Banking.

        offset += PRG_ROM_SIZE; //now into CHR ROM
        //TODO: somehow ensure that the CPU cant write to ROM.

        //CHR ROM exists
        if (CHR_ROM_SIZE > 0) {
            std::copy(ROM_BIN.begin() + offset, ROM_BIN.begin() + offset + CHR_ROM_SIZE, CHR_ROM.begin()); //Copy ROM_BIN's character rom into the CHR_ROM. Independent of Banking.
        }


        //Fill PRG_RAM, which may or may not be battery backed.

        PRG_RAM.resize(8192,0); //8KiB
    }

    //Read PRG ROM
    uint8_t CARTRIDGE::READ_PRG(uint16_t address) {
        
        
        switch (cart_mapper_number) { //mapper types
            case 0: //NROM //https://www.nesdev.org/wiki/NROM

                return PRG_ROM[(address - 0x8000) % PRG_ROM.size()];
                //FIXED BANKS
                /*
                CPU $6000-$7FFF: Unbanked PRG-RAM, mirrored as necessary to fill entire 8 KiB window, write protectable with an external switch. (Family BASIC only)
                CPU $8000-$BFFF: First 16 KiB of PRG-ROM.
                CPU $C000-$FFFF: Last 16 KiB of PRG-ROM (NROM-256) or mirror of $8000-$BFFF (NROM-128).
                PPU $0000-$1FFF: 8 KiB CHR-ROM.
                */
            break;
            case 1: //MMC1 https://www.nesdev.org/wiki/MMC1 
            break;
            case 2: //UxROM https://www.nesdev.org/wiki/UxROM
            break;
            case 3: //CNROM https://www.nesdev.org/wiki/CNROM
            break;
            case 4: //MMC3 https://www.nesdev.org/wiki/MMC3
            break;
            case 5: //MMC5 https://www.nesdev.org/wiki/MMC5
            break;
            case 66: //GxROM https://www.nesdev.org/wiki/GxROM
            break;
            
        }
        return 0;
    }

    //Write to CHR RAM
    void CARTRIDGE::WRITE_CHR(uint16_t address, uint8_t data) {\
        printf("WRITECHR");
        address &= 0x1FFF; 
        CHR_ROM[(address) % CHR_ROM.size()] = data;
        
    }

    //Read from CHR ROM / CHR RAM
    uint8_t CARTRIDGE::READ_CHR(uint16_t address) {


//SOMETIMES YOU MIGHT HAVE TO RETURN CHARACTER RAM!!!!!!!!!! THIS IS WHERE IT IS HANDLED.!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!.!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!.!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

        switch (cart_mapper_number) { //mapper types
            case 0: //NROM //https://www.nesdev.org/wiki/NROM
                address &= 0x1FFF; //keep in range
                return CHR_ROM[(address) % CHR_ROM.size()];
                //FIXED BANKS
                /*
                CPU $6000-$7FFF: Unbanked PRG-RAM, mirrored as necessary to fill entire 8 KiB window, write protectable with an external switch. (Family BASIC only)
                CPU $8000-$BFFF: First 16 KiB of PRG-ROM.
                CPU $C000-$FFFF: Last 16 KiB of PRG-ROM (NROM-256) or mirror of $8000-$BFFF (NROM-128).
                PPU $0000-$1FFF: 8 KiB CHR-ROM.
                */
            break;
            case 1: //MMC1 https://www.nesdev.org/wiki/MMC1 
            break;
            case 2: //UxROM https://www.nesdev.org/wiki/UxROM
            break;
            case 3: //CNROM https://www.nesdev.org/wiki/CNROM
            break;
            case 4: //MMC3 https://www.nesdev.org/wiki/MMC3
            break;
            case 5: //MMC5 https://www.nesdev.org/wiki/MMC5
            break;
            case 66: //GxROM https://www.nesdev.org/wiki/GxROM
            break;
            
        }
        return 0;
    }
}
