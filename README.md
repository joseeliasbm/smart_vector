# smart_vector
Trabajar con C++ moderno manteniendo su escencia, eligiendo siempre la claridad, la seguridad y los errores explícitos por encima de la optimización extrema y los atajos engañosos es la meta. Esta librería de y para C++20/23 header-only se rige bajo la licencia MIT.

## ¿Por qué smart_vector?
Este proyecto:
- No reescribe `<vector>`.
- No busca superar en rendimiento a la STL.
- No busca replicar a Python u otros lenguajes de alto nivel.
- Quiere que el uso de `<vector>` y `<algorithmn>` juntos sea más fácil.
- Quiere que el paso a C++ desde otros lenguajes sea más simple.
- Prioriza la comodidad del programador antes que el rendimiento del programa (sin llegar a extremos)

## Antes vs Después
### Código antes de smart_vector
```cpp
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> nums = {10, 25, 30, 45, 25};
    int target = 25;

    auto it = std::find(nums.begin(), nums.end(), target);

    if (it != nums.end()) {
        auto indice = std::distance(nums.begin(), it);
        std::cout << "Encontrado en el índice: " << indice << "\n";
    } else {
        std::cout << "No encontrado\n";
    }
    return 0;
}

```
### Código después de smart_vector
```cpp
#include <iostream>
#include "smart_vector.hpp"

int main(){
    smart_vector<int> nums = {10, 25, 30, 45, 25};
    int target = 25;
    auto idx = nums.search(target);

    if(idx){
        std::cout << "Encontrado en el índice: " << *idx << "\n";
    } else{

    }
}
```