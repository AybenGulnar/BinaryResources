#include <windows.h>
#include <stdio.h>
#include "SDL.h"

// Define STB Image implementation before including it (only once in the project)
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "resource.h" // Defines IDR_PNG1
#pragma comment(lib, "winmm.lib")  // For PlaySound()

int main(int argc, char* argv[]) {
    printf("Starting program...\n");

    // Locate the embedded PNG resource in the executable
    HRSRC resourceHandle = FindResource(NULL, MAKEINTRESOURCE(IDR_PNG1), RT_RCDATA);
    if (!resourceHandle) {
        printf("ERROR: Failed to locate embedded PNG resource.\n");
        return 1;
    }

    // Load and access the raw resource data
    HGLOBAL loadedResource = LoadResource(NULL, resourceHandle);
    DWORD resourceSize = SizeofResource(NULL, resourceHandle);
    void* resourceData = LockResource(loadedResource);

    if (!resourceData) {
        printf("ERROR: Could not access PNG resource data.\n");
        return 1;
    }

    // Decode the PNG data into raw pixel data (RGBA format)
    int width, height, channels;
    unsigned char* imageData = stbi_load_from_memory(
        resourceData, resourceSize, &width, &height, &channels, 4); // Force RGBA output
    channels = 4; // Explicitly set to 4 channels (RGBA)

    if (!imageData) {
        printf("ERROR: Failed to decode PNG: %s\n", stbi_failure_reason());
        return 1;
    }

    printf("PNG loaded successfully!\n");
    printf("Width: %d, Height: %d, Channels: %d\n", width, height, channels);

    // Initialize SDL2
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("ERROR: SDL initialization failed: %s\n", SDL_GetError());
        stbi_image_free(imageData);
        return 1;
    }

    // Create SDL2 window
    SDL_Window* window = SDL_CreateWindow(
        "Embedded PNG Viewer",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        width, height,
        0
    );
    if (!window) {
        printf("ERROR: Failed to create window: %s\n", SDL_GetError());
        stbi_image_free(imageData);
        SDL_Quit();
        return 1;
    }

    // Create SDL2 renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("ERROR: Failed to create renderer: %s\n", SDL_GetError());
        stbi_image_free(imageData);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Set color masks based on system byte order
    Uint32 rmask, gmask, bmask, amask;
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
    rmask = 0xFF000000;
    gmask = 0x00FF0000;
    bmask = 0x0000FF00;
    amask = 0x000000FF;
#else
    rmask = 0x000000FF;
    gmask = 0x0000FF00;
    bmask = 0x00FF0000;
    amask = 0xFF000000;
#endif

    // Create an SDL surface from the raw pixel data
    SDL_Surface* surface = SDL_CreateRGBSurfaceFrom(
        imageData, width, height, channels * 8, width * channels,
        rmask, gmask, bmask, amask
    );
    if (!surface) {
        printf("ERROR: Failed to create surface: %s\n", SDL_GetError());
        stbi_image_free(imageData);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Create a texture from the surface for rendering
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture) {
        printf("ERROR: Failed to create texture: %s\n", SDL_GetError());
        stbi_image_free(imageData);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Draw the image to the window
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);


    printf("Playing sound...\n");
    PlaySound(MAKEINTRESOURCE(IDR_BEEP1), GetModuleHandle(NULL), SND_RESOURCE | SND_SYNC);

    // Keep the window open until user closes it
    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }
    }

    // Clean up resources
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    stbi_image_free(imageData);

    printf("Exiting program.\n");
    return 0;
}
