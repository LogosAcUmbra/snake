#pragma once

#include <cmath>

class Double {
protected:
    inline static double s_tolerance = 1e-9;
    double m_data;
    Double(double data) : m_data(data) {}
public:
    // default constructor
    static Double create() {
        return Double(0.0);
    }
    // constructor
    static Double create(double data) {
        return Double(data);
    }
    // copy constructor
    static Double create(const Double &other) {
        return Double(other.m_data);
    }

    // getter
    double get() const {
        return m_data;
    }
    // get reference
    double &getRef() {
        return m_data;
    }
    // get pointer
    double *getPtr() {
        return &m_data;
    }

    // assignment operator
    Double &operator=(double data) {
        m_data = data;
        return *this;
    }
    // copy assignment operator
    Double &operator=(const Double &other) {
        m_data = other.m_data;
        return *this;
    }
    
    bool operator==(const Double &other) const {
        return std::abs(this->m_data - other.m_data) < s_tolerance;
    }
    Double operator+(const Double &other) const {
        return Double(m_data + other.m_data);
    }
    Double operator-(const Double &other) const {
        return Double(m_data - other.m_data);
    }
    Double operator*(const Double &other) const {
        return Double(m_data * other.m_data);
    }
    Double operator/(const Double &other) const {
        return Double(m_data / other.m_data);
    }
};
