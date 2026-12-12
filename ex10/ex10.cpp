#include <iostream>
#include <map>
#include <algorithm>
#include <string>
#include <vector>
#include <utility>
#include <queue>

using namespace std;

vector<int> topo_sort(vector<vector<int>> &adj, int n);

int main(){
    int n; //numero de bebidas
    cin >> n;
    string bebidas[n];
    map<string, int> bebidasemordemalfa; //associa a cada bebida um inteiro, que vai ser usado para montar o grafo (as bebidas estarão em ordem alfabética);
    for (int i = 0; i < n; i++){
        cin >> bebidas[i];
    }
    sort(bebidas, bebidas + n); //ordenando o vetor de bebidas
    for (int i = 0; i < n; i++){ //mapeando cada bebida pra um inteiro
        bebidasemordemalfa[bebidas[i]] = i;
    }

    //lista de adjacencias que vai representar nosso grafo
    //no grafo direcionado, os elementos do vetor serão as bebidas de menor teor alcoolico, e os elementos de cada vector são as de maior
    vector<vector<int>> listaadj(n);

    int m; //numero de pares de bebida informado, em ordem crescente de teor alcoólico
    cin >> m;
    string bebidamenor, bebidamaior;

    for (int i = 0; i < m; i++){
        cin >> bebidamenor >> bebidamaior;
        listaadj[bebidasemordemalfa.at(bebidamenor)].push_back(bebidasemordemalfa.at(bebidamaior)); //armazeno no grafo so os numeros mapeados
    }

    vector<int> bebidasordenadas = topo_sort(listaadj, n); //resultado da ordem nas quais as bebidas devem ser tomadas
    int qtdbebidas = bebidasordenadas.size();

    for (int i = 0; i < qtdbebidas; i++){
        if (i != qtdbebidas - 1){
            cout << bebidas[bebidasordenadas[i]] << " ";
        }
        else{
            cout << bebidas[bebidasordenadas[i]] << "." << endl;
        }
    }
}

//algoritmo de kahn para o toposort
vector<int> topo_sort(vector<vector<int>> &adj, int n) {
    vector<int> grau(n); //armazena o grau de cada vertice

    for(int i = 0; i < n; i++){
        for (auto j : adj[i]){
            grau[j]++;
        }
    }

    priority_queue<int, vector<int>, greater<int>> q; //fila pra armazenar os vertices de grau 0
    vector<int> resultado; //vai guardar o vetor ordenado

    for (int i = 0; i < n; i++){
        if (grau[i] == 0){
            q.push(i); //adicionando já os vertices de grau 0 na fila
        }
    }

    while(!q.empty()){
        int no = q.top();
        q.pop();
        resultado.push_back(no); //se ele tem vértice 0, pode ser adicionado ao resultado final

        for(auto i : adj[no]){ //diminuimos o grau dos nós adjacentes ao que foi inserido na fila
            grau[i]--;
            
            if(grau[i] == 0){ //se grau fica 0, não vem mais ninguem antes dele na ordem, então pode ser adicionado na fila
                q.push(i);
            }
        }
    }    
    return resultado;
}