#include <iostream>
#include <algorithm>
using namespace std;

int main(){
    int n;
    cin >> n;
    int notas_terreno[n][n];
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            cin >> notas_terreno[i][j];
        }
    }
    int dp[n] = {0}, soma_colunas[n], resp = notas_terreno[0][0];
    
    //itero pelas fatias de COLUNAS
    for (int i = 0; i < n; i++){
        //reiniciando o vetor de soma colunas
        for (int j = 0; j < n; j++){
            soma_colunas[j] = 0;
        }

        for (int j = i; j < n; j++){
            for (int k = 0; k < n; k++){
                soma_colunas[k] += notas_terreno[j][k];
                if (k == 0){
                    //para evitar acessos indevidos de memória
                    dp[k] = soma_colunas[k];
                }
                else{
                    dp[k] = max(soma_colunas[k], dp[k - 1] + soma_colunas[k]);
                }
                resp = max(resp, dp[k]);
            }
        }
    }
    cout << resp;
}