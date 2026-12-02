// Interactor autónomo (sin testlib).
// Uso: ./interactor <archivo_test> <seed> < salida_solucion > entrada_solucion
//
// Archivo de test: "n k" y luego los n elementos.
// El interactor simula el proceso por su cuenta, así sabe exactamente cuándo
// la solución debe dejar de consultar y dar la respuesta final (sin ambigüedad
// entre "consulta m" y "respuesta de un solo número").
//
// Estrategia de la máquina (determinista según seed y m):
//   r = 1 + hash(seed, paso, m) % m
//   l = 1 + hash(...)        % r
// Códigos de salida: 0 = OK, 1 = Wrong Answer, 2 = error de protocolo.
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

static ull mix(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

[[noreturn]] static void fail(const string& msg, int code) {
    cerr << msg << '\n';
    exit(code);
}

int main(int argc, char** argv) {
    if (argc < 3) fail("uso: interactor <test> <seed>", 2);
    ifstream in(argv[1]);
    ull seed = stoull(argv[2]);

    int n;
    ll k;
    in >> n >> k;
    vector<ll> a(n);
    for (auto& x : a) in >> x;

    // Le paso el test a la solución
    cout << n << ' ' << k << '\n';
    for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    cout.flush();

    // Simulación propia
    priority_queue<ll> pq(a.begin(), a.end());
    ll suma = accumulate(a.begin(), a.end(), 0LL);
    vector<ll> pref{0};
    bool resuelto = suma < k;
    int paso = 0;

    while (!resuelto && pq.size() >= 3) {
        ll x = pq.top(); pq.pop();
        ll y = pq.top(); pq.pop();
        ll z = pq.top(); pq.pop();
        ll curr = x + y + z;
        suma -= curr;
        pref.push_back(pref.back() + curr);
        paso++;

        int m = (int)pref.size() - 1;
        ll mq;
        if (!(cin >> mq)) fail("la solución cerró la entrada antes de consultar", 2);
        if (mq != m) fail("consulta inválida: esperaba m=" + to_string(m) + " y llegó " + to_string(mq), 1);

        ull h1 = mix(seed * 1000003ULL + (ull)paso * 7919ULL + (ull)m);
        ull h2 = mix(h1);
        int r = 1 + (int)(h1 % (ull)m);
        int l = 1 + (int)(h2 % (ull)r);
        cout << l << ' ' << r << '\n';
        cout.flush();

        ll nuevo = pref[r] - pref[l - 1];
        pq.push(nuevo);
        suma += nuevo;
        if (suma < k) resuelto = true;
    }

    // Respuesta esperada
    string esperada;
    if (resuelto) {
        vector<ll> v;
        while (!pq.empty()) { v.push_back(pq.top()); pq.pop(); }
        reverse(v.begin(), v.end());
        for (size_t i = 0; i < v.size(); i++) {
            if (i) esperada += ' ';
            esperada += to_string(v[i]);
        }
    } else {
        esperada = "IMPOSSIBLE";
    }

    // Leo la respuesta de la solución como tokens (ignora espacios/saltos de más)
    string obtenida, tok;
    int cnt = 0;
    while (cin >> tok) {
        if (cnt++) obtenida += ' ';
        obtenida += tok;
    }

    if (obtenida != esperada) {
        cerr << "WA\nesperada: " << esperada << "\nobtenida: " << obtenida << '\n';
        return 1;
    }
    cerr << "OK (" << paso << " consultas) -> " << esperada << "\n";
    return 0;
}
