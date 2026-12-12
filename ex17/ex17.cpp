#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

long long produto_vetorial(pair<int, int> &o, pair<int, int> &a, pair<int, int> &b);

int main(){
    int ncasos, n;
    cin >> ncasos;

    for (int i = 0; i < ncasos; i++){
        cin >> n;

        vector<pair<int, int>> pontos(n); //cada ponto é um par (x, y)
        for (int j = 0; j < n; j++){
            cin >> pontos[j].first >> pontos[j].second;
        }

        //ordenando por x e em caso de empate por y
        sort(pontos.begin(), pontos.end());

        //tirando os pontos repetidos
        pontos.erase(unique(pontos.begin(), pontos.end()), pontos.end());
        int m = pontos.size(); //número de pontos distintos

        //vetor que guarda o fecho em sentido anti-horário
        vector<pair<int, int>> fecho(2 * m);
        int k = 0; //quantidade de pontos no fecho

        //se só existe um ponto distinto, ele mesmo é o fecho
        if (m == 1){
            fecho[0] = pontos[0];
            k = 1;
        }
        else{
            //parte de baixo do fecho, da esquerda pra direita
            for (int j = 0; j < m; j++){
                while (k >= 2 && produto_vetorial(fecho[k - 2], fecho[k - 1], pontos[j]) <= 0){
                    k--;
                }
                fecho[k] = pontos[j];
                k++;
            }

            //parte de cima do fecho, da direita pra esquerda
            int limite = k + 1; //não deixa remover os pontos da parte de baixo
            for (int j = m - 2; j >= 0; j--){
                while (k >= limite && produto_vetorial(fecho[k - 2], fecho[k - 1], pontos[j]) <= 0){
                    k--;
                }
                fecho[k] = pontos[j];
                k++;
            }

            k--; //o último ponto é igual ao primeiro, então descartamos ele
        }

        cout << "Caso " << i + 1 << ":" << endl;
        cout << "Tamanho do fecho: " << k << endl;
        cout << "Estrelas: ";
        for (int j = 0; j < k; j++){
            if (j != k - 1){
                cout << "(" << fecho[j].first << "," << fecho[j].second << "),";
            }
            else{
                cout << "(" << fecho[j].first << "," << fecho[j].second << ")" << endl;
            }
        }
        if (i != ncasos -1) cout << endl;
    }
}

//produto vetorial de (o -> a) e (o -> b)
//maior que 0 = curva anti-horária, igual a 0 = colineares, menor que 0 = curva horária
long long produto_vetorial(pair<int, int> &o, pair<int, int> &a, pair<int, int> &b){
    long long ax = a.first - o.first;
    long long ay = a.second - o.second;
    long long bx = b.first - o.first;
    long long by = b.second - o.second;

    return ax * by - ay * bx;
}