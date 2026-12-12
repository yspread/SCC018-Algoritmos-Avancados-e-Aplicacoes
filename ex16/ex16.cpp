#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int main(){
    int ncasos, n, p; //n = numero de anilhas, p = peso desejado
    cin >> ncasos;
    for (int k = 0; k < ncasos; k++){
        cin >> n >> p;
        vector<int> pesosanilhas(n);
        for (int j = 0; j < n; j++){
            cin >> pesosanilhas[j];
        }

        vector<int> dp(2 * p + 1, 0); //vamos testar se conseguimos alcançar cada peso, o maior peso possível é 2p. vale 1 se o valor é atingivel
        dp[0] = 1;
        
        //descobrindo quais pesos sao atingiveis
        for (auto i : pesosanilhas){
            for (int j = 2 * p; j >= i; j--){
                if(dp[j - i]){ //se o peso j - i é alcançavel, podemos alcançar j adicionando i 
                    dp[j] = 1;
                }
            }
        }

        int resposta = 0;
        //escolhendo o peso resposta
        for (int i = 0; i <= p; i++){
            if (dp[p + i]){
                resposta = p + i;
                break;
            }
            else if(dp[p - i]){
                resposta = p - i;
                break;
            }
        }

        cout << resposta << endl;
    }
}