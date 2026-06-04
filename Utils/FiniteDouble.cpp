#include "FiniteDouble.hpp"
#include "Double.hpp"
#include <cmath>
#include <expected>

FiniteDouble::FiniteDouble(double d)
    : Double::Double(d)
{}

std::expected<FiniteDouble, std::string> FiniteDouble::create(double d) {
    if (!std::isfinite(d)) {
        return std::unexpected<std::string>("");
    }
    return FiniteDouble(d);
}
FiniteDouble FiniteDouble::unsafe_createNocheck(double d) {
    return FiniteDouble(d);
}
