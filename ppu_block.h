#pragma once
namespace NES {
    class SYS_NES;
    
    class PPU_BLOCK {
    public:
        SYS_NES* parent;

        //CHR-ROM, VRAM in parent.
        uint8_t palette[32]; //palette table
        uint32_t palette_LUT[64]; //Contains imported .pal data [RRGGBBxx] 
        uint8_t OAM[256]; //object asset memory, 64 objects
        uint8_t lineOAM[32]; //8 objects
        bool frame_done; //are we ready to draw the frame yet?
        
        //PPUCTRL
        uint16_t base_nametable_address; //bits 1-0
        uint16_t ntLUT[4] = {0x2000,0x2400,0x2800,0x2C00};
        bool PPUDATA_RW_addr_increment; //bit 2
        bool sprite_pattern_table;

        bool bg_pattern_table_addr; //$000 or $100
        bool sprite_size; //8x8;8x16
        bool ppu_master_slave; //backdrop/output color on EXT pins(?)
        bool vb_NMI_enable;

        //registers
        uint16_t v, t;
        uint8_t x; //fine x

        uint8_t PPU_READ_DELAY;

        //Registers
        uint8_t PPUCTRL; //$2000
        //uint8_t PPUMASK; //$2001 PPU_MASK STRUCT NOW
        uint8_t PPUSTATUS; //$2002
        uint8_t OAMADDR; //$2003
        uint8_t OAMDATA; //$2004
        uint8_t PPUSCROLL; //$2005
        //uint8_t PPUADDR; //$2006
        //uint8_t PPUDATA; //$2007
        //uint8_t OAMDMA; //$4014
        //Register Helpers for CPU to use
        void PPU_REG_WRITE(uint16_t address, uint8_t data);
        uint8_t PPU_REG_READ(uint16_t address);

        //3 Cycles per CPU cycle!
        void PPU_STEP();
        uint32_t frame_count;
        uint16_t  PPU_cycles;
        uint16_t  PPU_scanline = 241;

    private:
        void RENDER_PIXEL();
        
        void OAM_DMA(uint8_t data);

        //Read/write from address bus
        void PPU_WRITE(uint16_t address, uint8_t data);  
        uint8_t PPU_FETCH(uint16_t address);
        void OAM_Judgement();
        //PPU addr packet ready to ship to memory?
        bool PPU_HI_BYTE_WRITTEN; //This happens when the first (high) byte of the PPUADDR is written. then waits for PPU ADDR LO byte. then the PPU clears this and PPUADDRFULL upon PPUDATA write.
        bool PPU_HSCROLL_WRITTEN; //Same deal, but scrolling register
        void write_scroll(uint8_t data);
        void write_ppu_addr(uint8_t data);
        
        //V register stuffs
        void increment_v_H();
        void increment_v_V();

        void HORIZONTAL_COPY();
        void VERTICAL_COPY();


        //Returns ARGB value
        uint32_t RENDER_BACKGROUND();
        uint32_t RENDER_SPRITES();


        struct MASKING {
            bool greyscale = 0;
            bool show_bg_on_left = 1;
            bool show_sprite_on_left = 1;
            bool render_background = 1;
            bool render_sprites = 1;
            bool emphasis_red;
            bool emphasis_green;
            bool emphasis_blue;
            
        };
        MASKING PPU_MASK;

        //Variables used in the render_x 
        uint16_t SCROLL_X;
        uint16_t SCROLL_Y;
        uint16_t CURRENT_NAMETABLE;
        uint16_t FINE_Y;
        //uint16_t PPU_ADDR; //counter for the PPU addr

        
    };
}