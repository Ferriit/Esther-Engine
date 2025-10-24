#include "../renderer/headers/window.hpp"

int main() {
    window::window Window = window::window("window window", 800, 600);

    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    if (event.key.key == SDLK_ESCAPE)
                        running = false;
                    break;
            }
        }


        SDL_GL_SwapWindow(Window.ctx);
    }
}
