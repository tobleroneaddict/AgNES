#include "cpu_block.h"
#include "stdio.h"
#include "SYS_NES.h"
#include "cpu_block.h"
#include <iostream>

namespace NES {

    uint32_t PPU_BLOCK::RENDER_BACKGROUND() {
        uint32_t pixel = 0xFF000000;

        //x is finescroll x
        uint16_t tx = (PPU_cycles - 1), ty = PPU_scanline;

        uint16_t finex = (x + tx) % 8;

        uint16_t tile_addr = 0x2000 | (v & 0x0FFF);

        uint8_t tile = PPU_FETCH(tile_addr);

        tile_addr = (tile * 16) + ((v >> 12) & 0x7);

        tile_addr |= bg_pattern_table_addr << 12;

        uint8_t data    = (PPU_FETCH(tile_addr) >> (7 ^ finex)) & 1;
        data   |= ((PPU_FETCH(tile_addr + 8) >> (7 ^ finex)) & 1) << 1;

        uint8_t quad; //bit shift amt
        if ((ty % 4) < 2) { //Top tile
            if ((tx % 4) < 2) { // left
            quad = 0;
                }  else { // right
                quad = 2;
            }
            } else { //Bott tile
            if ((tx % 4) < 2) { 
                quad = 4;
            }  else {
                quad = 6;
            }
    
        }
            
        //Shift it by quad BR | BL | TR | TL
        uint8_t palette_index = (tile >> quad) & 0x03; //grab LS two bits
        uint8_t palette_index_f;
        if (data == 0) {
            palette_index_f = 0; //BG
        } else {
            palette_index_f = (palette_index << 2) | data;
        }


        uint32_t meow = 0xFF000000;
        meow |= (data * 83);
        meow |= (data * 83) << 8;
        meow |= (data * 83) << 16;
        return meow;
    }

    uint32_t PPU_BLOCK::RENDER_SPRITES() {
        uint32_t pixel = 0xFF000000;
        for (uint8_t i = 0; i < 8; i++) { //Loop through visible sprites
            uint8_t O_Y = lineOAM[(i * 4)];
            uint8_t O_TileIndex = lineOAM[(i * 4) + 1]; //[7 Tile index, 0  bank]
            uint8_t O_Attrib = lineOAM[(i * 4) + 2];
            uint8_t O_X = lineOAM[(i * 4) + 3];
            
            //Get Sprite px coordinate
            uint8_t tpY    = (PPU_scanline + O_Y) % (sprite_size ? 8 : 16);
            uint8_t tpX    = (PPU_cycles + O_X) % 8;
            uint8_t tile_ID = PPU_FETCH(O_TileIndex ); //get tile index
            
            //Getting the tile data
            uint16_t pt_offset;
            if (O_TileIndex & 0x1) { pt_offset = 0x0000; } else { pt_offset = 0x1000;} //Control which pattern table we look at (left or right) based on a PPUCTRL bit
            
            uint16_t tile_addy = pt_offset + tile_ID * 16 + tpY; //16 bit wide tile
            uint8_t loB = PPU_FETCH(tile_addy);
            uint8_t hiB = PPU_FETCH(tile_addy + 0x8);
            
            //Probably do flip here
            uint8_t bit = 7 - tpX;
            uint8_t pixel_data = ((hiB >> bit) & 1) << 1 | ((loB >> bit) & 1);
            
            //Draw sprite on top of bg
            // if (pixel_data > 0) {
                //     pixel = 0x000000FF;
                //     pixel |= (pixel_data * 83) << 8;
                //     pixel |= (pixel_data * 83) << 16;
                //     pixel |= (pixel_data * 83) << 24;
                // }
                //TODO: add bit 6 object attrib, in front/below priority
                //and FLIP
            return palette_LUT[PPU_FETCH(pixel_data)];    
        }
        
        return 0xFFFFFFFF;
    }


    //Render pixel to buffer
    void PPU_BLOCK::RENDER_PIXEL() {
        uint32_t bg_colour, sprite_colour, final_colour;


        
        if (PPU_MASK.render_background)  //PUT IN HIDE EDGE SPRITES
        bg_colour = RENDER_BACKGROUND();

        if (PPU_MASK.render_sprites) //PUT IN HIDE EDGE SPRITES
        sprite_colour = RENDER_SPRITES();

        //Set colour to pixel
        //pixel = palette_LUT[PPU_FETCH(pallete_addy)];
        
        
        
        //Now that the BG pixel has been drawn, time to draw sprites. (sometimes it might be behinddddd)
        
        
        
        
        
        //STO
        parent->GUI.ppu_fb[PPU_scanline][PPU_cycles] = bg_colour;
        //printf("meow%d\n",parent->GUI.ppu_fb[46][47]);
        
        
    }

    void PPU_BLOCK::VERTICAL_COPY() {
        v = (v & 0x041F) | (t & 0x7BE0);
    }
    void PPU_BLOCK::HORIZONTAL_COPY() {
        v = (v & 0x7FE0) | (t & 0x001F);
    }

    //modifies v!
    void PPU_BLOCK::increment_v_H() {
        if ((v & 0x001F) == 31) {
            v &= ~0x001F;
            v ^= 0x0400;
        } else {
            v += 1;
        }
    }

    //Modifies v!
    void PPU_BLOCK::increment_v_V() {
        //And stolen by me, amhndu!
                // Shamelessly copied from nesdev wiki
        if ((v & 0x7000) != 0x7000) // if fine Y < 7
            v += 0x1000;            // increment fine Y
        else
        {
            v &= ~0x7000;                       // fine Y = 0
            int y          = (v & 0x03E0) >> 5; // let y = coarse Y
            if (y == 29)
            {
                y              = 0;      // coarse Y = 0
                v ^= 0x0800; // switch vertical nametable
            }
            else if (y == 31)
                y = 0; // coarse Y = 0, nametable not switched
            else
                y += 1; // increment coarse Y
            v = (v & ~0x03E0) | (y << 5);
            // put coarse Y back into m_dataAddress
        }
        //This shit is insane
    }

    void PPU_BLOCK::OAM_Judgement() {
        for (int i = 0; i < 32; i++) {lineOAM[i] = 0;} //Clear
        uint8_t used = 0; //how many sprites full is the lineOAM 
        for (int i = 0; i < 64; i++) {
            uint8_t O_Y = OAM[(i * 4)];
            uint8_t O_TileIndex = OAM[(i * 4) + 1];
            uint8_t O_Attrib = OAM[(i * 4) + 2];
            uint8_t O_X = OAM[(i * 4) + 3];
            //Check if fits
            uint8_t sprite_height = sprite_size ? 16 : 8;
            if (PPU_scanline >= O_Y && PPU_scanline < (O_Y+sprite_height) && used < 8) {
                lineOAM[(used*4)] = O_Y;
                lineOAM[(used*4)+1] = O_TileIndex;
                lineOAM[(used*4)+2] = O_Attrib;
                lineOAM[(used*4)+3] = O_X;
                used++;                
            }
            if (PPU_scanline >= O_Y && PPU_scanline < (O_Y+sprite_height) && used >= 8) { PPUSTATUS |= 0x20; } //Overflow
            
        }
    }

    //Step the PPU
    void PPU_BLOCK::PPU_STEP() {

        bool rendering = (PPU_MASK.render_background || PPU_MASK.render_sprites);

        PPU_cycles++;
        //Odd frames are shorter by one cycle
        bool oddFrame = (frame_count & 1);
        uint16_t max_cycle = 340;                   //If either render bg or sprites, on 
        if (oddFrame && PPU_scanline == 261 && rendering) {
            max_cycle = 339;
        }

        //Increment cycles,line timing
        if (PPU_cycles > max_cycle) { //Wrap the beam
            PPU_cycles = 0; 
            PPU_scanline++;
            if (PPU_scanline > 261) {PPU_scanline = 0; frame_count++;}
            //std::cout << "" << PPU_scanline << "\n";
        }

        //https://www.nesdev.org/wiki/PPU_rendering#Line-by-line_timing
        
        
        //Visible lines
        if (PPU_scanline > 0 && PPU_scanline <= 239 && rendering) { //Adding this rendering flag test fixed errything
            
            if (PPU_cycles > 0) RENDER_PIXEL();

            //SHOULD I INCREMENT COARSE X BEFORE SPRITES?.?>?>?>?>?>?>?>?>?

            //Play with V register
            if ((PPU_cycles % 8 == 0) && (PPU_cycles >= 8 && PPU_cycles <= 248))
            increment_v_H();
    
            if (PPU_cycles == 256)
                increment_v_V();
        
            if (PPU_cycles == 257)
                HORIZONTAL_COPY();

        }


        //Vblank (241-260)
        if (PPU_scanline >= 241 && PPU_scanline <= 260) { //Vertical blanking lines (Nothing happens on line240)
            if (PPU_cycles == 0x1 && PPU_scanline == 241) { //240,1
                PPUSTATUS |= 0x80; //vsync flag
                parent->CPU.NMI = true;
                frame_done = true; //for SDL
                //std::cout << "V\n";
            }
        } 

        //else
        //Pre render 261
        if (PPU_scanline == 261) { //Pre render
            if (PPU_cycles == 1) { //happens on cyc 1
                PPUSTATUS &= ~0b11100000; //Clear vblank, 0 hit, overflow
            }
            
            if (rendering) {
                
                if ((PPU_cycles == 328) || (PPU_cycles == 336)) {
                    increment_v_H();
                }
                
                if (PPU_cycles == 256) {increment_v_V();}
                if (PPU_cycles == 257) HORIZONTAL_COPY();

                if (PPU_cycles >= 280 && PPU_cycles <= 304) VERTICAL_COPY();

                //Play with V register
                // if (PPU_cycles != 0 && PPU_cycles != 256 && (PPU_cycles % 8 == 0)) {
                //     increment_v_H();
                // }
                
                // if (PPU_cycles == 256) {increment_v_V();}
                // if (PPU_cycles == 257) HORIZONTAL_COPY();

                // if (PPU_cycles >= 280 && PPU_cycles <= 304) VERTICAL_COPY();
            }
        }
    }

    //so furious in a silly way that this doesnt workkkkkkkkkk
    //WHY R ALL MY TILES LINES
    //Taken out of REG_READ, modifies vt!       //Cross checked with simplenes, correct
    void PPU_BLOCK::write_scroll(uint8_t data) {
        //std::cout << "SCRL\n";
        if (!PPU_HSCROLL_WRITTEN) {

            t &= ~0x1f;
            t |= (data >> 3) & 0x1f;
            x  = data & 0x7;
            PPU_HSCROLL_WRITTEN = true;
        } else {
            t &= ~0x73E0;
            t |= ((data & 0x7) << 12) | ((data & 0xF8) << 2);
            PPU_HSCROLL_WRITTEN = false;
        }
    }
    //Taken out of REG_WRITE, modifies vt! 
    void PPU_BLOCK::write_ppu_addr(uint8_t data) {
        //std::cout << "ADDR\n";

         //printf wait for first (hi) byte
         if (!PPU_HI_BYTE_WRITTEN) {
            t &= ~0xff00;
            t |= (data & 0x3f) << 8;
            PPU_HI_BYTE_WRITTEN = true;
        } else {
            t &= ~0xff; // Unset the lower byte;
            t |= data;
            v  = t;
            PPU_HI_BYTE_WRITTEN = false;
        }
    }

    //READ PPU REGISTER
    uint8_t PPU_BLOCK::PPU_REG_READ(uint16_t address) { //Real address, no offset
        uint8_t REGISTER;
        //printf("PPU: Read from register! $%04X\n",address);
        switch (address) {
            case 0x2000: return 0x69; break;
            case 0x2001: return 0x86; break;
            case 0x2002:            
            //PPUSTATUS &= ~0x80;
            REGISTER = PPUSTATUS;         
            PPUSTATUS &= ~0x80; //clear overflow flag
            PPU_HI_BYTE_WRITTEN = false;
            PPU_HSCROLL_WRITTEN = false;
            break;
            case 0x2003: return 0x67; break;
            case 0x2004:            REGISTER = OAMDATA;           break;
            case 0x2005: return 0x47; break;
            case 0x2006: return 0x42; break; //PPU_ADDRShould never be read from //Wx2
            case 0x2007:         //PPUDATA   
            {
                uint16_t addy = v & 0x3FFF;

                if (addy < 0x3F00) {
                    REGISTER = PPU_READ_DELAY;
                    PPU_READ_DELAY = PPU_FETCH(addy);
                } else {
                    REGISTER = PPU_FETCH(addy);
                    PPU_READ_DELAY = PPU_FETCH(addy & 0x2FFF);
                }

                v += PPUDATA_RW_addr_increment;
            }
            break;
            case 0x4014: printf("PPU: WRITE ONLY\n");  break;
        }                    
        return REGISTER;
    }
    //WRITE PPU REGISTER
    void PPU_BLOCK::PPU_REG_WRITE(uint16_t address, uint8_t data) {
        //printf("PPU: Wrote to register! $%04X\n",address);
        switch (address) {
            case 0x2000: //PPUCTRL
                PPUCTRL    = data;
                parent->CPU.NMI = (data >> 7)&1; //NMI to PPUCTRL write bit 7
                base_nametable_address = data & 0x3; //xxxxxxOO
//                PPUDATA_RW_addr_increment = data >> 2; //bit 2
                {
                    if (data & 0x4) {
                        PPUDATA_RW_addr_increment = 0x20;
                    } else {
                        PPUDATA_RW_addr_increment = 1;
                    }
                }
                sprite_pattern_table = (data >> 3)&1;
                bg_pattern_table_addr = (data >> 4) &1; //$000 or $100
                sprite_size = (data >> 5)&1; //8x8;8x16
                ppu_master_slave = (data >> 6)&1; //backdrop/output color on EXT pins(?)
                vb_NMI_enable = (data >> 7)&1;
                break;

            //Masks for controlling the rendering
            case 0x2001://PPUMASK write 
                PPU_MASK.greyscale = (data >> 0) & 1;
                PPU_MASK.show_bg_on_left = (data >> 1) & 1;
                PPU_MASK.show_sprite_on_left = (data >> 2) & 1;
                PPU_MASK.render_background = (data >> 3) & 1;
                PPU_MASK.render_sprites = (data >> 4) & 1;
                PPU_MASK.emphasis_red = (data >> 5) & 1;
                PPU_MASK.emphasis_green = (data >> 6) & 1;
                PPU_MASK.emphasis_blue = (data >> 7) & 1;
                
            break;
            case 0x2002: printf("PPU: READ ONLY\n");              break;
            case 0x2003:            OAMADDR    = data;            break;
            case 0x2004:            OAMDATA    = data;            break;
            case 0x2005:            //SCROLL
            write_scroll(data);
            break;
            case 0x2006:  //PPUADDR
                write_ppu_addr(data);
            
            //printf("2006w\n");
            
            break;
            case 0x2007: //PPU_DATA
                //printf("PPUWRITE\n");
                
                PPU_WRITE(v, data);
                v += PPUDATA_RW_addr_increment; //AHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH
                //printf("2007w\n");

               
            break;
            case 0x4014:            
            //OAM_DMA(data);
            break;
            //gets fed data alot
        }
    }

    //Write OAM data from CPU Bus
    void PPU_BLOCK::OAM_DMA(uint8_t data) {
        // uint16_t sA = data << 8; //start addy
        // for (int addy = 0; addy <256; addy++) {
        //     OAM[addy] = parent->CPU.FETCH(sA + addy);
        // }
        // parent->CPU.cycles_taken += 513;
    }

    //Write to PPU address bus
    void PPU_BLOCK::PPU_WRITE(uint16_t address, uint8_t data) {
        address &= 0x3FFF; 
        if (address <= 0x1FFF) {
            //parent->cartridge.WRITE_CHR(address, data); 
            
            //std::cout << address << "\n";
            
            return;
        } else if (address >= 0x2000 && address <= 0x3EFF) {


            /*
             ______
            < vram >
              ------
                     \   ^__^
                      \  (oo)\_______
                         (__)\       )\/\
                             ||----w |
                             ||     ||

            */
            //printf("VRAMWRITE%x\n",data);
            //parent->VRAM[address - 0x2000] = data; return;
            uint16_t nt = address & 0x0FFF;
            parent->VRAM[nt] = data; return;



        } else if (address >= 0x3F00 && address <= 0x3FFF) {
            // uint16_t addy = (address - 0x3F00) & 0x1F;
            // if (addy == 0x10) addy = 0x00;
            // palette[addy] = data; return;
            uint16_t pal = (address - 0x3F00) % 32;
            palette[pal] = data; return;
        }
        printf("unsupported PPU_WRITE addr%04X\n,",address);
    }


    //Read from PPU address bus
    uint8_t PPU_BLOCK::PPU_FETCH(uint16_t address) {
        address &= 0x3FFF;

        if (address <= 0x1FFF) {
            return parent->cartridge.READ_CHR(address);
        } else if (address >= 0x2000 && address <= 0x3EFF) {

            /*
             ______
            < vram >
              ------
                     \   ^__^
                      \  (oo)\_______
                         (__)\       )\/\
                             ||----w |
                             ||     ||

            */
            uint16_t nt = address & 0x0FFF; 
            return parent->VRAM[nt];
        } else if (address >= 0x3F00 && address <= 0x3FFF) {



            uint16_t pal = (address - 0x3F00) % 32;
            return palette[pal];
        }
        printf("unsupported PPU_FETCH addr\n");
        return 0;
    }


}
