#include <iostream>
#include <algorithm>
using namespace std;

int main(){
    int ncasos, tam_prancha, nprisioneiros;
    int dist_prox = 0; //distancia máxima entre um prisioneiro e a borda da prancha mais próxima dele
    int dist_longe = 0; //distancia máxima entre um prisioneiro e a borda da prancha mais longe dele
    cin >> ncasos;

    for (int i = 0; i < ncasos; i++){
        cin >> tam_prancha >> nprisioneiros;
        dist_prox = 0;
        dist_longe = 0;
        int posicoes[nprisioneiros];
        for (int j = 0; j < nprisioneiros; j++){
            cin >> posicoes[j];
            //dist_max = tempo mínimo
            //considera a distancia máxima entre o prisioneiro e qualquer uma das bordas
            dist_prox = max(dist_prox, min(tam_prancha - posicoes[j], posicoes[j]));
            //dist_longe = tempo máximo
            dist_longe = max(dist_longe, max(tam_prancha - posicoes[j], posicoes[j]));
        }
        cout << dist_prox  << " " << dist_longe << endl;
    }
}