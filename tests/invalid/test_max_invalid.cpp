#include <vector>
#include "core_numeric.h"

struct SinComparacion {
    int x;
};

int main() {
    std::vector<SinComparacion> v{{1}, {2}};

    // ERROR ESPERADO:
    // SinComparacion no cumple Comparable porque no implementa operator>.
    auto r = core_numeric::max(v);

    return 0;
}