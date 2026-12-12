#include <iostream>
#include <vector>
using namespace std;

int main(){
    int ncasos;
    long long a;
    cin >> ncasos;

    //o enunciado basicamente pergunta o maior primo divisivel por A
    //primeiro, encontrando os primos, usando o crivo de erastotenes
    //so precisamos dos primos ate 10^6, pois sqrt(10^12) = 10^6
    int limite = 1000000;

    //para cada índice i, ehprimo[i] = 1, se i é primo e ehprimo[i] = 0 se não
    //todos inicializados com 1;
    vector<int> ehprimo(limite + 1, 1);
    int nprimos = 0; //numero de primos menores que limite

    ehprimo[0] = 0;
    ehprimo[1] = 0;

    //marcando os não primos
    for (long long j = 2; (j * j) < limite + 1; j++){
        if (ehprimo[j]){
            for (long long k = j * j; k < limite + 1; k += j){
                ehprimo[k] = 0;
            }
        }
    }

    //concatenando todos os primos em um vetor só
    vector<int> primos;
    for(int j = 0; j < limite + 1; j++){
        if (ehprimo[j] == 1){
            primos.push_back(j);
            nprimos++;
        }
    }

    for (int i = 0; i < ncasos; i++){
        cin >> a;

        //agora vamos descobrir qual o maior primo que divide a
        long long maior = 0; //maior primo que divide a atual

        for (int i = 0; i < nprimos; i++){
            long long p = primos[i];
            if (p * p > a){
                break;
            }
            if (a % p == 0){
                maior = p;
                while (a % p == 0){
                    a = a / p;
                }
            }
        }

        //se sobrou algo maior que 1, esse resto é primo e é o maior fator
        if (a > 1){
            maior = a;
        }

        cout << maior << "\n";
    }
}