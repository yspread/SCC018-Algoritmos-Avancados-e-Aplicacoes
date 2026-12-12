#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <limits>
using namespace std;

void dfs(int u, vector<vector<int>> &adj, vector<int> &visited, vector<int> &ordem);
void dfs_inv(int u, vector<vector<int>> &adj_inv, vector<int> &visited);

int main(){
    int p = -1, t = -1;
    
    while (cin >> p >> t && (p != 0 || t != 0)){
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string nomes[p];
        string v1, v2;
        map<string, int> indices; //mapeia cada string em um numero

        for(int i = 0; i < p; i++){
            getline(cin, nomes[i]);
            indices[nomes[i]] = i;
        }
        
        vector<vector<int>> listaadj(p); //grafo, vai guardar os indices, pra atividade nao importa os nomes, só as relações
        vector<vector<int>> listaadjinv(p); //grafo invertido para achar as componentes fortemente conexas
        vector<int> visitado(p, 0); //inicializando todos como não visitados
        vector<int> ordem; //guarda a ordem de termino da primeira dfs
        int grupos = 0; //conta quantos grupos vão existir no laboratório
        
        for(int i = 0; i < t; i++){
            //leitura das relações de confiança
            getline(cin, v1);
            getline(cin, v2);
            
            int a = indices.at(v1);
            int b = indices.at(v2);

            //arestas add no grafo e no grafo invertido
            listaadj[a].push_back(b);
            listaadjinv[b].push_back(a);
        }

        //primeira dfs para preencher a ordem de termino
        for (int i = 0; i < p; i++){
            if (!visitado[i]){
                dfs(i, listaadj, visitado, ordem);
            }
        }

        //resetando o vetor visitado para a segunda dfs
        for (int i = 0; i < p; i++){
            visitado[i] = 0;
        }

        //segunda dfs no grafo invertido, do ultimo que terminou para o primeiro
        for (int i = p - 1; i >= 0; i--){
            int u = ordem[i];
            if (!visitado[u]){
                dfs_inv(u, listaadjinv, visitado);
                grupos++;
            }
        }

        cout << grupos << endl;
    }
}

void dfs(int u, vector<vector<int>> &adj, vector<int> &visited, vector<int> &ordem) {
    visited[u] = 1;

    for (int v : adj[u]) {
        if (!visited[v]){
            dfs(v, adj, visited, ordem);
        }
    }

    ordem.push_back(u);
}

void dfs_inv(int u, vector<vector<int>> &adj_inv, vector<int> &visited) {
    visited[u] = 1;

    for (int v : adj_inv[u]) {
        if (!visited[v]){
            dfs_inv(v, adj_inv, visited);
        }
    }
}