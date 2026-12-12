#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, m, s1, s2, s3, s4, s5, e, f;
    int ponta1, ponta2; //variaveis temporárias para leitura de 2 locais que serão conectados 
    int inf = 1e9; //representa "nunca chega"
    
    cin >> n >> m; //quantidade de locais e quantidade de caminhos conectando 2 locais
    cin >> s1 >> s2 >> s3 >> s4 >> s5; //localização das saídas
    cin >> e; //localização inicial do eric
    cin >> f; //quantidade de focos de incendio simultaneos
    
    vector<int> grafo[n + 1]; //grafo, representado como lista de adjacencias (n+1 pq os locais vão de 1 a n)

    queue<int> filadevizinhos; //vai armazenar os vizinhos durante cada bfs
    
    int saidas[5] = {s1, s2, s3, s4, s5};
    int temposeric[5], temposfogo[5]; //posicao i = tempo ate a saida i
    vector<int> dist(n + 1); //distancia de cada local ate a origem da bfs atual

    int posicao_focos[f];
    for (int i = 0; i < f; i++){ //posicao inicial de cada foco de incendio
        cin >> posicao_focos[i];
    }
    for (int i = 0; i < m; i++){ //le as m conexoes, uma por linha
        cin >> ponta1 >> ponta2;//aqui eu boto o grafo, isso aqui vai ler as arestas basicamente
        grafo[ponta1].push_back(ponta2); //adiciono ponta2 na lista de adjacencia de ponta 1
        grafo[ponta2].push_back(ponta1); //adiciono ponta1 na lista de adjacencia de ponta 2 (bidirecional)
    }
    
    //bfs do eric
    fill(dist.begin(), dist.end(), inf); //ninguem foi visitado ainda
    dist[e] = 0;
    filadevizinhos.push(e);
    while (!filadevizinhos.empty()){
        int atual = filadevizinhos.front();
        filadevizinhos.pop();
        for (int vizinho : grafo[atual]){
            if (dist[vizinho] == inf){ //se ainda nao visitei esse vizinho
                dist[vizinho] = dist[atual] + 1;
                filadevizinhos.push(vizinho);
            }
        }
    }
    for (int i = 0; i < 5; i++){
        temposeric[i] = dist[saidas[i]]; //guardo o tempo do eric ate cada saida
    }
    
    //bfs de cada foco de incendio
    for (int i = 0; i < 5; i++){
        temposfogo[i] = inf; //comeca como se o fogo nunca chegasse
    }
    for (int k = 0; k < f; k++){
        fill(dist.begin(), dist.end(), inf);
        dist[posicao_focos[k]] = 0;
        filadevizinhos.push(posicao_focos[k]);
        while (!filadevizinhos.empty()){
            int atual = filadevizinhos.front();
            filadevizinhos.pop();
            for (int vizinho : grafo[atual]){
                if (dist[vizinho] == inf){ //se ainda nao visitei esse vizinho
                    dist[vizinho] = dist[atual] + 1;
                    filadevizinhos.push(vizinho);
                }
            }
        }
        for (int i = 0; i < 5; i++){
            temposfogo[i] = min(temposfogo[i], dist[saidas[i]]); //menor tempo de qualquer foco ate cada saida
        }
    }
    
    //resultado final
    int melhor = inf;
    for (int i = 0; i < 5; i++){
        if (temposeric[i] < temposfogo[i]){ //eric tem que chegar estritamente antes do fogo
            melhor = min(melhor, temposeric[i]);
        }
    }
    
    if (melhor == inf) cout << "NAO\n";
    else cout << "SIM " << melhor << "\n";
    
    return 0;
}