#ifndef MY_SDL_OSTREAM_OVERLOADS
#define MY_SDL_OSTREAM_OVERLOADS


#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

#include <ostream>

std::ostream& operator<<(std::ostream& os, const SDL_Color& c) {
    os << "{ " 
       << c.r << ", " << c.g << ", "<< c.b << ", " << c.a 
       << " }";
    return os;
}
std::ostream& operator<<(std::ostream& os, const SDL_Point& p) {
    os << "{ "
       << p.x << ", " << p.y
       << " }";
    return os;
}
// std::ostream& operator<<(std::ostream& os, ) {
//     return os;
// }

#endif // MY_SDL_OSTREAM_OVERLOADS