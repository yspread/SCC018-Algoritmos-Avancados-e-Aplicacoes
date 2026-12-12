#include <iostream>
using namespace std;

int main(){
    int ncasos, nvagoes;
    cin >> ncasos;
    
    
    for (int i = 0; i < ncasos; i++){
        cin >> nvagoes;
        
        int vagoes[nvagoes]; //vetor contendo os pesos dos vagões na ordem de chegada
        for (int j = 0; j < nvagoes; j++){
            cin >> vagoes[j];
        }

        //cada um desses vetores, pra cada indice (vagão) k, vai guardar o tamanho da maior locomotiva, começando em k,
        //em ordem crescente (basicamente, o que pode ser adicionado ao fim) e em ordem descrescente (adicionados no começo)
        int dp_crescente[nvagoes];
        int dp_decrescente[nvagoes];
        int tamanhomax = 0;
        
        //primeiro calculo dos tamanhos descrescentes e crescentes
        for (int j = nvagoes - 1; j >= 0; j--){
            //casos base, se começarmos montando a locomotiva a partir do ultimo vagão, ela certamente terá tamanho 1
            dp_crescente[j] = 1;
            dp_decrescente[j] = 1;
            for (int k = j + 1; k < nvagoes; k++){ //aqui procuramos a maior locomotiva que possa ser usada no estado atual, sem precisar recalcular
                if (vagoes[j] < vagoes[k]){
                    dp_crescente[j] = max(dp_crescente[k] + 1, dp_crescente[j]);
                }
                if (vagoes[j] > vagoes[k]){
                    dp_decrescente[j] = max(dp_decrescente[k] + 1, dp_decrescente[j]);
                }
            }
            tamanhomax = max(tamanhomax, dp_crescente[j] + dp_decrescente[j] - 1);
        }
        cout << tamanhomax << endl;
    }
}