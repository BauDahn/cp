#include <bits/stdc++.h>
using namespace std;

// QUE ES ESTA MIERDA DE PROBLEMA. llevo fácil 10 minutos leyendo el puto enunciado de mierda SIN ENTENDER QUE CHOTA ES EL PUTISIMO INPUT BOGDAN
/*
NO DICE NI CUANDO TERMINA UN CASO DE PRUEBA DE MIERDA
CÓMO SÉ CUANDO TERMINA UN PUTO CASO DE PRUEBA BOGDAN!!!!!!!!!!!!!??????????????????
NUNCA MÁS HAGAS UN PUTO PROBLEMA
QUÉ ES ESTA MIERDA?????????
putísima mierda de problema
MUY MALO: UN 0 DE PROBLEMA
*/
typedef long long ll;

bool estable(ll a, ll b, ll c, ll d) {
    return (a * b) == (c * d);
}

bool flag = false;

ll suma() {
    ll a, b, c, d;
    cin >> a >> b >> c >> d;
    if (a == 0) {
        // acumulador += b * suma(0);
        a = suma();
    } 
    if (c == 0) {
        c = suma();
    }
    if (!(estable(a, b, c, d))) {
        flag = true;
    }
    return a + c;
}

void solve() {
    ll a, b, c, d;
    cin >> a >> b >> c >> d;
    flag = false;
    //cout << "Primeros números: " << a << " " << b << " " << c << " " << d << endl; // Esto está correcto.
    ll left = a * b, right = c * d;
    if (a == 0) {
        // hay un subarbol por la izquierda y tengo que agarrar su entrada de re mierda. Te odio bogdan
        left = b * suma();
    }
    if (c == 0) {
        right = d * suma();
    }
    //cout << "La izquierda es: " << left << "\nLa derecha es: " << right << endl;
    if ((left == right) && !(flag)) {
        cout << "INVOCAR\n";
    } else {
        cout << "EXPLOSION\n";
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int c;
    cin >> c;
    while (c--) {
        solve();
    }

    return 0;
}