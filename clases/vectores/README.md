# Vectores: leer datos de stdin

Esta carpeta contiene los archivos que uso en las clases de competitive programming para enseñar cómo **leer datos desde la entrada estándar (stdin) y guardarlos en vectores** para poder trabajar con ellos.

## Archivos

| Archivo      | Lenguaje |
|--------------|----------|
| `main.cpp`   | C++      |
| `main.py`    | Python   |
| `main.java`  | Java     |

Los tres hacen lo mismo en distintos lenguajes: leer la cantidad de elementos, leer los elementos desde stdin, guardarlos en un vector (o lista / `ArrayList`) y operar sobre ellos.

## Idea principal

En un problema de competencia, los datos llegan por stdin, no por teclado ni por archivos fijos. El flujo típico es:

1. Leer cuántos datos vienen.
2. Crear un vector con ese tamaño (o ir agregando elementos).
3. Leer cada elemento desde stdin y guardarlo en el vector.
4. Trabajar con el vector: recorrerlo, sumar, buscar, ordenar, etc.

## Cómo usar los archivos

### Compilar y ejecutar

**C++**
```bash
g++ -O3 main.cpp -o main
./main < input.txt
```

**Python**
```bash
python3 main.py < input.txt
```

**Java**
```bash
javac main.java
java Main < input.txt
```

### Ejemplo de entrada

Un archivo `input.txt` de ejemplo:

```
5
3 1 4 1 5
```

La primera línea indica cuántos números siguen, y la segunda línea contiene esos números separados por espacios.

Para probar, también se puede escribir la entrada directamente en la terminal y terminarla con `Ctrl+D` (Linux/macOS) o `Ctrl+Z` y luego Enter (Windows).

## Puntos importantes para la clase

- **Leer con `cin` / `input()` / `Scanner`** y no con rutas de archivo: el juez siempre entrega los datos por stdin.
- **Reservar el tamaño correcto** del vector cuando se conoce la cantidad de elementos (`vector<int> v(n);` en C++, `[0] * n` en Python, `new int[n]` o `ArrayList` en Java).
- **Los índices van de `0` a `n-1`**: un error común es recorrer hasta `n` inclusive.
- **Usar tipos lo suficientemente grandes** (`long long` en C++, enteros de precisión arbitraria en Python, `long` en Java) cuando la suma de los valores puede superar el rango de `int`.
- **Leer rápido**: en C++ conviene usar `ios::sync_with_stdio(false); cin.tie(nullptr);` cuando hay muchos datos.

## Ejercicios sugeridos

1. Leer `n` números y mostrar su suma.
2. Leer `n` números y mostrar el máximo y el mínimo.
3. Leer `n` números y mostrarlos en orden inverso.
4. Leer `n` números, ordenarlos y mostrarlos.
5. Leer `n` números y contar cuántos son pares.
