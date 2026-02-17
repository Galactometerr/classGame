#include "toggle.h"
#include <SDL3/SDL.h>

Toggle::Toggle(bool on, double required_time)
    :on{on}, required_time{required_time}, elapsed_time{required_time}, performance_frequency{SDL_GetPerformanceFrequency()},
    previous_counter{SDL_GetPerformanceCounter()} {}

void Toggle::flip() {
    Uint64 now = SDL_GetPerformanceCounter();
    elapsed_time += (now - previous_counter) / static_cast<double>(performance_frequency);

    if (elapsed_time >= required_time) {
        on = !on;
        elapsed_time = 0;
    }
}