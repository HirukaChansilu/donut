#include <iostream>
#include <cmath>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#define WINDOW_WIDTH 1024
#define WINDOW_HEIGHT 1024

void printPixel(void *pixels, int pitch, int x, int y, uint32_t color, bool useCartesian = false)
{
    if (useCartesian)
    {
        if (x < -WINDOW_WIDTH / 2 || x >= WINDOW_WIDTH / 2 || y < -WINDOW_HEIGHT / 2 || y >= WINDOW_HEIGHT / 2)
        {
            std::cout << "Pixel out of bounds: (" << x << ", " << y << ")" << std::endl;
            return;
        }

        y = WINDOW_HEIGHT / 2 - y;
        x = WINDOW_WIDTH / 2 + x;
    }
    else if (x < 0 || x >= WINDOW_WIDTH || y < 0 || y >= WINDOW_HEIGHT)
    {
        std::cout << "Pixel out of bounds: (" << x << ", " << y << ")" << std::endl;
        return;
    }

    uint32_t *row = (uint32_t *)((uint8_t *)pixels + (y * pitch));
    row[x] = color;
}

void drawAxises(void *pixels, int pitch)
{
    for (int i = 0; i < WINDOW_WIDTH; i++)
    {
        printPixel(pixels, pitch, i, WINDOW_HEIGHT / 2, 0xFFFFFF33);
    }
    for (int i = 0; i < WINDOW_HEIGHT; i++)
    {
        printPixel(pixels, pitch, WINDOW_WIDTH / 2, i, 0xFFFFFF33);
    }
}

void renderDonutProjection(void *pixels, int pitch, float r, float R, float A, float B, float fov, float scale, uint32_t color, float *lightCoordinates)
{
    const float stepTheta = 0.1f;
    const float stepC = 0.1f;
    const int intensity = 255;

    for (float C = 0; C < 2 * M_PI; C += stepC)
    {
        for (float Theta = 0; Theta < 2 * M_PI; Theta += stepTheta)
        {
            const float sinA = std::sin(A), cosA = std::cos(A);
            const float sinB = std::sin(B), cosB = std::cos(B);
            const float sinC = std::sin(C), cosC = std::cos(C);
            const float sinTheta = std::sin(Theta), cosTheta = std::cos(Theta);

            const float x = (R + r * cosTheta) * (cosA * cosC + sinA * sinB * sinC) + r * sinTheta * sinA * cosB;
            const float y = (R + r * cosTheta) * ((-1) * sinA * cosC + cosA * sinB * sinC) + r * sinTheta * cosA * cosB;
            const float z = (-1) * (R + r * cosTheta) * cosB * sinC + r * sinTheta * sinB;

            const float divider = scale / (z + fov);

            const int xProjected = (int)(x * divider);
            const int yProjected = (int)(y * divider);

            std::cout << "Theta: " << Theta << ", " << "C: " << C << "\t";
            std::cout << "3D coordinates: (" << x << ", " << y << ", " << z << ")" << "\t";
            std::cout << "Projected coordinates: (" << xProjected << ", " << yProjected << ")" << std::endl;
            std::cout << "Intensity: " << intensity << std::endl;

            printPixel(pixels, pitch, xProjected, yProjected, (color & 0xFFFFFF00u) | (uint32_t)intensity, true);
        }
    }
}

int main(int argc, char *argv[])
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Event event;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
        return 3;
    }

    window = SDL_CreateWindow("Donut",
                              WINDOW_WIDTH, WINDOW_HEIGHT,
                              SDL_WINDOW_BORDERLESS |
                                  SDL_WINDOW_RESIZABLE);

    renderer = SDL_CreateRenderer(window, nullptr);

    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH, WINDOW_HEIGHT);

    bool quit = false;

    while (quit == false)
    {
        void *pixels = nullptr;
        int pitch = 0;

        for (float A = 0; A < 2 * M_PI; A += 0.1f)
        {
            SDL_PollEvent(&event);
            if (event.type == SDL_EVENT_QUIT)
            {
                quit = true;
                break;
            }
            SDL_LockTexture(texture, nullptr, &pixels, &pitch);

            SDL_memset(pixels, 0, pitch * WINDOW_HEIGHT);
            drawAxises(pixels, pitch);

            renderDonutProjection(pixels, pitch, 30.0f, 60.0f, A, A, 250.0f, 750.0f, 0xFF0000FF, new float[3]{0.0f, 100.0f, -100.0f});

            SDL_UnlockTexture(texture);
            SDL_RenderClear(renderer);
            SDL_RenderTexture(renderer, texture, nullptr, nullptr);
            SDL_RenderPresent(renderer);
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyTexture(texture);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}