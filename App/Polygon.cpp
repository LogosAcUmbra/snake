#include "Polygon.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

#include <vector>

#include "../Math/ComplexNumber.hpp"

namespace NS_display {


// static
::SDL_Window* Polygon::s_default_window = nullptr;
::SDL_Renderer* Polygon::s_default_renderer = nullptr;
::SDL_Color Polygon::s_default_outline_color = {255, 255, 255, 255};
::SDL_Color Polygon::s_default_fill_color = {0, 0, 0, 100}; // default fill color is halfly-transparent
bool Polygon::s_default_fill = true;


void Polygon::s_setDefaultWindowAndRenderer(::SDL_Window* const &w, ::SDL_Renderer* const &r) {
    static uint16_t count = 0;
    if (w == s_default_window && r == s_default_renderer) {
        return;
    }
    if (count > 0) {
        static_log(
            "setDefaultWindowAndRenderer(::SDL_Window* w, ::SDL_Renderer* r)", 
            "default window and renderer have been resetted",
            Logger::WARNING_MID
        );
    }
    s_default_window = w;
    s_default_renderer = r;
    count++;
}

void Polygon::s_setDefaultColors(const ::SDL_Color &outline_color_, const ::SDL_Color &fill_color_, bool fill_) {
    s_default_outline_color = outline_color_;
    s_default_fill_color = fill_color_;
    s_default_fill = fill_;
}


::SDL_Window* Polygon::s_getDefaultWindow() {
    return s_default_window;
}

::SDL_Renderer* Polygon::s_getDefaultRenderer() {
    return s_default_renderer;
}

// constructors

Polygon::Polygon() 
    : m_window(s_default_window), m_renderer(s_default_renderer), m_outline_color(s_default_outline_color), m_fill_color(s_default_fill_color), m_is_fill(s_default_fill)
    {
    helperThrowIfNullWindowOrRenderer("Polygon() /* default constructor */");
}

Polygon::Polygon(const ::SDL_FPoint& arg_centre_pos, const size_t& arg_num_of_sides
    ) : m_centre_pos(arg_centre_pos), m_num_of_sides(arg_num_of_sides), 
        m_window(s_default_window), m_renderer(s_default_renderer), m_outline_color(s_default_outline_color), m_fill_color(s_default_fill_color), m_is_fill(s_default_fill)
    {
    try {
        helperThrowIfNullWindowOrRenderer();
        helperInitVerticesFromNumOfSides();
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "Polygon(const ::SDL_FPoint& arg_centre_pos, const size_t& arg_num_of_sides)",
            e.what()
        );
    }
}

Polygon::Polygon(const ::SDL_FPoint& arg_centre_pos, const std::vector<Vector2d>& arg_vertices
    ) : m_centre_pos(arg_centre_pos), m_num_of_sides(arg_vertices.size()), m_vertex_relative(arg_vertices),
        m_window(s_default_window), m_renderer(s_default_renderer), m_outline_color(s_default_outline_color), m_fill_color(s_default_fill_color), m_is_fill(s_default_fill) 
    {
    try {
        helperThrowIfNullWindowOrRenderer();
        helperUpdateVertexPositions();
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "Polygon(const ::SDL_FPoint& arg_centre_pos, const size_t& arg_num_of_sides)",
            e.what()
        );
    };
}

Polygon::Polygon(::SDL_Window* arg_window, ::SDL_Renderer* arg_renderer
    ) : m_window(arg_window), m_renderer(arg_renderer), 
        m_outline_color(s_default_outline_color), m_fill_color(s_default_fill_color), m_is_fill(s_default_fill)
    {
    helperThrowIfNullWindowOrRenderer("Polygon(::SDL_Window* arg_window, ::SDL_Renderer* arg_renderer)");
}
Polygon::Polygon(::SDL_Window* arg_window, ::SDL_Renderer* arg_renderer, const ::SDL_FPoint& arg_centre_pos, const size_t& arg_num_of_sides
    ) : m_window(arg_window), m_renderer(arg_renderer), m_centre_pos(arg_centre_pos), m_num_of_sides(arg_num_of_sides), 
        m_outline_color(s_default_outline_color), m_fill_color(s_default_fill_color), m_is_fill(s_default_fill)
    {
    try {
        helperThrowIfNullWindowOrRenderer();
        helperInitVerticesFromNumOfSides(false, Vector2d());
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "Polygon(::SDL_Window* arg_window, ::SDL_Renderer* arg_renderer, const ::SDL_FPoint& arg_centre_pos, const size_t& arg_num_of_sides)",
            e.what()
        );
    }
}
Polygon::Polygon(::SDL_Window* arg_window, ::SDL_Renderer* arg_renderer, const ::SDL_FPoint& arg_centre_pos, const std::vector<Vector2d>& arg_vertices)
    : m_window(arg_window), m_renderer(arg_renderer), m_centre_pos(arg_centre_pos), m_num_of_sides(arg_vertices.size()), m_vertex_relative(arg_vertices)
    {
    try {
    helperThrowIfNullWindowOrRenderer();
    helperUpdateVertexPositions();
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "Polygon(::SDL_Window* arg_window, ::SDL_Renderer* arg_renderer, const ::SDL_FPoint& arg_centre_pos, const std::vector<Vector2d>& arg_vertices)",
            e.what()
        );
    }
}



// getters


// setters

void Polygon::setCentrePos(const SDL_FPoint& new_centre_pos) {
    m_centre_pos = new_centre_pos;
    // Update the positions of the m_vertex_relative based on the new centre position
    for (size_t i = 0; i < m_num_of_sides; ++i) {
        m_vertex_absolute[i] = SDL_FPoint {
            static_cast<float>(m_vertex_relative[i].x()) + m_centre_pos.x, 
            static_cast<float>(m_vertex_relative[i].y()) + m_centre_pos.y
        };
    }
}
void Polygon::setVertices(const std::vector<Vector2d>& new_vertices) {
    if (new_vertices.size() < 3) {
        logAndThrow<std::logic_error>("setVertices", "number of m_vertex_relative must be at least 3");
    }
    m_vertex_relative = new_vertices;
    m_num_of_sides = m_vertex_relative.size();
    m_vertex_absolute.resize(m_num_of_sides);
    helperUpdateVertexPositions();
}
void Polygon::setVerticesData(const std::vector<Vector2d>& new_vertices) {
    if (new_vertices.size() != m_num_of_sides) {
        logAndThrow<std::logic_error>("setVerticesData", "Number of m_vertex_relative must be the same as num_of_sides");
    }
    m_vertex_relative = new_vertices;
    helperUpdateVertexPositions();
}
void Polygon::setNumOfSides(const size_t &new_num_of_sides, bool clear_data, const Vector2d &default_val_for_vertices) {
    if (new_num_of_sides < 3) {
        logAndThrow<std::logic_error>("setNumOfSides", "number of sides must be at least 3");
    }
    m_num_of_sides = new_num_of_sides;
    helperInitVerticesFromNumOfSides(clear_data, default_val_for_vertices);
}
void Polygon::helperUpdateVertexPositions() {
    for (size_t i = 0; i < m_num_of_sides; ++i) {
        m_vertex_absolute[i] = SDL_FPoint {
            static_cast<float>(m_vertex_relative[i].x()) + m_centre_pos.x, 
            static_cast<float>(m_vertex_relative[i].y()) + m_centre_pos.y
        };
    }
}

// public edit functions

void Polygon::enlarge(Fraction ratio) {
    for (Vector2d &vertex : m_vertex_relative) {
        vertex *= ratio.get_in_double();
    }
    helperUpdateVertexPositions();
}
void Polygon::rotate(const Angle& radian) {
    this->m_angle += radian;
    // Rotate each vertex using complex number multiplication (Euler's formula)
    ComplexNumber rotator = ComplexNumber::createFromPolar(1.0, radian);
    for (Vector2d &vertex : m_vertex_relative) {
        vertex = (ComplexNumber(vertex) * rotator).toVector2d();
    }
    helperUpdateVertexPositions();
}
void Polygon::rotate(const ComplexNumber& complex) {
    this->m_angle += complex.getAngle();
    for (Vector2d &vertex : m_vertex_relative) {
        vertex = (ComplexNumber(vertex) * complex).toVector2d();
    }
    helperUpdateVertexPositions();
}
void Polygon::rotate(const RotationMatrix2d& rotate_mat) {
    this->m_angle += rotate_mat.getAngleConstReference();
    for (Vector2d &vertex : m_vertex_relative) {
        vertex = rotate_mat * vertex.getBaseConstReference();
    }
    helperUpdateVertexPositions();
}

// public draw functions

void Polygon::draw(SDL_Window* arg_window, SDL_Renderer* arg_renderer) {
    if (arg_renderer != nullptr && arg_window == nullptr && m_is_fill) {
        logAndThrow<std::logic_error>("draw", "drawWithFill needs window");
    }
    arg_renderer = arg_renderer == nullptr ? m_renderer : arg_renderer;
    arg_window = arg_window == nullptr ? m_window : arg_window;
    
    try {
        if (m_is_fill) {
            helperDrawWithFill(arg_window, arg_renderer, m_outline_color, m_fill_color);
        } else {
            helperDrawOutline(arg_renderer, m_outline_color);
        }
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "draw(SDL_Window* arg_window, SDL_Renderer* arg_renderer)",
            e.what()
        );
    }
}

void Polygon::draw() const {
    try {
        if (m_is_fill) {
            helperDrawWithFill(m_window, m_renderer, m_outline_color, m_fill_color);
        } else {
            helperDrawOutline(m_renderer, m_outline_color);
        }
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "draw() const",
            e.what()
        );
    }
}
void Polygon::draw(bool arg_fill) const {
    try {
        if (arg_fill) {
            helperDrawWithFill(m_window, m_renderer, m_outline_color, m_fill_color);
        } else {
            helperDrawOutline(m_renderer, m_outline_color);
        }
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "draw(bool arg_fill) const",
            e.what()
        );
    }
}

void Polygon::drawWithoutFill() const {
    try {
        helperDrawOutline(m_renderer, m_outline_color);
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "drawWithoutFill() const",
            e.what()
        );
    }
}
void Polygon::drawWithoutFill(const ::SDL_Color& arg_outline_color) const {
    try {
        helperDrawOutline(m_renderer, arg_outline_color);
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "drawWithoutFill(const ::SDL_Color& arg_outline_color) const",
            e.what()
        );
    }
}

void Polygon::drawWithFill() const {
    try {
        helperDrawWithFill(m_window, m_renderer, m_outline_color, m_fill_color);
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "drawWithFill() const",
            e.what()
        );
    }
}
void Polygon::drawWithFill(const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const {
    try {
        helperDrawWithFill(m_window, m_renderer, arg_outline_color, arg_fill_color);
    } catch (const std::exception& e) {
        logAndThrow<Logger::SeeAbove>(
            "drawWithFill(const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const",
            e.what()
        );
    }
}

bool Polygon::isInside(const int& pos_x, const int& pos_y) const noexcept {
    // Check if the point is inside the polygon using the ray-casting algorithm
    int count = 0;
    for (size_t i = 0; i < m_num_of_sides; ++i) {
        const SDL_FPoint& v1 = m_vertex_absolute[i];
        const SDL_FPoint& v2 = m_vertex_absolute[(i + 1) % m_num_of_sides];
        // judging that does the horizontal ray formed by casting the pos to right intersects with the line_segment of v1 and v2
        if (((v1.y > pos_y) != (v2.y > pos_y)) && // height of pos is in between v1 and v2
            (pos_x < ((v2.x - v1.x) * (pos_y - v1.y) / (v2.y - v1.y) + v1.x)) // pos is at the left of the line_segment v2-v1
        ) {
            count++;
        }
    }
    return count % 2 == 1;
}
bool Polygon::isInside(const float& pos_x, const float& pos_y) const noexcept {
    // Check if the point is inside the polygon using the ray-casting algorithm
    int count = 0;
    for (size_t i = 0; i < m_num_of_sides; ++i) {
        const SDL_FPoint& v1 = m_vertex_absolute[i];
        const SDL_FPoint& v2 = m_vertex_absolute[(i + 1) % m_num_of_sides];
        // judging that does the horizontal ray formed by casting the pos to right intersects with the line_segment of v1 and v2
        if (((v1.y > pos_y) != (v2.y > pos_y)) && // height of pos is in between v1 and v2
            (pos_x < ((v2.x - v1.x) * (pos_y - v1.y) / (v2.y - v1.y) + v1.x)) // pos is at the left of the line_segment v2-v1
        ) {
            count++;
        }
    }
    return count % 2 == 1;
}


void Polygon::helperConstructDos() {
    // Checks
    helperThrowIfNullWindowOrRenderer("helperConstructDos");
    // Initialize m_vertex_relative and positions of m_vertex_relative
    m_vertex_relative.resize(m_num_of_sides);
    m_vertex_absolute.resize(m_num_of_sides);
}
void Polygon::helperThrowIfNullWindowOrRenderer(const std::string& func_name) const {
    if (!m_window) {
        logAndThrow<std::logic_error>(func_name, "Window is null");
    }
    if (!m_renderer) {
        logAndThrow<std::logic_error>(func_name, "Renderer is null");
    }
}
void Polygon::helperThrowIfNumOfSidesIsNotValid(const std::string& func_name) const {
    log("helper_throw_if_num_of_sides_is_not_valid", "this should be a no use function", Logger::WARNING_HIGH);
    if (m_num_of_sides < 3) {
        logAndThrow<std::logic_error>(func_name, "Number of sides must be at least 3");
    }
}

void Polygon::helperInitVerticesFromNumOfSides(bool clear_data, const Vector2d& default_val_for_vertices) {
    if (clear_data) {
        m_vertex_relative.assign(m_num_of_sides, default_val_for_vertices);
    } else {
        m_vertex_relative.resize(m_num_of_sides, default_val_for_vertices);
    }
    m_vertex_absolute.resize(m_num_of_sides);
    helperUpdateVertexPositions();
}

void Polygon::helperDrawOutline(SDL_Renderer* arg_renderer, const ::SDL_Color& arg_color) const {
    if (! ::SDL_SetRenderDrawColor(arg_renderer, arg_color.r, arg_color.g, arg_color.b, arg_color.a)) {
        logAndThrow_SDL_failure<std::runtime_error>(
            "helperDrawOutline(SDL_Renderer* arg_renderer, const ::SDL_Color& arg_color) const", 
            "SDL_SetRenderDrawColor"
        );
    }
    if (m_vertex_absolute.size() > INT_MAX) {
        logAndThrow<std::range_error>(
            "helperDrawOutline(SDL_Renderer* arg_renderer, const ::SDL_Color& arg_color) const", 
            "m_vertex_absolute.size() (val:" + std::to_string(m_vertex_absolute.size()) + ") is unable to be cast into type `int`");
    }
    if (! ::SDL_RenderLines(arg_renderer, m_vertex_absolute.data(), static_cast<int>(m_vertex_absolute.size()))) {
        logAndThrow_SDL_failure<std::runtime_error>(
            "helperDrawOutline(SDL_Renderer* arg_renderer, const ::SDL_Color& arg_color) const", 
            "SDL_RenderLines"
        );
    }
}

void Polygon::helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const {
    if (! ::SDL_SetRenderDrawColor(arg_renderer, arg_fill_color.r, arg_fill_color.g, arg_fill_color.b, arg_fill_color.a)) {
        logAndThrow_SDL_failure<std::runtime_error>(
            "helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const", 
            "SDL_SetRenderDrawColor"
        );
    }
    // Create an off-screen buffer to draw the polygon
    int windowWidth, windowHeight;
    if (! ::SDL_GetWindowSize(arg_window, &windowWidth, &windowHeight)) {
        logAndThrow_SDL_failure<std::runtime_error>(
            "helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const", 
            "SDL_GetWindowSize"
        );
    }
    
    ::SDL_Texture* offscreenTexture = ::SDL_CreateTexture(arg_renderer, ::SDL_PIXELFORMAT_RGBA32, ::SDL_TEXTUREACCESS_TARGET, windowWidth, windowHeight);
    if (!offscreenTexture) {
        logAndThrow_SDL_failure<std::runtime_error>(
            "helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const", 
            "SDL_CreateTexture"
        );
    }
    
    // Draw and fill the polygon on the off-screen buffer
    if (! ::SDL_SetRenderTarget(arg_renderer, offscreenTexture)) {
        logAndThrow_SDL_failure<std::runtime_error>(
            "helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const", 
            "SDL_SetRenderTarget"
        );
    }
    
    try { helperDrawOutline(m_renderer, arg_outline_color); }
    catch (const std::exception& e) { 
        logAndThrow_SDL_failure<Logger::SeeAbove>(
            "helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const", 
            e.what()
        );
    }
    
    try { SdlUtils::flood_fill_F(arg_renderer, m_centre_pos, arg_fill_color); }
    catch (const std::exception& e) {
        logAndThrow_SDL_failure<Logger::SeeAbove>(
            "helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const", 
            e.what()
        );
    }
    
    
    
    
    // Copy the filled polygon from the off-screen buffer to the window renderer
    if (! ::SDL_SetRenderTarget(m_renderer, nullptr)) { // reset to default target
        logAndThrow_SDL_failure<std::runtime_error>(
            "helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const", 
            "SDL_SetRenderTarget"
        );
    }
    if (! ::SDL_RenderTexture(m_renderer, offscreenTexture, NULL, NULL)) {
        logAndThrow_SDL_failure<std::runtime_error>(
            "helperDrawWithFill(SDL_Window* arg_window, SDL_Renderer* arg_renderer, const ::SDL_Color& arg_outline_color, const ::SDL_Color& arg_fill_color) const", 
            "SDL_RenderTexture"
        );
    }
    
    // doNOT do ::SDL_RenderPresent(renderer);
    // Handle events and cleanup
    ::SDL_DestroyTexture(offscreenTexture);
}



}