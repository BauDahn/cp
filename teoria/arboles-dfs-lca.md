# Árboles en Programación Competitiva: Representación, DFS, Diámetro y LCA

Un **árbol** es un grafo no dirigido, conexo y acíclico de $n$ nodos y $n - 1$ aristas. En programación competitiva aparece constantemente porque garantiza dos propiedades muy cómodas:
1. Entre cualquier par de nodos $(u, v)$ existe un **único camino simple**.
2. Si fijamos cualquier nodo como **raíz** (*root*), cada nodo distinto de la raíz tiene un **único padre** y el grafo queda organizado jerárquicamente en subárboles sin ciclos.

---

## 1. Representación de árboles

### Idea

En programación competitiva casi siempre conviene usar **lista de adyacencia** (`vector<vector<int>> adj(n + 1)`), indexando los nodos de `1` a `n` (como vienen en casi todos los enunciados de CSES y Codeforces).

Dependiendo del problema, la entrada viene en uno de dos formatos:
1. **Lista de $n - 1$ aristas no dirigidas** $(u, v)$: agregamos `v` a `adj[u]` y `u` a `adj[v]`. Como el enunciado no suele imponer una raíz, elegimos una arbitraria (por ejemplo, `root = 1`).
2. **Lista de padres** (árbol ya enraizado en `1`): para cada $i \in \{2, \dots, n\}$ nos dan `p[i]`. Aquí podemos guardar solo aristas dirigidas padre $\to$ hijo (`adj[p].push_back(i)`), o bien no dirigidas si luego necesitamos movernos en ambos sentidos.

Al **enraizar** el árbol en `root` mediante un recorrido (DFS o BFS), obtenemos dos arreglos fundamentales:
- `parent[u]`: padre de `u` en el árbol enraizado (`parent[root] = 0` como centinela, o `root` según convenga).
- `depth[u]`: distancia en número de aristas desde `root` hasta `u` (`depth[root] = 0`).

### Complejidad

- **Tiempo:** $O(n)$ para leer las $n - 1$ aristas y $O(n)$ para calcular `parent` y `depth` con DFS/BFS.
- **Espacio:** $O(n)$ (exactamente $2(n - 1)$ enteros entre todas las listas de adyacencia más los arreglos de tamaño $n + 1$).

> **Nota sobre memoria:** Evitá la matriz de adyacencia $n \times n$: para $n = 2 \cdot 10^5$ requeriría ~160 GB de RAM.

### Código C++

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Lista de adyacencia 1-indexada (nodos 1..n)
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int root = 1;
    vector<int> parent(n + 1, 0);
    vector<int> depth(n + 1, 0);

    // Enraizamos el árbol con un BFS simple (también sirve DFS)
    queue<int> q;
    q.push(root);
    parent[root] = 0;
    depth[root] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (v == parent[u]) continue; // No volver hacia el padre
            parent[v] = u;
            depth[v] = depth[u] + 1;
            q.push(v);
        }
    }

    for (int u = 1; u <= n; u++) {
        cout << "Nodo " << u << ": parent=" << parent[u]
             << ", depth=" << depth[u] << '\n';
    }
    return 0;
}
```

### Ejemplo pequeño trazado a mano

Tomemos este árbol de $n = 8$ nodos con aristas `(1,2), (1,3), (2,4), (2,5), (4,6), (4,7), (7,8)` y enraicémoslo en `root = 1`:

```text
        1           (depth = 0)
       / \
      2   3         (depth = 1)
     / \
    4   5           (depth = 2)
   / \
  6   7             (depth = 3)
       \
        8           (depth = 4)
```

Listas de adyacencia (en orden de lectura):
- `adj[1] = [2, 3]`
- `adj[2] = [1, 4, 5]`
- `adj[3] = [1]`
- `adj[4] = [2, 6, 7]`
- `adj[5] = [2]`
- `adj[6] = [4]`
- `adj[7] = [4, 8]`
- `adj[8] = [7]`

Resultado tras enraizar en `1`:

| Nodo `u` | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `parent[u]` | 0 | 1 | 1 | 2 | 2 | 4 | 4 | 7 |
| `depth[u]` | 0 | 1 | 1 | 2 | 2 | 3 | 3 | 4 |

---

## 2. DFS en árbol

### Idea

En un grafo general, un DFS necesita un arreglo `vis[u]` para no entrar en ciclos. En un árbol **no hay ciclos**, así que la única forma de volver a un nodo ya visitado es regresar por la arista de la que vinimos (hacia el padre `p`). Por eso basta pasar `p` como parámetro:

```cpp
for (int v : adj[u]) {
    if (v == p) continue;
    ...
}
```

En una sola pasada DFS podemos calcular simultáneamente:

1. **Profundidades (`depth[u]`):** se propagan **de arriba hacia abajo** (*pre-orden*): antes de bajar a un hijo `v`, hacemos `depth[v] = depth[u] + 1`.
2. **Tamaño de subárboles (`sz[u]`):** se acumula **de abajo hacia arriba** (*post-orden*): inicialmente `sz[u] = 1` (el propio nodo `u`), y al volver de cada hijo `v` sumamos `sz[u] += sz[v]`.
3. **Orden de entrada/salida (Euler tour `tin`/`tout`):** mantenemos un contador global `timer` que se incrementa al entrar a cada nodo:
   - Al entrar a `u`: `tin[u] = ++timer`.
   - Al terminar de visitar todos los hijos de `u`: `tout[u] = timer` (sin incrementar el reloj; también existe la variante de incrementar en ambos momentos, pero incrementar solo al entrar tiene una ventaja enorme).

#### ¿Por qué sirve `tin` / `tout`?

Con `tin[u] = ++timer` y `tout[u] = timer`:
- **Propiedad de subárbol:** todos los nodos del subárbol de `u` reciben sus tiempos `tin` de forma **contigua** en el intervalo `[tin[u], tout[u]]`. Es decir:
  $$\text{sz}[u] = \text{tout}[u] - \text{tin}[u] + 1$$
- **Test de ancestría en $O(1)$:** `u` es ancestro de `v` si y solo si:
  ```cpp
  tin[u] <= tin[v] && tout[v] <= tout[u]
  ```
- **Aplanado del árbol (*tree flattening*):** si guardamos `flat[tin[u]] = u`, cualquier consulta o actualización sobre el subárbol de `u` se convierte en una consulta/actualización sobre el rango contiguo `[tin[u], tout[u]]` de un arreglo lineal (ideal para Fenwick Tree o Segment Tree).

#### Cuidado con la recursión profunda (Stack Overflow) y versión iterativa

Si el árbol es una cadena degenerada de $n = 2 \cdot 10^5$ o $10^6$ nodos (`1 - 2 - 3 - ... - n`), un DFS recursivo alcanza profundidad de llamadas $n$.
- En **Codeforces** (Linux, donde el límite de pila coincide con el límite de memoria, normalmente 256 MB) suele entrar, aunque en funciones con muchas variables locales puede dar *Memory Limit Exceeded* o *Stack Overflow* cerca de $n = 10^6$.
- En **Windows**, jueces locales antiguos, **AtCoder** (en ciertos entornos) o problemas con $n \ge 5 \cdot 10^5$, el límite por defecto de pila puede ser de 8 MB o 64 MB y provocar un **RE / SIGSEGV** inmediato.

La solución segura es escribir un **DFS iterativo con pila explícita** en el *heap* (`vector`). Si solo necesitás `depth` y `parent`, alcanza con una pila simple. Si también necesitás **post-orden** (`sz[u]` y `tout[u]`), guardás en cada frame de la pila el índice del próximo hijo a explorar `(u, p, idx)`: cuando `idx == adj[u].size()`, significa que ya terminaste con todos los hijos de `u` y podés ejecutar la lógica de salida (post-orden).

### Complejidad

- **Tiempo:** $O(n)$ (tanto la versión recursiva como la iterativa visitan cada nodo y cada arista una cantidad constante de veces).
- **Espacio:** $O(n)$ para los arreglos y la pila (en la versión recursiva es pila de llamadas; en la iterativa es memoria en el *heap*, segura ante cadenas largas).

### Código C++

#### Versión recursiva (limpia y estándar)

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(n + 1, 0), depth(n + 1, 0), sz(n + 1, 0);
    vector<int> tin(n + 1, 0), tout(n + 1, 0);
    int timer = 0;

    auto dfs = [&](auto& self, int u, int p) -> void {
        parent[u] = p;
        tin[u] = ++timer; // Entrada al nodo u
        sz[u] = 1;

        for (int v : adj[u]) {
            if (v == p) continue;
            depth[v] = depth[u] + 1;
            self(self, v, u);
            sz[u] += sz[v]; // Post-orden: acumulamos el tamaño del hijo
        }

        tout[u] = timer; // Salida del subárbol de u
    };

    dfs(dfs, 1, 0);
    return 0;
}
```

#### Versión iterativa (a prueba de Stack Overflow, mismo resultado exacto)

```cpp
struct Frame {
    int u, p, idx;
};

void dfs_iterativo(int root, const vector<vector<int>>& adj,
                   vector<int>& parent, vector<int>& depth,
                   vector<int>& sz, vector<int>& tin, vector<int>& tout) {
    int timer = 0;
    vector<Frame> st;
    st.reserve(adj.size());

    // Entrada inicial en la raíz
    parent[root] = 0;
    depth[root] = 0;
    tin[root] = ++timer;
    sz[root] = 1;
    st.push_back({root, 0, 0});

    while (!st.empty()) {
        Frame& cur = st.back();
        int u = cur.u;

        if (cur.idx < (int)adj[u].size()) {
            int v = adj[u][cur.idx++];
            if (v == cur.p) continue;

            // Pre-orden al descubrir al hijo v
            parent[v] = u;
            depth[v] = depth[u] + 1;
            tin[v] = ++timer;
            sz[v] = 1;
            st.push_back({v, u, 0});
        } else {
            // Post-orden al terminar todos los hijos de u
            tout[u] = timer;
            if (cur.p != 0) {
                sz[cur.p] += sz[u];
            }
            st.pop_back();
        }
    }
}
```

### Ejemplo pequeño trazado a mano

Usamos el mismo árbol de $n = 8$ nodos enraizado en `1` (con el orden de vecinos `adj[1]=[2,3]`, `adj[2]=[1,4,5]`, `adj[4]=[2,6,7]`, `adj[7]=[4,8]`):

```text
        1
       / \
      2   3
     / \
    4   5
   / \
  6   7
       \
        8
```

Traza paso a paso de la ejecución del DFS:

1. Entra `1` $\rightarrow$ `timer=1`, `tin[1]=1`. Baja al primer hijo `2`.
2. Entra `2` $\rightarrow$ `timer=2`, `tin[2]=2`. Baja a `4`.
3. Entra `4` $\rightarrow$ `timer=3`, `tin[4]=3`. Baja a `6`.
4. Entra `6` $\rightarrow$ `timer=4`, `tin[6]=4`. Sin hijos $\rightarrow$ `tout[6]=4`, `sz[6]=1`. Vuelve a `4`.
5. Desde `4` baja a `7` $\rightarrow$ `timer=5`, `tin[7]=5`. Baja a `8`.
6. Entra `8` $\rightarrow$ `timer=6`, `tin[8]=6`. Sin hijos $\rightarrow$ `tout[8]=6`, `sz[8]=1`. Vuelve a `7`.
7. Termina `7` $\rightarrow$ `tout[7]=6`, `sz[7] = 1 + sz[8] = 2`. Vuelve a `4`.
8. Termina `4` $\rightarrow$ `tout[4]=6`, `sz[4] = 1 + sz[6] + sz[7] = 4`. Vuelve a `2`.
9. Desde `2` baja a `5` $\rightarrow$ `timer=7`, `tin[5]=7`. Sin hijos $\rightarrow$ `tout[5]=7`, `sz[5]=1`. Vuelve a `2`.
10. Termina `2` $\rightarrow$ `tout[2]=7`, `sz[2] = 1 + sz[4] + sz[5] = 6`. Vuelve a `1`.
11. Desde `1` baja a `3` $\rightarrow$ `timer=8`, `tin[3]=8`. Sin hijos $\rightarrow$ `tout[3]=8`, `sz[3]=1`. Vuelve a `1`.
12. Termina `1` $\rightarrow$ `tout[1]=8`, `sz[1] = 1 + sz[2] + sz[3] = 8`.

Tabla final:

| Nodo `u` | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `depth[u]` | 0 | 1 | 1 | 2 | 2 | 3 | 3 | 4 |
| `sz[u]` | 8 | 6 | 1 | 4 | 1 | 1 | 2 | 1 |
| `tin[u]` | 1 | 2 | 8 | 3 | 7 | 4 | 5 | 6 |
| `tout[u]` | 8 | 7 | 8 | 6 | 7 | 4 | 6 | 6 |

Verificamos con la tabla:
- ¿Es `2` ancestro de `8`? `[tin[2], tout[2]] = [2, 7]` contiene a `[6, 6]` $\rightarrow$ **Sí**.
- ¿Es `4` ancestro de `5`? `[tin[4], tout[4]] = [3, 6]` **no** contiene a `[7, 7]` $\rightarrow$ **No**.
- Tamaño del subárbol de `4`: `tout[4] - tin[4] + 1 = 6 - 3 + 1 = 4`, coincide con `sz[4] = 4`.

---

## 3. Diámetro del árbol

El **diámetro** de un árbol es la longitud del **camino simple más largo** entre cualquier par de nodos (medido en cantidad de aristas, o suma de pesos si es ponderado).

> **Error clásico al empezar:** pensar que el diámetro es simplemente sumar las dos mayores profundidades desde la raíz `1`. Eso falla si el camino más largo está contenido dentro de un subárbol sin pasar por la raíz, o si los dos nodos más profundos comparten el mismo subárbol hijo de la raíz.

Hay dos técnicas estándar para calcularlo en tiempo lineal.

### Técnica 1: Doble BFS / DFS

#### Idea

1. Elegí un nodo cualquiera `s` (por ejemplo `s = 1`) y buscá con un BFS o DFS el nodo `A` más lejano a `s`.
2. Desde `A`, volvé a correr BFS o DFS y buscá el nodo `B` más lejano a `A`.
3. La distancia $\text{dist}(A, B)$ es el diámetro del árbol (y además te deja identificados los dos extremos `A` y `B`).

#### Demostración intuitiva

¿Por qué `A` (el nodo más lejano a un `s` arbitrario) tiene que ser necesariamente un extremo de algún diámetro?

Supongamos que un diámetro real va de $X$ a $Y$, con longitud $D = \text{dist}(X, Y)$. Queremos ver que el nodo `A` elegido por estar a máxima distancia de `s` cumple $\max_v \text{dist}(A, v) = D$. Hay dos casos posibles respecto a cómo se ubican `s` y `A` frente al camino $X \leftrightarrow Y$:

- **Caso 1: el camino $s \to A$ comparte algún nodo $w$ con el camino $X \leftrightarrow Y$.**  
  Como `A` es el más lejano desde `s`, su tramo desde $w$ no puede ser más corto que ninguno de los dos tramos de $w$ hacia $X$ o hacia $Y$:
  $$\text{dist}(s, w) + \text{dist}(w, A) \ge \text{dist}(s, w) + \text{dist}(w, Y) \implies \text{dist}(w, A) \ge \text{dist}(w, Y)$$
  Si reemplazamos el tramo $w \to Y$ por $w \to A$, obtenemos el camino $X \to w \to A$, cuya longitud es:
  $$\text{dist}(X, w) + \text{dist}(w, A) \ge \text{dist}(X, w) + \text{dist}(w, Y) = D$$
  Como $D$ es el máximo posible, $\text{dist}(X, A) = D$, así que `A` es extremo de un diámetro.

- **Caso 2: el camino $s \to A$ es disjunto del camino $X \leftrightarrow Y$.**  
  Por ser un árbol, existe un único camino "puente" que une un nodo $u \in (s \to A)$ con un nodo $w \in (X \leftrightarrow Y)$ (con distancia $L = \text{dist}(u, w) > 0$).  
  Como `A` fue elegido como el más lejano desde `s`, en particular está al menos tan lejos de `s` como $Y$:
  $$\text{dist}(s, u) + \text{dist}(u, A) \ge \text{dist}(s, u) + L + \text{dist}(w, Y) \implies \text{dist}(u, A) \ge L + \text{dist}(w, Y)$$
  Ahora mirá la distancia entre $X$ y $A$:
  $$\text{dist}(X, A) = \text{dist}(X, w) + L + \text{dist}(u, A) \ge \text{dist}(X, w) + 2L + \text{dist}(w, Y) > \text{dist}(X, Y) = D$$
  ¡Contradicción! Porque ningún camino puede medir más que el diámetro $D$. Luego el Caso 2 ni siquiera puede ocurrir: el camino $s \to A$ siempre toca a todo diámetro, y `A` siempre alcanza distancia $D$ en el segundo recorrido.

> **Restricción importante:** El doble BFS/DFS asume aristas de peso **no negativo** (en particular, peso $1$ en árboles sin pesos). Si hubiera aristas con peso negativo, el segundo paso puede fallar y hay que usar DP.

---

### Técnica 2: DP en árbol

#### Idea

Enraizamos el árbol en `1`. Todo camino simple tiene un único nodo más alto (su LCA). Si fijamos ese punto más alto `u`, el camino más largo que tiene a `u` como nodo superior se forma eligiendo:
- la rama más larga hacia abajo en un hijo de `u` (llamémosla `h1`), y
- la segunda rama más larga hacia abajo en otro hijo distinto de `u` (llamémosla `h2`).

Si `u` tiene 0 hijos, `h1 = h2 = 0`; si tiene 1 hijo, `h2 = 0` (el camino termina en `u`). Entonces:
- El mejor camino que pasa por `u` como punto más alto mide `h1 + h2`.
- Lo que `u` le devuelve a su padre es su altura máxima `h1`.
- El diámetro es `max(h1 + h2)` sobre todos los nodos `u`.

### Complejidad

- **Doble BFS/DFS:** Tiempo $O(n)$ (dos pasadas lineales), Espacio $O(n)$.
- **DP en árbol:** Tiempo $O(n)$ (un solo DFS), Espacio $O(n)$ (con las precauciones habituales de pila si es recursivo).

### Código C++

#### Método 1: Doble BFS

```cpp
#include <bits/stdc++.h>
using namespace std;

// Devuelve {nodo_mas_lejano, distancia_maxima} desde 'start'
pair<int, int> bfs_mas_lejano(int start, const vector<vector<int>>& adj) {
    int n = (int)adj.size() - 1;
    vector<int> dist(n + 1, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);
    int best = start;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (dist[u] > dist[best]) best = u;

        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return {best, dist[best]};
}

int diametro_doble_bfs(const vector<vector<int>>& adj) {
    auto [a, _] = bfs_mas_lejano(1, adj);
    auto [b, diam] = bfs_mas_lejano(a, adj);
    return diam;
}
```

#### Método 2: DP en árbol (un solo DFS)

```cpp
int diametro_dp(const vector<vector<int>>& adj) {
    int diam = 0;

    // Devuelve la altura máxima hacia abajo desde u (en aristas)
    auto dfs = [&](auto& self, int u, int p) -> int {
        int h1 = 0, h2 = 0; // Las dos mayores alturas entre los hijos de u

        for (int v : adj[u]) {
            if (v == p) continue;
            int h = self(self, v, u) + 1;
            if (h > h1) {
                h2 = h1;
                h1 = h;
            } else if (h > h2) {
                h2 = h;
            }
        }

        diam = max(diam, h1 + h2);
        return h1;
    };

    dfs(dfs, 1, 0);
    return diam;
}
```

### Ejemplo pequeño trazado a mano

Consideremos un árbol de $n = 9$ nodos enraizado en `1` donde **el diámetro NO pasa por la raíz `1`**:

```text
          1
         / \
        2   3
       / \
      4   5
     /     \
    6       8
   /         \
  7           9
```

Aristas: `(1,2), (1,3), (2,4), (2,5), (4,6), (6,7), (5,8), (8,9)`.

#### Traza con Doble BFS
1. **BFS 1 desde `1`:**
   - `dist[1]=0`
   - `dist[2]=1, dist[3]=1`
   - `dist[4]=2, dist[5]=2`
   - `dist[6]=3, dist[8]=3`
   - `dist[7]=4, dist[9]=4`
   - Nodo más lejano elegido (primero alcanzado con distancia 4): `A = 7`.
2. **BFS 2 desde `7`:**
   - `7(0) -> 6(1) -> 4(2) -> 2(3) -> 1(4), 5(4) -> 3(5), 8(5) -> 9(6)`
   - Máxima distancia alcanzada: en `B = 9`, con `dist = 6`.
   - **Diámetro = 6** (camino `7 - 6 - 4 - 2 - 5 - 8 - 9`).

#### Traza con DP en árbol (bottom-up desde las hojas)
- Hojas `7, 9, 3`: `h1 = 0, h2 = 0`, candidato `0`. Devuelven `0`.
- `6`: único hijo `7` $\rightarrow$ `h = 0 + 1 = 1` $\rightarrow$ `h1=1, h2=0`, candidato `1`. Devuelve `1`.
- `4`: único hijo `6` $\rightarrow$ `h = 1 + 1 = 2` $\rightarrow$ `h1=2, h2=0`, candidato `2`. Devuelve `2`.
- `8`: único hijo `9` $\rightarrow$ `h = 0 + 1 = 1` $\rightarrow$ `h1=1, h2=0`, candidato `1`. Devuelve `1`.
- `5`: único hijo `8` $\rightarrow$ `h = 1 + 1 = 2` $\rightarrow$ `h1=2, h2=0`, candidato `2`. Devuelve `2`.
- `2`: hijos `4` (`h = 2+1 = 3`) y `5` (`h = 2+1 = 3`) $\rightarrow$ `h1=3, h2=3`, candidato `h1 + h2 = 6` (**nuevo máximo**). Devuelve `3`.
- `1`: hijos `2` (`h = 3+1 = 4`) y `3` (`h = 0+1 = 1`) $\rightarrow$ `h1=4, h2=1`, candidato `4 + 1 = 5`. Devuelve `4`.
- Máximo global: **`diam = 6`**.

---

## 4. LCA con Binary Lifting

El **Ancestro Común Más Bajo** (*Lowest Common Ancestor*, $\text{LCA}(u, v)$) en un árbol enraizado es el nodo más profundo que es ancestro tanto de $u$ como de $v$ (recordando que todo nodo es ancestro de sí mismo).

### Idea y tabla `up[k][v]`

Para no subir paso a paso desde `u` y `v` (que sería $O(n)$ por consulta), precalculamos **saltos de potencias de 2**:

$$\text{up}[k][v] = \text{ancestro a distancia } 2^k \text{ del nodo } v$$

- Caso base ($k = 0$, salto $2^0 = 1$): `up[0][v] = parent[v]`.
  - **Convención cómoda para la raíz:** ponemos `up[0][root] = root`. Así, cualquier salto que "pase" de la raíz se queda estacionado en `root` sin salir de rango ni necesitar casos especiales con `0` o `-1` dentro de la tabla.
- Transición ($k \ge 1$): subir $2^k$ pasos equivale a subir $2^{k-1}$ pasos y luego otros $2^{k-1}$ pasos:
  $$\text{up}[k][v] = \text{up}[k - 1][\text{up}[k - 1][v]]$$

¿Cuántas filas `LOG` hacen falta? Si $n \le 2 \cdot 10^5$, como $2^{18} = 262144 > 2 \cdot 10^5$, necesitamos potencias hasta $k = 18$, es decir `LOG = 19` o `20` (en general, `LOG = __lg(n) + 1` para ajustarse exacto al `n` actual).

> **Orden de índices `up[k][v]` vs `up[v][k]`:** usar `up[k][v]` (primero la potencia `k`, luego el nodo `v`) hace que el bucle de preprocesado `for (v = 1..n)` lea y escriba memoria contigua en caché, haciéndolo más rápido en la práctica.

#### Consultas soportadas en $O(\log n)$

1. **$k$-ésimo ancestro de $v$:**
   - Primero verificamos si $k > \text{depth}[v]$; en ese caso no existe (devolvemos `-1` o `0`).
   - Si existe, descomponemos $k$ en binario: por cada bit $i$ encendido en $k$, saltamos `v = up[i][v]`.

2. **LCA de $(u, v)$:**
   - **Paso 1 (igualar profundidades):** si `depth[u] < depth[v]`, intercambiamos `u` y `v`. Calculamos `diff = depth[u] - depth[v]` y subimos `u` exactamente `diff` pasos usando sus bits encendidos.
   - **Paso 2 (chequear si uno era ancestro del otro):** si ahora `u == v`, ese nodo ya es el LCA; lo devolvemos.
   - **Paso 3 (subir juntos hasta quedar justo debajo del LCA):** recorremos `k` de `LOG - 1` hasta `0`. Si `up[k][u] != up[k][v]`, saltamos ambos (`u = up[k][u]`, `v = up[k][v]`). Al terminar el bucle, ambos están en hijos distintos del LCA, así que devolvemos `up[0][u]`.

3. **Distancia entre dos nodos con LCA:**
   Como el único camino entre $u$ y $v$ sube de $u$ hasta $c = \text{LCA}(u, v)$ y luego baja hasta $v$:
   $$\text{dist}(u, v) = \text{depth}[u] + \text{depth}[v] - 2 \cdot \text{depth}[\text{LCA}(u, v)]$$
   Si las aristas tienen pesos $w$, simplemente reemplazás `depth[x]` por `dist_root[x]` (la suma de pesos desde la raíz hasta `x`).

### Complejidad

- **Preprocesado:** Tiempo $O(n \log n)$ (DFS en $O(n)$ + doble bucle para llenar `up`), Espacio $O(n \log n)$.
- **$k$-ésimo ancestro:** Tiempo $O(\log n)$ por consulta.
- **LCA / Distancia entre nodos:** Tiempo $O(\log n)$ por consulta.

### Código C++

```cpp
#include <bits/stdc++.h>
using namespace std;

struct BinaryLifting {
    int n, LOG;
    vector<int> depth;
    vector<vector<int>> up;

    BinaryLifting(int root, const vector<vector<int>>& adj) {
        n = (int)adj.size() - 1;
        LOG = __lg(max(1, n)) + 1;
        depth.assign(n + 1, 0);
        up.assign(LOG, vector<int>(n + 1, root));

        // DFS iterativo para evitar stack overflow en cadenas largas
        vector<pair<int, int>> st;
        st.reserve(n);
        st.push_back({root, root});
        depth[root] = 0;
        up[0][root] = root;

        while (!st.empty()) {
            auto [u, p] = st.back();
            st.pop_back();
            for (int v : adj[u]) {
                if (v == p) continue;
                depth[v] = depth[u] + 1;
                up[0][v] = u;
                st.push_back({v, u});
            }
        }

        // Llenado de la tabla en O(n log n)
        for (int k = 1; k < LOG; k++) {
            for (int v = 1; v <= n; v++) {
                up[k][v] = up[k - 1][up[k - 1][v]];
            }
        }
    }

    int kth_ancestor(int v, int k) const {
        if (k > depth[v]) return -1; // No existe ancestro a distancia k
        for (int i = 0; i < LOG; i++) {
            if (k & (1 << i)) {
                v = up[i][v];
            }
        }
        return v;
    }

    int lca(int u, int v) const {
        if (depth[u] < depth[v]) swap(u, v);

        // 1. Subir u hasta la profundidad de v
        int diff = depth[u] - depth[v];
        for (int k = 0; k < LOG; k++) {
            if (diff & (1 << k)) {
                u = up[k][u];
            }
        }

        // 2. Si coincidieron, v era ancestro de u
        if (u == v) return u;

        // 3. Subir juntos buscando el salto más grande donde todavía difieran
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }

        // Ahora u y v son hijos directos del LCA
        return up[0][u];
    }

    int dist(int u, int v) const {
        int c = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[c];
    }
};
```

### Ejemplo pequeño trazado a mano

Volvamos al árbol de $n = 8$ enraizado en `1` (`LOG = __lg(8) + 1 = 4`, así que `k` va de `0` a `3`):

```text
        1           depth=0
       / \
      2   3         depth=1
     / \
    4   5           depth=2
   / \
  6   7             depth=3
       \
        8           depth=4
```

#### Tabla `up[k][v]`

| `k` (salto $2^k$) | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `k = 0` ($+1$) | 1 | 1 | 1 | 2 | 2 | 4 | 4 | 7 |
| `k = 1` ($+2$) | 1 | 1 | 1 | 1 | 1 | 2 | 2 | 4 |
| `k = 2` ($+4$) | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| `k = 3` ($+8$) | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |

Ejemplo de cálculo de `up[1][8]`: `up[0][up[0][8]] = up[0][7] = 4`.

#### Consultas trazadas paso a paso

1. **`kth_ancestor(8, 3)`:**
   - `depth[8] = 4 >= 3` (válido).
   - $3 = (11)_2 = 2^1 + 2^0$.
   - Bit `i = 0` encendido: `v = up[0][8] = 7`.
   - Bit `i = 1` encendido: `v = up[1][7] = 2`.
   - Resultado: **`2`**.

2. **`lca(8, 5)` y `dist(8, 5)`:**
   - `depth[8] = 4`, `depth[5] = 2`. `diff = 2 = 2^1`.
   - Subimos `u = 8` en $2^1$ pasos: `u = up[1][8] = 4`. Ahora `u = 4, v = 5` (ambos a `depth = 2`).
   - `u != v`. Recorremos `k` desde `3` hasta `0`:
     - `k = 3`: `up[3][4] = 1 == up[3][5] = 1` $\rightarrow$ no salta.
     - `k = 2`: `up[2][4] = 1 == up[2][5] = 1` $\rightarrow$ no salta.
     - `k = 1`: `up[1][4] = 1 == up[1][5] = 1` $\rightarrow$ no salta.
     - `k = 0`: `up[0][4] = 2 == up[0][5] = 2` $\rightarrow$ no salta.
   - Devolvemos `up[0][4] = 2`. Así, **`lca(8, 5) = 2`**.
   - Distancia: `dist(8, 5) = depth[8] + depth[5] - 2 * depth[2] = 4 + 2 - 2 * 1 = 4`.

3. **`lca(8, 3)` y `dist(8, 3)`:**
   - `depth[8] = 4`, `depth[3] = 1`. `diff = 3 = 2^1 + 2^0`.
   - Subimos `u = 8`: con `k = 0` pasa a `7`; con `k = 1` pasa a `up[1][7] = 2`. Ahora `u = 2, v = 3` (`depth = 1`).
   - `u != v`. Para `k = 3, 2, 1, 0`, `up[k][2] == up[k][3] == 1` $\rightarrow$ no salta.
   - Devolvemos `up[0][2] = 1`. **`lca(8, 3) = 1`**.
   - Distancia: `dist(8, 3) = 4 + 1 - 2 * 0 = 5`.

---

## 5. Errores típicos y trucos

### Errores típicos

1. **Olvidar `if (v == p) continue;` en el DFS:** produce recursión infinita entre dos vecinos adyacentes y termina en *Runtime Error* (SIGSEGV).
2. **`LOG` demasiado chico en Binary Lifting:** usar `LOG = 17` para $n = 2 \cdot 10^5$ falla silenciosamente porque $2^{17} = 131072 < 200000$. Usá siempre `__lg(n) + 1` (o `20` si $n \le 5 \cdot 10^5$).
3. **TLE en problemas con múltiples casos de prueba (`t` test cases):** si tenés un arreglo global `int up[20][200005]` y lo reiniciás entero en cada test cuando $\sum n \le 2 \cdot 10^5$ y $t = 10^4$, hacés $t \cdot 20 \cdot 2 \cdot 10^5$ operaciones y da TLE. Creá la tabla dimensionada exactamente al `n` y `LOG` del test actual.
4. **No inicializar `up[0][root] = root` (o dejarlo en `0`) y luego encadenar saltos:** si `up[0][root] = 0` y no guardás nada en la fila `0`, `up[1][root]` puede quedar bien solo porque `up[k][0] = 0`, pero en la comparación `up[k][u] != up[k][v]` puede haber confusión si `0` se mezcla con nodos reales o si hacés `k`-ésimo ancestro sin chequear `k > depth[v]`.
5. **Stack overflow en árboles tipo línea:** en jueces con pila limitada (o cuando el DFS lleva muchas variables locales / estructuras en el stack frame), usá la versión iterativa para $n \ge 10^5$.
6. **Overflow de `int` en árboles ponderados o sumas de distancias:** con $n = 2 \cdot 10^5$ y pesos de hasta $10^9$, las distancias desde la raíz (`dist_root`) superan ampliamente $2^{31} - 1$. Usá `long long` siempre que haya pesos o sumas sobre subárboles/caminos.
7. **Confundir longitud en aristas vs cantidad de nodos en el diámetro:** el diámetro suele pedirse en **cantidad de aristas** (un árbol de $n = 1$ tiene diámetro `0`, un árbol de $n = 2$ tiene diámetro `1`), pero leé bien el enunciado por si pide nodos.
8. **Usar doble BFS cuando hay aristas de peso negativo:** la demostración del doble BFS se rompe si hay pesos negativos; en ese caso usá DP en árbol.

### Trucos útiles

- **¿Necesitás solo saber si `u` es ancestro de `v`? No armes Binary Lifting:** con `tin[u] <= tin[v] && tout[v] <= tout[u]` lo respondés en $O(1)$ de tiempo y $O(n)$ de memoria.
- **LCA con `tin`/`tout` (sin `depth` en el paso de subir):** si ya calculaste `tin` y `tout`, podés escribir `is_anc(u, v)` y hacer el LCA más corto:
  1. Si `is_anc(u, v)` devolvés `u`; si `is_anc(v, u)` devolvés `v`.
  2. Desde `k = LOG - 1` hasta `0`, si `!is_anc(up[k][u], v)`, hacés `u = up[k][u]`.
  3. Devolvés `up[0][u]`.
  (Solo recordá que acá `up[0][root] = root` es clave para que `is_anc(root, v)` siempre dé `true`.)
- **Arreglo de diferencias en caminos (*path difference array*):** para sumar $+1$ en todas las aristas (o nodos) de múltiples caminos $(u, v)$ y consultar el total al final en $O(n + q \log n)$:
  - En nodos: `diff[u]++`, `diff[v]++`, `diff[lca]--`, y si `parent[lca] != 0`, `diff[parent[lca]]--`.
  - En aristas (guardando el valor de cada arista en su nodo hijo): `diff[u]++`, `diff[v]++`, `diff[lca] -= 2`.
  - Luego un único DFS post-orden acumula `diff[u] += diff[hijo]`.
- **Propiedad de oro del diámetro:** la distancia máxima desde **cualquier** nodo `u` del árbol siempre se alcanza en al menos uno de los dos extremos `A` o `B` del diámetro:
  $$\max_{v} \text{dist}(u, v) = \max(\text{dist}(u, A), \text{dist}(u, B))$$
- **LCA en $O(1)$ por consulta:** si algún problema tiene $q \sim 10^6$ consultas, podés guardar el Euler tour de longitud $2n - 1$ (registrando `u` al entrar y al volver de cada hijo) y reducir el LCA a un RMQ (mínima profundidad en el rango `[first[u], first[v]]`) resuelto con una *Sparse Table* en $O(n \log n)$ de preprocesado y $O(1)$ por consulta.

---

## 6. Relación con CSES Tree Algorithms (pistas)

A continuación tenés pistas concretas para conectar la teoría con tres problemas clásicos de la sección *Tree Algorithms* de CSES (sin las soluciones completas, para que los pienses e implementes):

### 1. [Subordinates](https://cses.fi/problemset/task/1674)
- **Modelado:** la entrada te da el jefe directo de cada empleado $2 \dots n$, así que el árbol ya viene enraizado en el nodo `1`. Como nunca necesitás subir hacia el padre, alcanza con agregar aristas dirigidas `adj[p].push_back(i)`.
- **Pista:** un empleado `u` tiene como subordinados a todos los nodos de su subárbol **excepto a sí mismo**. Si calculás `sz[u]` con un DFS post-orden (Sección 2), ¿qué relación exacta hay entre la respuesta para `u` y `sz[u]`?

### 2. [Tree Diameter](https://cses.fi/problemset/task/1131)
- **Modelado:** te dan un árbol no dirigido de $n \le 2 \cdot 10^5$ nodos sin pesos y piden el máximo número de aristas entre dos nodos.
- **Pista:** tenés dos caminos directos de la Sección 3:
  1. Doble BFS/DFS empezando desde el nodo `1`.
  2. DP en árbol manteniendo las dos mayores profundidades hacia abajo en cada nodo.
- **Detalle a cuidar:** probá a mano qué pasa con $n = 1$ (la respuesta debe ser `0`) y verificá que estés midiendo aristas, no cantidad de vértices del camino.

### 3. [Company Queries II](https://cses.fi/problemset/task/1688)
- **Modelado:** te dan una jerarquía de empresa enraizada en `1` (con lista de padres para $2 \dots n$) y $q \le 2 \cdot 10^5$ consultas pidiendo el jefe común más bajo de dos empleados $a$ y $b$.
- **Pista:** el "jefe común más bajo" es literalmente la definición de $\text{LCA}(a, b)$. Como ya te dan el padre de cada nodo en la entrada, podés llenar `up[0][i] = p` directamente (con `up[0][1] = 1`), correr un único DFS desde `1` para obtener `depth[]` (o `tin[]`/`tout[]`), precomputar la tabla `up[k][v]` en $O(n \log n)$ y responder cada consulta con `lca(a, b)` de la Sección 4 en $O(\log n)$.

---

## 7. Problemas recomendados de Codeforces (tag `trees`)

Lista ordenada aproximadamente por dificultad creciente para practicar todo lo visto en este apunte:

| Código | Nombre | Rating aprox. | Técnica principal | Qué entrenás |
| :--- | :--- | :---: | :--- | :--- |
| [115A](https://codeforces.com/problemset/problem/115/A) | Party | 1000 | DFS / `depth` | Bosque de árboles enraizados; la respuesta depende de la profundidad máxima. |
| [913B](https://codeforces.com/problemset/problem/913/B) | Christmas Spruce | 1200 | Representación padre-hijo | Distinguir hojas de nodos internos y contar hijos directos que son hojas. |
| [1829F](https://codeforces.com/problemset/problem/1829/F) | Forever Winter | 1300 | Grados / estructura | Analizar niveles del árbol a partir de las hojas o del centro sin complicarse. |
| [580C](https://codeforces.com/problemset/problem/580/C) | Kefa and Park | 1500 | DFS en árbol | Llevar estado acumulado (gatos consecutivos) de arriba hacia abajo y podar al llegar a hojas. |
| [1006E](https://codeforces.com/problemset/problem/1006/E) | Military Problem | 1600 | Euler tour (`tin`/`tout`), `sz` | Aplanar el árbol en el orden de DFS y responder el $k$-ésimo nodo de un subárbol en $O(1)$. |
| [161D](https://codeforces.com/problemset/problem/161/D) | Distance in Tree | 1700 | DP en árbol | Contar pares de nodos a distancia exacta $k$ combinando subárboles en el LCA. |
| [1805D](https://codeforces.com/problemset/problem/1805/D) | A Wide, Wide Graph | 1800 | Diámetro del árbol | Usar la propiedad de que la distancia máxima desde cualquier nodo va hacia uno de los extremos del diámetro. |
| [1328E](https://codeforces.com/problemset/problem/1328/E) | Tree Queries | 1900 | `tin`/`tout` + `parent` | Verificar en $O(1)$ si un conjunto de nodos queda a distancia $\le 1$ de un mismo camino raíz-hoja usando ancestría. |
| [191C](https://codeforces.com/problemset/problem/191/C) | Fools and Roads | 1900 | LCA + *difference array* | Acumular visitas sobre caminos $(u, v)$ en $O(\log n)$ por consulta y reconstruir pesos de aristas en $O(n)$. |
| [1304E](https://codeforces.com/problemset/problem/1304/E) | 1-Trees and Queries | 2000 | LCA + distancia + paridad | Calcular distancias tras agregar una arista extra y analizar paridad de ciclos simples. |
| [519E](https://codeforces.com/problemset/problem/519/E) | A and B and Lecture Rooms | 2100 | LCA + $k$-ésimo ancestro + `sz` | Encontrar el punto medio de un camino en árbol combinando distancia con LCA, saltos binarios y tamaños de subárbol. |
