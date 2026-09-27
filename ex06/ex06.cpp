#include <iostream>
#include <algorithm>
#include <utility>
using namespace std;

int main(){
    int ncasos;
    int p, c;// numero de aventureiros e de clientes respectivamente
    int preco_atual, nirritados, min_nirritados ;
    cin >> ncasos;
    
    for (int i = 0; i < ncasos; i++){
        cin >> p >> c;
        int precos_aventureiros[p], precos_clientes[c];
        pair<int, char> precos[p + c]; //cada par guarda <preço, classe da pessoa>

        for (int j = 0; j < p; j++){
            cin >> precos_aventureiros[j];
        }
        for (int j = 0; j < c; j++){
            cin >> precos_clientes[j];
        }

        //juntando os arrays em 1 só
        for (int j = 0; j < p; j++){
            precos[j].first = precos_aventureiros[j];
            precos[j].second = 'a'; //indica que aquele preço foi indicado por um aventureiro
        } 
        for (int j = 0; j < c; j++){
            precos[p + j].first = precos_clientes[j];
            precos[p + j].second = 'c'; //indica que aquele preço foi indicado por um cliente
        }
        sort(precos, precos + p + c);

        //inicialmente, o numero de irritados é o numero de aventureiros
        //vamos começar iterando pelo inicio do vetor ordenado e vendo se aumentando o valor, como muda a quantidade de irritados
        nirritados = p;
        min_nirritados = nirritados;
        preco_atual = 0;

        for(int j = 0; j < p + c; j++){
            if (precos[j].second == 'a'){
                nirritados -= 1;
            }
            else{
                nirritados += 1;
            }
            if (nirritados < min_nirritados){
                min_nirritados = nirritados;
                preco_atual = precos[j].first;
            }
        }

        cout << preco_atual << " " << min_nirritados << endl;
    }
}