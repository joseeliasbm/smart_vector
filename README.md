# smart_vector
Trabajar con C++ moderno manteniendo su esencia, eligiendo siempre la claridad, la seguridad y los errores explícitos por encima de la optimización extrema y los atajos engañosos es la meta. Esta librería de y para C++20/23 header-only se rige bajo la licencia MIT.

## ¿Por qué smart_vector?
Este proyecto:
- No reescribe `<vector>`.
- No busca superar en rendimiento a la STL.
- No busca replicar a Python u otros lenguajes de alto nivel.
- Quiere que el uso de `<vector>` y `<algorithm>` juntos sea más fácil.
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
        std::cout << "Elemento no encontrado." << "\n";
    }
}
```

## Requisitos de instalación
El estándar usado de C++ es C++20/23, con recomendación en el 23. Como compilador, el probado es GCC, así que en caso de querer implementarse, seguir los pasos a continuación:
1. Descargar el archivo "smart_vector.hpp"
2. Agregarlo a tu proyecto ya sea en el directorio raíz o en uno como include/
3. Si usas solo el archivo `smart_vector.hpp` y el .cpp de tu preferencia (main.cpp en este ejemplo), usa: 
```bash
g++ main.cpp -std=c++23 -o main.exe
```
4. Si usas CMake, asumiendo que tienes ya tu CMakeLists.txt en la carpeta raíz de tu proyecto, usa:
```bash
cmake -S . -B build
cmake --build build
```

## Sobre la API
| Método      | Parámetros                                        | Retorno                       | Restricciones                             | Errores             | Acción                                                      |
|-------------|---------------------------------------------------|-------------------------------|-------------------------------------------|---------------------|-------------------------------------------------------------|
| .push()     | `T value`                                         | `void`                        | n/a                                       | n/a                 | Muta el vector original                                     |
| .insert()   | `std::size_t index, T value`                      | `void`                        | n/a                                       | `std::out_of_range` | Muta el vector original                                     |
| .pop()      | `std::optional<std::size_t> index = std::nullopt` | `T`                           | n/a                                       | `std::out_of_range` | Muta el vector original                                     |
| .clear()    | n/a                                               | `void`                        | n/a                                       | n/a                 | Muta el vector original                                     |
| .sort()     | n/a                                               | `void`                        | Solo tipos de datos numéricos comparables | n/a                 | Muta el vector original                                     |
| .search()   | `const T& value`                                  | `std::optional<std::size_t>`  | `std::equality_comparable<T>`             | n/a                 | Devuelve un nullopt o un std::size_t                        |
| .reverse()  | n/a                                               | `void`                        | n/a                                       | n/a                 | Muta el vector original                                     |
| .filter()   | `std::predicate<const T&> auto pred`              | `smart_vector<T>`             | `std::predicate<const T&>`                | n/a                 | Devuelve un nuevo smart_vector                              |
| .begin()    | n/a                                               | `iterator` / `const_iterator` | n/a                                       | n/a                 | Habilita los bucles range-based y compatibilidad con la STL |
| .end()      | n/a                                               | `iterator` / `const_iterator` | n/a                                       | n/a                 | Habilita los bucles range-based y compatibilidad con la STL |
| .size()     | n/a                                               | `std::size_t`                 | n/a                                       | n/a                 | Devuelve el tamaño del vector                               |
| .is_empty() | n/a                                               | `bool`                        | n/a                                       | n/a                 | Devuelve `true`/`false` según el estado del vector          |
| operator[]  | `std::size_t index`                               | `T&` / `const T&`             | n/a                                       | `std::out_of_range` | Lectura o modificación por índice                           |

## Limitaciones actuales y planes futuros
Actualmente, dejé fuera de la versión v0.1 el tipo `<bool>` como vector debido a sus características peculiares propias de sí. Así mismo, dejé fuera del método `.sort()` los tipos que no son de tipo `std::integral` o `std::floating_point`, incluyendo a `char` y todas sus versiones. A futuro quiero implementar esos, para que sea una librería más completa. También quiero agregar compatibilidad directa con `std::cout`, para poder hacer `std::cout << mi_smart_vector;` en vez de usar for.