#ifndef PICTURE_HPP
#define PICTURE_HPP


#include <filesystem>
#include <SDL3/SDL.h>

namespace NS_display {

namespace fs = std::filesystem;
    
class Picture {
private:
    SDL_Window* window;
    fs::path path;
private:
};

}

#endif // PICTURE_HPP