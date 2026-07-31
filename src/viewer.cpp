#include <SDL3/SDL.h>

#include <malloc.h>
#include <stdbool.h>
#include <stdio.h>
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#include <stdlib.h>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

static SDL_Window* window = nullptr;
static SDL_Renderer* renderer = nullptr;

static SDL_Texture* image = nullptr;

static char pending_image_path[256] = {0};
static SDL_AtomicInt pending_image = {0};

static bool running = true;

static int window_width = 500;
static int window_height = 500;

static SDL_Texture* load_tga(const char* path);
static void SDLCALL dialog_file_callback(void* userdata,
                                         const char* const* filelist,
                                         int filter);

int crt_alloc_hook(int allocType, void* userData, size_t size,
                   int blockType, long requestNumber,
                   const unsigned char* filename, int lineNumber)
{
    // Ignore internal CRT allocations to prevent infinite loops / noise
    if (blockType == _CRT_BLOCK)
    {
        return 1;
    }

    // Print the allocation events in real-time
    switch (allocType)
    {
    case _HOOK_ALLOC:
        printf("[ALLOC] #%ld | Size: %zu bytes", requestNumber, size);
        if (filename)
            printf(" | File: %s:%d", filename, lineNumber);
        printf("\n");
        break;

    case _HOOK_FREE:
        //        printf("[FREE]  Pointer Address: %p\n", userData);
        break;

    case _HOOK_REALLOC:
        printf("[REALLOC] #%ld | New Size: %zu bytes\n", requestNumber,
               size);
        break;
    }

    return 1;
}

int main(int argc, char* argv[])
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDOUT);

    _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDOUT);

    _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDOUT);

    //    _CrtSetAllocHook(crt_alloc_hook);

    if (SDL_Init(SDL_INIT_VIDEO) == false)
    {
        SDL_Log("SDL init error: %s\n", SDL_GetError());
        return -1;
    }

    window = SDL_CreateWindow("nfh-tga-viewer | by som3a-dev",
                              window_width, window_height,
                              SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (window == nullptr)
    {
        SDL_Log("Window creation error: %s\n", SDL_GetError());
        return -1;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
    if (renderer == nullptr)
    {
        SDL_Log("Renderer creation error: %s\n", SDL_GetError());
        return -1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);

    SDL_SetTextureBlendMode(image, SDL_BLENDMODE_BLEND);
    SDL_Event e;

    while (running)
    {
        if (SDL_GetAtomicInt(&pending_image) == 1)
        {
            if (image)
            {
                SDL_DestroyTexture(image);
                image = nullptr;
            }

            image = load_tga(pending_image_path);
            SDL_SetAtomicInt(&pending_image, 0); // Reset the flag
        }

        while (SDL_PollEvent(&e))
        {
            ImGui_ImplSDL3_ProcessEvent(&e);

            switch (e.type)
            {
            case SDL_EVENT_QUIT: {
                running = false;
            }
            break;

            case SDL_EVENT_KEY_DOWN: {
            }
            break;
            }
        }

        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Options");
        if (ImGui::Button("Open file"))
        {
            //            char* wkdir = SDL_GetCurrentDirectory();
            SDL_ShowOpenFileDialog(dialog_file_callback, nullptr,
                                   window, nullptr, 0, nullptr, false);
            //            SDL_free(wkdir);
        }
        if (ImGui::Button("Close app"))
        {
            running = false;
        }
        ImGui::End();

        ImGui::Render();

        SDL_SetRenderDrawColor(renderer, 230, 230, 230, 255);
        SDL_RenderClear(renderer);

        SDL_FRect src = {0};
        SDL_GetTextureSize(image, &(src.w), &(src.h));
        src.w *= 1;
        src.h *= 1;

        SDL_FRect dst = src;

        if (dst.w > window_width)
        {
            dst.w = window_width;
        }
        if (dst.h > window_height)
        {
            dst.h = window_height;
        }

        if (image)
        {
            SDL_RenderTexture(renderer, image, &src, &dst);
        }

        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(),
                                              renderer);

        SDL_RenderPresent(renderer);
    }

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyTexture(image);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

static void SDLCALL dialog_file_callback(void* userdata,
                                         const char* const* filelist,
                                         int filter)
{
    if (!filelist)
    {
        SDL_Log("File dialog callback error, filelist is null");
        return;
    }

    const char* file = filelist[0];
    if (!file)
    {
        SDL_Log("No file selected\n");
        return;
    }

    char ext[256] = {0};
    for (int j = strlen(file) - 1; j >= 0; j--)
    {
        if (file[j] == '.')
        {
            break;
        }
        memmove(ext + 1, ext, strlen(ext));
        ext[0] = file[j];
    }

    if (strcmp(ext, "tga") != 0)
    {
        SDL_Log("Can't open non .tga files");
        return;
    }

    memset(pending_image_path, 0, sizeof(pending_image_path));
    strncpy(pending_image_path, file, strlen(file));
    SDL_SetAtomicInt(&pending_image, 1);
    // if (image)
    // {
    //     SDL_DestroyTexture(image);
    //     image = nullptr;
    // }
    // image = load_tga(file);
}

static const char* image_type_str(int type);
static const char* bool_str(bool val);

static SDL_Texture* load_tga(const char* path)
{
    FILE* fp = fopen(path, "rb");

    if (!fp)
    {
        SDL_Log("Opening file '%s' failed", path);
    }

    uint8_t id_length = fgetc(fp);
    uint8_t color_map_type = fgetc(fp);
    uint8_t image_type = fgetc(fp);

    uint8_t color_map_spec[5];
    fread(color_map_spec, sizeof(color_map_spec), 1, fp);
    uint16_t first_entry_idx = *((uint16_t*)color_map_spec);
    uint16_t color_map_length = *(((uint16_t*)color_map_spec) + 1);
    uint8_t color_map_entry_size = color_map_spec[4];

    uint8_t image_spec[10];
    fread(image_spec, sizeof(image_spec), 1, fp);

    uint16_t x_origin = *((uint16_t*)image_spec);
    uint16_t y_origin = *(((uint16_t*)image_spec) + 1);
    uint16_t image_width = *(((uint16_t*)image_spec) + 2);
    uint16_t image_height = *(((uint16_t*)image_spec) + 3);
    uint8_t pixel_depth = image_spec[8];
    uint8_t image_descriptor = image_spec[9];
    uint8_t alpha_depth = image_descriptor & 0b00001111;
    bool right_to_left = image_descriptor & 0b00010000;
    bool top_to_bottom = image_descriptor & 0b00100000;
    uint8_t interleave_mode = image_descriptor & 0b11000000;

    printf("Image id length: %d\n", id_length);
    printf("Has color map: %s\n", bool_str(color_map_type == 1));
    printf("Image type: %s\n", image_type_str(image_type));

    if (color_map_type)
    {
        printf("First entry index: %d\n", first_entry_idx);
        printf("Color map length: %d\n", color_map_length);
        printf("Color map entry size: %d\n", color_map_entry_size);
    }

    printf("X origin: %d\n", x_origin);
    printf("Y origin: %d\n", y_origin);
    printf("Image width: %d\n", image_width);
    printf("Image height: %d\n", image_height);
    printf("Pixel depth: %d\n", pixel_depth);
    printf("Alpha depth: %d\n", alpha_depth);
    printf("Right to left: %s\n", bool_str(right_to_left));
    printf("Top to bottom: %s\n", bool_str(top_to_bottom));
    printf("Interleave mode: %d\n", interleave_mode);

    uint8_t* id = nullptr;
    uint16_t* pixels = nullptr;
    SDL_Texture* texture = nullptr;
    if (id_length)
    {
        id = (uint8_t*)malloc(id_length);
        fread(id, sizeof(uint8_t), id_length, fp);
    }

    if (color_map_type)
    {
        printf("Color maps not supported. Can't load tga file\n");
        goto done;
    }

    size_t pixel_count = image_width * image_height;
    if (pixel_depth != 16)
    {
        printf("Pixel depth of %d not supported, Can't load tga file\n",
               pixel_depth);
        goto done;
    }

    if ((alpha_depth != 0) && (alpha_depth != 4))
    {
        printf("Alpha depth of %d not supported, Can't load tga file\n",
               alpha_depth);
        goto done;
    }

    pixels = (uint16_t*)calloc(pixel_count, sizeof(uint16_t));
    fread(pixels, sizeof(uint16_t), pixel_count, fp);

    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                SDL_TEXTUREACCESS_STREAMING,
                                image_width, image_height);
    uint32_t* texture_pixels = (uint32_t*)malloc(
        sizeof(uint32_t) * image_width * image_height);

    for (int y = 0; y < image_height; y++)
    {
        for (int x = 0; x < image_width; x++)
        {
            uint16_t pixel = pixels[x + y * image_width];

            if (alpha_depth == 0)
            {
                uint8_t b = pixel & 0x1f;
                uint8_t g = (pixel >> 5) & 0x3f;
                uint8_t r = (pixel >> 11) & 0x1f;

                uint8_t b8 = (b << 3) | (b >> 2);
                uint8_t g8 = g << 2;
                uint8_t r8 = (r << 3) | (r >> 2);
                uint8_t a8 = 255;
                uint32_t pixel32 = ((uint32_t)a8 << 24) |
                                   ((uint32_t)r8 << 16) |
                                   ((uint32_t)g8 << 8) | ((uint32_t)b8);
                texture_pixels[x + (y * image_width)] = pixel32;
            }
            else if (alpha_depth == 4)
            {
                uint8_t b = pixel & 0x0f;
                uint8_t g = (pixel >> 4) & 0x0f;
                uint8_t r = (pixel >> 8) & 0x0f;
                uint8_t a = (pixel >> 12) & 0x0f;

                uint8_t b8 = b * 17;
                uint8_t g8 = g * 17;
                uint8_t r8 = r * 17;
                uint8_t a8 = a * 17;

                if (a == 0)
                {
                    b8 = 0;
                    g8 = 0;
                    r8 = 0;
                }
                else
                {
                    b8 = (b8 * 255 + a8 / 2) / a8;
                    g8 = (g8 * 255 + a8 / 2) / a8;
                    r8 = (r8 * 255 + a8 / 2) / a8;

                    b8 = SDL_clamp(b8, 0, 255);
                    g8 = SDL_clamp(g8, 0, 255);
                    r8 = SDL_clamp(r8, 0, 255);
                }

                uint32_t pixel32 = ((uint32_t)a8 << 24) |
                                   ((uint32_t)r8 << 16) |
                                   ((uint32_t)g8 << 8) | ((uint32_t)b8);
                texture_pixels[x + (y * image_width)] = pixel32;
            }
        }
    }

    SDL_UpdateTexture(texture, nullptr, texture_pixels,
                      image_width * sizeof(uint32_t));
    free(texture_pixels);

done:
    free(pixels);
    free(id);
    fclose(fp);

    return texture;
}

static const char* image_type_str(int type)
{
    switch (type)
    {
    case 0:
        return "No image data";

    case 1:
        return "Uncompressed color-mapped image";

    case 2:
        return "Uncompressed true-color image";

    case 3:
        return "Uncompressed grayscale image";

    case 9:
        return "Run-length encoded color-mapped image";

    case 10:
        return "Run-length encoded true-color image";

    case 11:
        return "Run-length encoded grayscale image";

    case 32:
        return "Huffman-delta-run-length encoded color-mapped image";

    case 33:
        return "Huffman-delta-run-length-4-pass-quadtree-type process "
               "encoded color-mapped image";
    }

    return "Unknown image type";
}

static const char* bool_str(bool val)
{
    if (val)
    {
        return "True";
    }

    return "False";
}
