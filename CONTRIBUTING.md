# Guía de Contribución — `servicio-cpp-gt1`

Gracias por contribuir al microservicio en C++ (`servicio-cpp-gt1`). Para que tu Pull Request pueda ser revisado, aceptado y evaluado correctamente, sigue estrictamente estas normas.

## 1. Configuración del entorno y Git

1. **Identidad en Git (obligatorio):** Todos los commits deben estar firmados con tu nombre real y correo electrónico. No se aceptarán commits atribuidos a herramientas de IA.

```bash
   git config user.name "Tu Nombre y Apellidos"
   git config user.email "tu.email@ejemplo.com"
```

2. **Sincronización limpia:** Configura `pull.ff only` para evitar commits de fusión automáticos innecesarios:

```bash
   git config --global pull.ff only
```

3. **Hooks de Git:** Activa los hooks del repositorio antes de hacer tu primer commit:

```bash
   git config core.hooksPath .githooks
```

4. **Entorno C++:** tienes dos opciones:
   - **Dev Container (recomendado):** con Docker y VS Code (extensión *Dev Containers*), abre el repositorio y ejecuta *Dev Containers: Reopen in Container*. Trae GCC, CMake, Ninja y clang-format en las versiones del proyecto y activa los hooks automáticamente.
   - **Instalación local (Linux o WSL2):** un compilador compatible con C++17 o superior (`g++`/`clang++`), **CMake 3.21+**, Ninja y **clang-format 21.1.8** (`pip install clang-format==21.1.8`). Usa exactamente esa versión de clang-format: otras formatean distinto y el CI rechazaría tu PR.

## 2. Flujo de trabajo (Fork + Pull Request)

Como colaborador externo al equipo propietario de `servicio-cpp-gt1`, debes trabajar desde un **fork**:

1. **Elige un Issue:** Revisa la pestaña **Issues** y comenta en el algoritmo que vas a implementar para evitar duplicar trabajo. Solo se aceptan contribuciones de código no triviales (editar documentación no es válido).
2. **Haz Fork y clona tu copia:** pulsa *Fork* en GitHub, clona **tu fork** y añade el repositorio original como `upstream`:

```bash
   git clone https://github.com/<TU_USUARIO>/servicio-cpp-gt1.git
   cd servicio-cpp-gt1
   git remote add upstream https://github.com/I-FJ-I/servicio-cpp-gt1.git
```

3. **Crea una rama desde `main`:**

```bash
   git switch main
   git pull --ff-only upstream main
   git switch -c feat/<nombre-algoritmo>
```

4. **Implementa y verifica en local:** Compila el proyecto con CMake y comprueba que todos los tests pasan antes de subir tus cambios:

```bash
   cmake -B build -DBUILD_TESTING=ON
   cmake --build build
   ctest --test-dir build --output-on-failure
```

5. **Sube tu rama y abre un Pull Request:**

```bash
   git push -u origin feat/<nombre-algoritmo>
```

- Rellena todas las secciones de la plantilla del Pull Request.
- Enlaza el issue correspondiente escribiendo `Closes #<numero-del-issue>` en la descripción.

## 3. Requisitos técnicos de los algoritmos en C++

Cualquier algoritmo nuevo debe integrarse en el endpoint `POST /api/v1/benchmark` respetando el contrato común (`"language": "cpp"`) y cumpliendo estas reglas:

- **Protocolo de medición:** Se deben ejecutar **5 mediciones** independientes (usando un reloj monótono de alta precisión como `std::chrono::steady_clock`) y devolver la **mediana** del tiempo en milisegundos (`timeMs`), con `"runs": 5`.
- **Algoritmos de ordenación (`quicksort`, `insertionsort`, `selectionsort`):** Usa entradas pseudoaleatorias que no favorezcan un orden concreto. Las cinco mediciones deben partir de copias sin ordenar de la misma entrada; `benchmark_integer_sort` ya prepara ese patrón para `std::vector<int>`.
- **Fibonacci (`fibonacci`):** programación dinámica iterativa con la firma
  `std::uint64_t fibonacci(int n)`, con F(0)=0 y F(1)=1. A partir de n = 94 el
  valor no cabe en 64 bits: se devuelve **F(n) módulo 2^64** (el desbordamiento
  de enteros sin signo está definido en C++). Tests mínimos: F(10)=55,
  F(93)=12200160415121876738 y F(94)=1293530146158671551.
- **Fibonacci y matmul** no ordenan vectores: mide con `measure_median_ms` y pasa
  el resultado a `keep_result` para que el compilador no elimine el cálculo.
- **Multiplicación de matrices (`matmul`):** Debe operar sobre matrices cuadradas de dimensiones `size x size` según el parámetro `size` recibido en la petición.

### Cómo añadir un algoritmo

La API y el sistema de benchmarking están separados. Para integrar un algoritmo
nuevo, sigue estos pasos:

1. **Implementa el algoritmo** en `src/algorithms/<nombre>.cpp` y declara su
   interfaz en el `.hpp` correspondiente. Esta capa no debe depender de HTTP ni
   de la API.
2. **Añade su ejecutor de benchmark** en
   `src/benchmark/runners/<nombre>.cpp` y declara la función
   `double benchmark_<nombre>(int size)` en su cabecera. Para ordenaciones usa
   `benchmark_integer_sort(size, funcion)`, que genera la entrada y devuelve la
   mediana de cinco ejecuciones. Para el resto usa
   `measure_median_ms(prepare, run)` y pasa el resultado a `keep_result`, por ejemplo:
   `return measure_median_ms([] {}, [size] { keep_result(fibonacci(size)); });`
3. **Registra el ejecutor** en `src/benchmark/algorithm_registry.cpp`. Si el
   nombre ya está reservado con `nullptr`, sustituye ese valor por la función
   nueva; si es un algoritmo nuevo, añade una entrada al catálogo. El catálogo
   alimenta tanto `GET /api/v1/algorithms` como la validación del benchmark: no
   añadas rutas ni listas paralelas en `src/api/`.
4. **Declara los nuevos `.cpp` en CMakeLists.txt**: el algoritmo en el target
   `algorithms` y el ejecutor en `benchmarking`.
5. **Añade tests**: tests unitarios del algoritmo y un test de integración que
   compruebe el contrato del endpoint. Registra los tests en `tests/CMakeLists.txt`.

## 4. Tests y calidad del código

- **Dónde va cada cosa:** los algoritmos puros en `src/algorithms/`, sus
  ejecutores y el catálogo en `src/benchmark/`, la capa HTTP en `src/api/` y los
  tests en `tests/`. Toma como referencia `src/algorithms/mergesort.*`,
  `src/benchmark/runners/mergesort.*` y `tests/test_mergesort.cpp`.
- **Tests unitarios:** Todo PR debe añadir tests unitarios con **GoogleTest** (registrados en `tests/CMakeLists.txt` con la etiqueta `unit`) que verifiquen que el algoritmo produce resultados exactos (por ejemplo, comprobando con `std::is_sorted` que el vector queda ordenado y que contiene los mismos elementos).
- **Formato:** el código sigue el estilo de Google (`.clang-format`). El hook de pre-commit lo aplica solo; el CI rechaza el PR si algún fichero no está formateado. Usa `std::` explícito y no uses `using namespace` (lo prohíbe la guía de estilo de Google).
- **Tests de integración:** El endpoint `POST /api/v1/benchmark` debe responder correctamente con el nuevo algoritmo sin romper los endpoints ni algoritmos existentes.
- **Uso de IA:** Está permitido apoyarse en asistentes de IA, pero debes revisar, comprender y validar todo el código C++ y su gestión de memoria antes de abrir el PR.

## 5. Revisión y política de fusión

- **Pipeline de CI:** El PR debe superar todos los checks automáticos de compilación y tests en verde.
- **Revisión de Code Owners:** Al menos un miembro del equipo propietario de `servicio-cpp-gt1` debe revisar y aprobar el PR, y todas las conversaciones deben quedar resueltas.
- **Estrategia de merge:** Este repositorio utiliza **Squash and merge** para mantener un historial lineal y limpio en `main` donde cada Pull Request equivale a un único commit con significado.
