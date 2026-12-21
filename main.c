#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdlib.h>


struct stack {
    int8_t values[48];
    int8_t ptr;
};

struct machine {
    struct stack stack;
    int8_t *memory;
    int16_t starting_mem;
    int16_t pc;
    // only 12 bits are used from this register.
    int16_t i_register;
    int8_t v_registers[16];
    int8_t delay_timer;
    int8_t sound_timer;
};

inline int8_t combine_two_nibbles(int8_t first, int8_t second) {
    return (first << 4) + second;
}

void process_instruction(struct machine *machine, uint16_t opcode) {
    int8_t firnib = (opcode & 0xf000) >> 12;
    int8_t secnib = (opcode & 0x0f00) >> 8;
    int8_t thinib = (opcode & 0x00f0) >> 4;
    int8_t founib = (opcode & 0x000f);

    SDL_Log("OPCODE: %x\nFirst:%x\nSecond:%x\nThird:%x\nFourth:%x", opcode, firnib, secnib, thinib, founib);

    if (firnib == 0xf && thinib == 0x1 && founib == 0x5) {         // Fx15 = Set Delay Timer
        SDL_Log("Changing delay timer to: %d", machine->v_registers[secnib]);
        machine->delay_timer = machine->v_registers[secnib];
    } else if (firnib == 0xf && thinib == 0x1 && founib == 0x8) {  // Fx18 = Set Sound Timer
        SDL_Log("Changing sound timer to: %d", machine->v_registers[secnib]);
        machine->sound_timer = machine->v_registers[secnib];
    } else if (firnib == 6) {                                      // 6xnn = Set Vx to NN
        int8_t value = combine_two_nibbles(thinib, founib);
        SDL_Log("Setting register %x to value: %d", secnib, value);
        machine->v_registers[secnib] = value;
    } else if (firnib == 3) {                                      // 3xnn = If Vx == NN, then skip next instruction (2 bytes)
        int8_t value = combine_two_nibbles(thinib, founib);
        bool equal = machine->v_registers[secnib] == value;
        SDL_Log("Checking if value in register %x: %d is equal to: %d -- %d", secnib, machine->v_registers[secnib], value, equal);

        if (equal) {
            // Skipping two, and setting on the third.
            machine->pc += 3;
        }
    } else if (firnib == 4) {                                      // 4xnn = If Vx != NN, then skip next instruction (2 bytes)
        int8_t value = combine_two_nibbles(thinib, founib);
        bool not_equal = machine->v_registers[secnib] != value;
        SDL_Log("Checking if value in register %x: %d is not equal to: %d -- %d", secnib, machine->v_registers[secnib], value, not_equal);

        if (not_equal) {
            // Skipping two, and setting on the third.
            machine->pc += 3;
        }
    } else if (firnib == 5 && founib == 0) {                       // 5xy0 = If Vx == Vy, then skip next instruction (2 bytes)
        bool equal = machine->v_registers[secnib] == machine->v_registers[thinib];
        SDL_Log("Checking if value in register %x: %d is equal to value in register %x: %d -- %d", secnib, machine->v_registers[secnib], thinib, machine->v_registers[thinib], equal);

        if (equal) {
            // Skipping two, and setting on the third.
            machine->pc += 3;
        }
    }
}

int main(int argc, char **argv) {
    // SDL_Surface *surface;
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    int window_scale = 8;
    int window_width = 64 * window_scale;
    int window_height = 32 * window_scale;
    // Since the CHIP-8 emulator has timers with 60hz, we mimic this by setting the desired fps to 60, and handle accordingly.
    const int fps = 60;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
        return 3;
    }

    if (!SDL_CreateWindowAndRenderer("CHIP 8 - EMULATOR", window_width, window_height, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't create window and renderer: %s", SDL_GetError());
        return 3;
    }

    struct machine machine = {0};
    // CHIP-8 specific starting memory
    machine.starting_mem = 512;
    machine.memory = (int8_t *)malloc(4096);

    int last_ticks = SDL_GetTicks();
    while (true) {
        if (SDL_GetTicks() - last_ticks < 1000/fps) {
            continue;
        }


        if (machine.delay_timer == 0) {
            machine.v_registers[1] = 69;
            process_instruction(&machine, 0xf115);
        }

        if (machine.sound_timer == 0) {
            machine.v_registers[2] = 67;
            process_instruction(&machine, 0xf218);
        }

        SDL_PollEvent(&event);
        if (event.type == SDL_EVENT_QUIT) {
            break;
        } else if (event.type == SDL_EVENT_KEY_DOWN) {
            if (event.key.key == SDLK_ESCAPE) {
                    break;
            }
        }
        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);

        machine.delay_timer--;
        machine.sound_timer--;
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
