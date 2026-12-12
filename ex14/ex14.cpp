#include <iostream>
#include <vector>
using namespace std;

int dfs(int linha, int coluna, vector<vector<int>> &matriz, vector<vector<int>> &visited, int n, int m);

int main(){
    int n, m;
    cin >> n >> m;
    int lulasencontradas = 0, lulasnojogo = 0;

    vector<vector<int>> matrizadj(n, vector<int>(m)); //nosso grafo, representado por uma matriz, em que cada célula é um vértice
    vector<vector<int>> visitado(n, vector<int>(m, 0)); //marca cada vertice como visitado, todos nao visitados inicialmente
    char casaatual; //vai armazenando a casa q eu vou lendo

    //montando a matriz
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            cin >> casaatual;
            if (casaatual == 'L'){ //se a lula nao tiver sido atingida ainda, a aresta é marcada com peso 2
                matrizadj[i][j] = 2;
            }
            else if(casaatual == 'X'){ //caso a lula tenha morrido, a aresta é marcada como 1
                matrizadj[i][j] = 1; 
            }
            else{ //caso não haja nada na casa, vale 0
                matrizadj[i][j] = 0;
            }
        }
    }

    //agora fazendo dfs para encontrar as lulas
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            if (matrizadj[i][j] > 0 && !visitado[i][j]){
                if(dfs(i, j, matrizadj, visitado, n, m)){
                    lulasnojogo++;
                }
                else lulasencontradas++;
            }
        }
    }

    cout << lulasencontradas << " " << lulasnojogo << endl;

}

//dfs normal, mas retorna 1 se alguma célula da lula valer 'L' e 0 caso não
int dfs(int linha, int coluna, vector<vector<int>> &matriz, vector<vector<int>> &visited, int n, int m) {
    visited[linha][coluna] = 1;
    int lulaescondida;
    if (matriz[linha][coluna] == 2){
        lulaescondida = 1;
    }
    else lulaescondida = 0;

    //vetores de deslocamento nos eixos
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    
    for (int i = 0; i < 4; i++){
        int novalinha = linha + dx[i];
        int novacoluna = coluna + dy[i];

        if (novalinha >= 0 && novalinha < n && novacoluna >= 0 && novacoluna < m) { //ve se ta nos extremos da matriz ainda
            if (!visited[novalinha][novacoluna] && matriz[novalinha][novacoluna] != 0) {
                lulaescondida |= dfs(novalinha, novacoluna, matriz, visited, n, m);
            }
        }
    }
    return lulaescondida;
}