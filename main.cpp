#include "stdio.h"
#include "SYS_NES.h"
#include <vector> 
#include <chrono>
#include <thread>
#include <string>
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include <iostream>
#include "math.h"

namespace NES {
    SYS_NES SYS;
    uint64_t loopstart = SDL_GetPerformanceCounter();

    // "g++ *.cpp $(pkg-config --cflags --libs sdl3) -O3 -o main"
    bool stop;

    bool inputs() {     
        //printf("meow%x\n",SYS.input_devices.player_1.button_UP);
        SDL_Event e;

        //Need this for x
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) {
                return false;
            }
        }

        SDL_PumpEvents(); //pump events??? that sounds nasty

        const bool *keys = SDL_GetKeyboardState(NULL);

        stop = (keys[SDL_SCANCODE_ESCAPE]);
        SYS.button_A = (keys[SDL_SCANCODE_SPACE]);
        SYS.button_B = (keys[SDL_SCANCODE_LSHIFT]);
        SYS.button_UP = (keys[SDL_SCANCODE_W]);
        SYS.button_DOWN = (keys[SDL_SCANCODE_S]);
        SYS.button_LEFT = (keys[SDL_SCANCODE_A]);
        SYS.button_RIGHT = (keys[SDL_SCANCODE_D]);
        SYS.button_SELECT = (keys[SDL_SCANCODE_Z]);
        SYS.button_START = (keys[SDL_SCANCODE_X]);

              
            
        
        return true;
    }
    

    void loop()
    {

        if (!inputs())        {            stop = 1;        }
        else
        {
            //Clock the system
            SYS.CPU.CPU_CYCLE();
            
            if (SYS.PPU.frame_done) { //Only render when the frame is ready to present! (on at vblank)
                //printf("d!\n");
                SYS.GUI.render();
                SYS.PPU.frame_done = false; //Clear framedone

                double time_ran = SYS.CPU.total_cycles / 1789773.0;

                uint64_t now = SDL_GetPerformanceCounter();

                double passed = (double)(now - loopstart) / SDL_GetPerformanceFrequency(); 

                if (passed < time_ran) {
                    SDL_Delay((time_ran - passed));
                }
                loopstart = SDL_GetPerformanceCounter();
            }
        }
    }


    int NES_MAIN() {
        printf("AgNES: Silver Grade NES Emulator\n\n");
        SYS.CPU.parent = &SYS; //CPU Loopback
        SYS.PPU.parent = &SYS; //PPU Loopback
        memset(SYS.GUI.ppu_fb,0,sizeof(SYS.GUI.ppu_fb));
        SYS.cartridge.LOAD_CARTRIDGE("rom/Super_mario_brothers.nes");
        //SYS.cartridge.LOAD_CARTRIDGE("rom/coredump-v1.3.nes");
        
        SYS.load_palette(); //load pallete (*.pal) from ./ into the PPU

        //SYS.CPU.debug = true;
        
        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) { printf("SDL INIT ERROR!\n"); return -1; }

        if (!SYS.GUI.init()) {
            printf("Error in SDL3 GUI initialization!!");
        }

        while (!stop) {
            loop();
        }


        SDL_DestroyTexture(SYS.GUI.sdl_texture);
        SDL_DestroyRenderer(SYS.GUI.sdl_renderer);
        SDL_DestroyWindow(SYS.GUI.sdl_window);
        SDL_DestroyTexture(SYS.GUI.sdl_texture);
        
        SDL_Quit();
        return 0;
    }
}

int main() {
    return NES::NES_MAIN();
}