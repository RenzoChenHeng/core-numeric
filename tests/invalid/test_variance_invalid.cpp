#include <vector>
#include <string>
#include "core_numeric.h"

int main() {
    std::vector<std::string> v{"a", "b"};

    // ERROR ESPERADO:
    // std::string no cumple los requisitos necesarios para variance:
    // no tiene resta, multiplicacion ni division validas.
    auto r = core_numeric::variance(v);

    return 0;
}