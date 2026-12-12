#include <iostream>
#include <vector>
using namespace std;

int busca(vector<int> &primos, vector<int> &ehprimo, vector<int> &escolhidos, int idx, int ultimo, int restante, int k);

int main(){
    int ncasos, n;
    cin >> ncasos;
    for (int i = 0; i < ncasos; i++){
        cin >> n;

        //primeiro, encontrando os primos, usando o crivo de erastotenes
        //para cada índice i, ehprimo[i] = 1, se i é primo e ehprimo[i] = 0 se não
        vector<int> ehprimo(n + 1, 1);
        ehprimo[0] = 0;
        ehprimo[1] = 0;

        //marcando os não primos
        for (int j = 2; (j * j) < n + 1; j++){
            if (ehprimo[j]){
                for (int k = j * j; k < n + 1; k += j){
                    ehprimo[k] = 0;
                }
            }
        }

        //concatenando todos os primos em um vetor só
        vector<int> primos;
        for (int j = 0; j < n + 1; j++){
            if (ehprimo[j] == 1){
                primos.push_back(j);
            }
        }

        //tentando com 1 primo, depois 2 e assim por diante
        //a primeira quantidade que funcionar é a menor possível
        //como a busca testa os primos do menor pro maior, já sai com a menor primeira parcela
        vector<int> escolhidos;
        for (int k = 1; k <= n; k++){
            escolhidos.clear();
            if (busca(primos, ehprimo, escolhidos, 0, 0, n, k) == 1){
                break;
            }
        }

        for (int j = 0; j < (int)escolhidos.size(); j++){
            cout << escolhidos[j];
        }
        cout << endl;
    }
}

//tenta formar a soma restante com exatamente k primos crescentes, todos maiores que ultimo
//retorna 1 se conseguiu (sequência fica em escolhidos) e 0 se não
int busca(vector<int> &primos, vector<int> &ehprimo, vector<int> &escolhidos, int idx, int ultimo, int restante, int k){
    //falta só um primo, então ele precisa ser o próprio restante
    if (k == 1){
        if (restante > ultimo && ehprimo[restante] == 1){
            escolhidos.push_back(restante);
            return 1;
        }
        return 0;
    }

    for (int j = idx; j < (int)primos.size(); j++){
        int p = primos[j];

        //k primos crescentes começando em p somam mais que p * k
        //se não cabe os próximos também não 
        if (p * k >= restante){
            break;
        }

        escolhidos.push_back(p);
        if (busca(primos, ehprimo, escolhidos, j + 1, p, restante - p, k - 1) == 1){
            return 1;
        }
        escolhidos.pop_back(); //não deu certo com p, desfaz e tenta o próximo
    }
    return 0;
}