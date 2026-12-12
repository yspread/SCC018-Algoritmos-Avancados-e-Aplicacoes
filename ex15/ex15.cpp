#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int busca_binaria(vector<int> &v, int alvo);

int main(){
    int ncasos, n, m;
    cin >> ncasos;

    for (int i = 0; i < ncasos; i++){
        cin >> n >> m;
        vector<int> tamanhostintas(n);
        int tamanhonecessario, tintadesperdicada = 0;

        for (int j = 0; j < n; j++){
            cin >> tamanhostintas[j];
        }

        sort(tamanhostintas.begin(), tamanhostintas.end());

        for (int j = 0; j < m; j++){
            cin >> tamanhonecessario;

            tintadesperdicada += busca_binaria(tamanhostintas, tamanhonecessario) - tamanhonecessario;
        }

        cout << tintadesperdicada << endl;
    }
}

int busca_binaria(vector<int> &v, int alvo) {
    int esq = 0;
    int dir = v.size() - 1;
    int meio, melhorlata = -1;

    while (esq <= dir) {
        meio = esq + (dir - esq) / 2;
        if (v[meio] >= alvo) {
            melhorlata = v[meio];
            dir = meio - 1;
        } else if (v[meio] < alvo) {
            esq = meio + 1; // Descarta a metade esquerda
        }
    }

    return melhorlata;
}