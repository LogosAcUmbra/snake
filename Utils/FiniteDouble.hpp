#pragma once

#include "Double.hpp"

#include <string>
#include <expected>

class FiniteDouble : Double {
    FiniteDouble(double d);
public:
    static std::expected<FiniteDouble, std::string> create(double d);
    static FiniteDouble unsafe_createNocheck(double d);

    bool operator==(const FiniteDouble &other) const {
        return std::abs(m_data - other.m_data) < Double::s_tolerance;
    }
    FiniteDouble operator+(const FiniteDouble &other) const {
        return FiniteDouble(m_data + other.m_data);
    }
    FiniteDouble operator-(const FiniteDouble &other) const {
        return FiniteDouble(m_data - other.m_data);
    }
    FiniteDouble operator*(const FiniteDouble &other) const {
        return FiniteDouble(m_data * other.m_data);
    }
    FiniteDouble operator/(const FiniteDouble &other) const {
        if (other.operator==(0.0)) {
            throw;
        }
        return FiniteDouble(m_data / other.m_data);
    }

    // slicing
    Double getBase() const {
        return *this;
    }
};