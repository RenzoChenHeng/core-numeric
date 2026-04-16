#include <iostream>
#include <vector>
#include "core_numeric.h"

struct Punto {
    double x;
    double y;

    Punto() : x(0.0), y(0.0) {}
    Punto(double x_, double y_) : x(x_), y(y_) {}

    Punto operator+(const Punto& other) const {
        return Punto(x + other.x, y + other.y);
    }

    Punto operator-(const Punto& other) const {
        return Punto(x - other.x, y - other.y);
    }

    Punto operator*(const Punto& other) const {
        return Punto(x * other.x, y * other.y);
    }

    Punto operator/(std::size_t n) const {
        return Punto(x / n, y / n);
    }

    bool operator>(const Punto& other) const {
        return (x * x + y * y) > (other.x * other.x + other.y * other.y);
    }
};

std::ostream& operator<<(std::ostream& os, const Punto& p) {
    return os << "(" << p.x << ", " << p.y << ")";
}

int main() {
    using namespace core_numeric;

    std::vector<int> vi{1, 2, 3, 4};
    std::vector<double> vd{1.0, 2.0, 3.0};
    std::vector<Punto> vp{{1.0, 2.0}, {3.0, 4.0}, {5.0, 6.0}};

    std::cout << "     TESTS VALIDOS      \n\n";

    std::cout << "sum(int): " << sum(vi) << "\n";
    std::cout << "sum(double): " << sum(vd) << "\n";
    std::cout << "sum(Punto): " << sum(vp) << "\n\n";

    std::cout << "mean(double): " << mean(vd) << "\n";
    std::cout << "mean(Punto): " << mean(vp) << "\n\n";

    std::cout << "variance(double): " << variance(vd) << "\n";
    std::cout << "variance(Punto): " << variance(vp) << "\n\n";

    std::cout << "max(double): " << max(vd) << "\n";
    std::cout << "max(Punto): " << max(vp) << "\n\n";

    auto squared_sum = transform_reduce(vd, [](double x) {
        return x * x;
    });
    std::cout << "transform_reduce(double, x*x): " << squared_sum << "\n\n";

    std::cout << "sum_variadic(1, 2, 33, 4): "
              << sum_variadic(1, 2, 33, 4) << "\n";

    std::cout << "mean_variadic(1.0, 2.0, 3.0, 4.0): "
              << mean_variadic(1.0, 2.0, 3.0, 4.0) << "\n";

    std::cout << "variance_variadic(1.0, 2.0, 3.0, 4.0): "
              << variance_variadic(1.0, 2.0, 3.0, 4.0) << "\n";

    std::cout << "max_variadic(1.0, 2.7, 3.0, 4.0): "
              << max_variadic(1.0, 2.7, 3.0, 4.0) << "\n\n";

    return 0;
}