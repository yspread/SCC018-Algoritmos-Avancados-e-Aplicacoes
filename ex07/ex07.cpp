#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int main(){
    int ncasos, n, m;
    int p, s; // preço e satisfação de cada item
    int limite, melhor;
    cin >> ncasos;

    for (int i = 0; i < ncasos; i++){
        cin >> n >> m;

        //o maior valor que podemos gastar é m + 200 (caso a promoção seja ativada)
        limite = m + 200;

        //dp[j] = satisfação máxima gastando exatamente j reais (-1 se for impossível gastar j)
        vector<int> dp(limite + 1, -1);
        dp[0] = 0;

        for (int j = 0; j < n; j++){
            cin >> p >> s;
            //mochila 0/1: percorre de trás pra frente para usar cada item no máximo 1 vez
            for (int k = limite; k >= p; k--){
                if (dp[k - p] != -1){
                    dp[k] = max(dp[k], dp[k - p] + s);
                }
            }
        }

        melhor = 0;
        //gastos até m sempre são permitidos
        for (int k = 0; k <= m; k++){
            melhor = max(melhor, dp[k]);
        }
        //gastos acima de 2000 ativam o crédito de 200, então podem chegar até m + 200
        for (int k = 2001; k <= limite; k++){
            melhor = max(melhor, dp[k]);
        }

        cout << melhor << endl;
    }
}