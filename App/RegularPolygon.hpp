#ifndef REGULAR_POLYGON_HPP
#define REGULAR_POLYGON_HPP


#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>

#include <string>
#include <stdexcept>
#include <cmath>
#include <vector>
#include <numbers>

#include "../Logger/Logger.hpp"
#include "../Math/Math.hpp"
#include "SdlUtils.hpp"
#include "Polygon.hpp"

namespace NS_display {
    

class RegularPolygon : public Polygon {

using ParentMember = Polygon;

protected:
    int radius;
    void calculateVertices();
    
    // Update the positions of the m_vertex_absolute based on the current centre position
    void calculatePosOfVertices();

    void log(const std::string& where, const std::string& message, Logger::LogLevel level = Logger::INFO) const {
        Logger::log("RegularPolygon<" + std::to_string(Polygon::m_num_of_sides) + ">::" + where, message, level);
    }
    template <typename ExceptionType>
    [[noreturn]] inline void logAndThrow(const std::string& where, const std::string& message) {
        Logger::logAndThrow<ExceptionType>("RegularPolygon<" + std::to_string(m_num_of_sides) + ">::" + where, message);
    }

public:
    inline RegularPolygon(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const SDL_FPoint& arg_centre_pos, const size_t& arg_num_of_sides, int arg_radius)
        : Polygon(arg_window, arg_renderer, arg_centre_pos, arg_num_of_sides), radius(arg_radius) {
        if (radius <= 0) {
            logAndThrow<std::invalid_argument>(
                "RegularPolygon(SDL_Renderer* arg_renderer, int arg_radius) /* constructor */", 
                "Radius must be positive"
            );
        }
        calculateVertices();
        calculatePosOfVertices();
    }

    void setRadius(int new_radius);

    void draw() const {
        ParentMember::draw();
    }


};

}


#endif // REGULAR_POLYGON_HPP