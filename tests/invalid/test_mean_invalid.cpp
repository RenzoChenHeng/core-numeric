#include <vector>
#include <string>
#include "core_numeric.h"

int main() {
    std::vector<std::string> v{"a", "b"};

    // ERROR ESPERADO:
    // std::string no cumple Divisible porque no existe string / size_t.
    auto r = core_numeric::mean(v);

    return 0;
}