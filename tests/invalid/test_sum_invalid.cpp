#include <vector>
#include "core_numeric.h"

int main() {
    std::vector<const char*> v{"a", "b"};

    // ERROR ESPERADO:
    // const char* no cumple Addable con retorno same_as<T>.
    auto r = core_numeric::sum(v);

    return 0;
}