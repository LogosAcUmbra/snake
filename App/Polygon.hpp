#ifndef POLYGON_HPP
#define POLYGON_HPP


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


namespace NS_display {

class Polygon { // positioned polygon with NumOfSides sides

protected:
    using Vector2d = NS_math::Vector2d;
    using Fraction = NS_math::Fraction;
    using Angle = NS_math::Angle;
    using ComplexNumber = NS_math::ComplexNumber;
    using RotationMatrix2d = NS_math::RotationMatrix<2>;

protected:
    ::SDL_Window* m_window; // non-owning // don't delete
    ::SDL_Renderer* m_renderer; // non-owning // don't delete
    ::SDL_FPoint m_centre_pos = {0, 0}; // default centre position is (0, 0)
    NS_math::Angle m_angle { 0 };
    size_t m_num_of_sides = 0; // number of sides of the polygon
    std::vector<Vector2d> m_vertex_relative; // vertices of the polygon
    std::vector<SDL_FPoint> m_vertex_absolute; // absolute positions of vertices of the polygon
    static ::SDL_Window* s_default_window;
    static ::SDL_Renderer* s_default_renderer;
public:
    static ::SDL_Color s_default_outline_color;
    static ::SDL_Color s_default_fill_color;
    static bool s_default_fill;
    mutable ::SDL_Color m_outline_color = s_default_outline_color;
    mutable ::SDL_Color m_fill_color = s_default_fill_color;
    mutable bool m_is_fill = true; // whether the polygon is filled or not

    // # public static methods

    static void s_setDefaultWindowAndRenderer(::SDL_Window* const &w, ::SDL_Renderer* const &r);
    static void s_setDefaultColors(const ::SDL_Color& outline_color_, const ::SDL_Color& fill_color_, bool fill);
    
    static ::SDL_Window* s_getDefaultWindow();
    static ::SDL_Renderer* s_getDefaultRenderer();

    // # constructors

    explicit Polygon(::SDL_Window* arg_window, ::SDL_Renderer* arg_renderer);
    explicit Polygon(::SDL_Window* arg_window, ::SDL_Renderer* arg_renderer, const ::SDL_FPoint& arg_centre_pos, const size_t& arg_num_of_sides);
    explicit Polygon(::SDL_Window* arg_window, ::SDL_Renderer* arg_renderer, const ::SDL_FPoint& arg_centre_pos, const std::vector<Vector2d>& arg_vertices);

    /* 
    constructor
    note: this constructor uses static defaults
    */
    explicit Polygon(const ::SDL_FPoint& arg_centre_pos, const size_t& arg_num_of_sides);
    // uses static default variables
    explicit Polygon(const ::SDL_FPoint& arg_centre_pos, const std::vector<Vector2d>& arg_vertices);

    // copy constructor
    Polygon(const Polygon& other) = default;

    // default constructor
    explicit Polygon();

    // desturctor
    virtual ~Polygon() = default;

    const ::SDL_Window *getWindow() const noexcept { return m_window; }
    const ::SDL_Renderer *getRenderer() const noexcept { return m_renderer; }
    const ::SDL_FPoint &getCentrePos() const noexcept { return m_centre_pos; }
    const std::vector<Vector2d> &getVertices() const noexcept { return m_vertex_relative; }
    const std::vector<::SDL_FPoint> &getPosOfVertices() const noexcept { return m_vertex_absolute; }

    void setCentrePos(const SDL_FPoint& new_centre_pos);
    void setVertices(const std::vector<Vector2d>& new_vertices);
    void setVerticesData(const std::vector<Vector2d>& new_vertices);
    void setNumOfSides(const size_t &new_num_of_sides, bool clear_data = false, const Vector2d &default_val_for_vertices = Vector2d());
    
    void enlarge(Fraction ratio);
    void rotate(const Angle& radian);
    void rotate(const ComplexNumber& complex);
    void rotate(const RotationMatrix2d& rotate_mat);

    void draw(SDL_Window* arg_window, SDL_Renderer* arg_renderer);
    void draw() const;
    void draw(bool arg_fill) const;
    void drawWithoutFill() const;
    void drawWithoutFill(const ::SDL_Color& arg_outline_color) const;
    void drawWithFill() const;
    void drawWithFill(const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const;
    
    // Check if the point is inside the polygon
    bool isInside(const int& pos_x, const int& pos_y) const noexcept;
    bool isInside(const float& pos_x, const float& pos_y) const noexcept;

private:
    
    void log(const std::string& where, const std::string& message, Logger::LogLevel level = Logger::INFO) const {
        Logger::log("Polygon::" + where, message, level);
    }
    static void static_log(const std::string& where, const std::string& message, Logger::LogLevel level = Logger::INFO) {
        Logger::log("Polygon::" + where, message, level);
    }
    
    template <typename ExceptionType> \
    [[noreturn]] inline void logAndThrow(const std::string& where, const std::string& message) const {
        Logger::logAndThrow<ExceptionType>(
            "Polygon::" + where
                + "\nmember status {"
                  "\n  renderer: " + string_utils_ns::convertPtrToString(m_renderer)
                + "\n  m_vertex_relative:" + string_utils_ns::iterableToStr(m_vertex_relative.begin(), m_vertex_relative.end(), Vector2d::s_toString)
                + "\n  centre_pos(" << (m_centre_pos)
                + ")\n  mutable m_outline_color(" + m_outline_color.to_string()
                + ")\n  mutable fill_color(" + m_fill_color.to_string() 
                + ")\n}", 
            message
        );
    }
    
    template <typename ExceptionType = std::runtime_error> \
    [[noreturn]] inline void logAndThrow_SDL_failure(const std::string& where, const std::string& sdl_func_name) const {
        this->logAndThrow<ExceptionType>(
            where, 
            sdl_func_name + " failed: " + SDL_GetError()
        );
    }

    void helperConstructDos();
    void helperThrowIfNullWindowOrRenderer(const std::string& func_name = "helperThrowIfNullWindowOrRenderer") const;
    void helperThrowIfNumOfSidesIsNotValid(const std::string& func_name) const;

    void helperInitVerticesFromNumOfSides(bool clear_data = false, const Vector2d& default_val_for_vertices = Vector2d());
    // Update the positions of the m_vertex_relative based on the current centre position
    // It should only be used after m_vertex_absolute has the correct size
    void helperUpdateVertexPositions();

    // this function is used to draw the outline of the shape
    // caution: it does not check the renderer
    void helperDrawOutline(SDL_Renderer* arg_renderer, const ::SDL_Color& arg_color) const;
    // this function is used to draw the polygon (including outline and fill)
    // caution: it does not check the renderer
    void helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const;
};

}


#endif // POLYGON_HPP