#include "../renderer/headers/window.hpp"

int main() {
    window::window Window = window::window("window window", 800, 600);

    float vertices[] = {
        // positions        // colors
         0.0f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f, // top vertex, red
        -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f, // bottom left, green
         0.5f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f  // bottom right, blue
    };

    MeshBuffer Triangle = Window.uploadMesh(vertices, sizeof(vertices));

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

        glUseProgram(Window.Shader.Program);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // dark gray background
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(Triangle.Data);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        SDL_GL_SwapWindow(Window.ctx);
    }
}
