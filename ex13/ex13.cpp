#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

int indice(char caractere);
int comparar(int a, int b, int frequencia[], int primeiraaparicao[]);
void ordenar(vector<int> &caracteres, int frequencia[], int primeiraaparicao[]);

int main(){
    int ncasos;
    cin >> ncasos;

    for (int i = 0; i < ncasos; i++){
        string referencia, mensagem;

        cin >> referencia; //pula linhas em branco e le a referencia
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); //passa para a linha seguinte
        getline(cin, mensagem); //le a mensagem cifrada

        int frequenciareferencia[36] = {}; //guarda quantas vezes cada caractere aparece na referencia
        int frequenciamensagem[36] = {}; //guarda quantas vezes cada caractere aparece na mensagem cifrada
        int primeiraaparicaoreferencia[36]; //guarda a posicao da primeira aparicao de cada caractere na referencia
        int primeiraaparicaomensagem[36]; //guarda a posicao da primeira aparicao de cada caractere na mensagem cifrada

        int temsubstituicao[36] = {}; //indica com 1 ou 0 se existe uma substituicao para cada caractere cifrado
        char substituicao[36]; //guarda o caractere original correspondente a cada caractere cifrado

        //inicialmente, nenhum caractere apareceu
        for (int j = 0; j < 36; j++){
            primeiraaparicaoreferencia[j] = referencia.size() + 1;
            primeiraaparicaomensagem[j] = mensagem.size() + 1;
        }

        //conta a frequencia dos caracteres da referencia
        for (int j = 0; j < referencia.size(); j++){
            int caractere = indice(referencia[j]);

            frequenciareferencia[caractere]++;
            if (primeiraaparicaoreferencia[caractere] == referencia.size() + 1){
                primeiraaparicaoreferencia[caractere] = j;
            }
        }

        //conta a frequencia dos caracteres da mensagem cifrada
        //simbolos e espacos nao participam da contagem
        for (int j = 0; j < mensagem.size(); j++){
            if ((mensagem[j] >= 'a' && mensagem[j] <= 'z') ||
                (mensagem[j] >= '0' && mensagem[j] <= '9')){
                int caractere = indice(mensagem[j]);

                frequenciamensagem[caractere]++;
                if (primeiraaparicaomensagem[caractere] == mensagem.size() + 1){
                    primeiraaparicaomensagem[caractere] = j;
                }
            }
        }

        vector<int> caracteresreferencia; //guarda os indices dos caracteres que aparecem na referencia
        vector<int> caracteresmensagem; //guarda os indices dos caracteres que aparecem na mensagem cifrada

        //guarda apenas os caracteres que apareceram em cada texto
        for (int j = 0; j < 36; j++){
            if (frequenciareferencia[j] > 0){
                caracteresreferencia.push_back(j);
            }
            if (frequenciamensagem[j] > 0){
                caracteresmensagem.push_back(j);
            }
        }

        //ordena pela frequencia decrescente
        //em caso de empate, usa a ordem da primeira aparicao
        ordenar(caracteresreferencia, frequenciareferencia, primeiraaparicaoreferencia);
        ordenar(caracteresmensagem, frequenciamensagem, primeiraaparicaomensagem);

        //relaciona os caracteres que ocupam a mesma posicao nas listas ordenadas
        int quantidade = min(caracteresreferencia.size(), caracteresmensagem.size());
        for (int j = 0; j < quantidade; j++){
            int caracterecifrado = caracteresmensagem[j];
            int caractereoriginal = caracteresreferencia[j];

            if (caractereoriginal < 26){
                substituicao[caracterecifrado] = 'a' + caractereoriginal;
            }
            else{
                substituicao[caracterecifrado] = '0' + caractereoriginal - 26;
            }
            temsubstituicao[caracterecifrado] = 1;
        }

        //substitui somente letras e digitos, mantendo simbolos e espacos
        for (int j = 0; j < mensagem.size(); j++){
            if ((mensagem[j] >= 'a' && mensagem[j] <= 'z') ||
                (mensagem[j] >= '0' && mensagem[j] <= '9')){
                int caractere = indice(mensagem[j]);

                if (temsubstituicao[caractere] == 1){
                    mensagem[j] = substituicao[caractere];
                }
            }
        }

        cout << mensagem << endl << endl;
    }
}

//transforma cada letra ou digito em um indice de 0 a 35
int indice(char caractere){
    if (caractere >= 'a' && caractere <= 'z'){
        return caractere - 'a';
    }
    return caractere - '0' + 26;
}

//verifica se o caractere a deve aparecer antes do caractere b
int comparar(int a, int b, int frequencia[], int primeiraaparicao[]){
    //o caractere com maior frequencia aparece primeiro
    if (frequencia[a] != frequencia[b]){
        return frequencia[a] > frequencia[b];
    }

    //se as frequencias forem iguais, aparece primeiro o que surgiu antes no texto
    return primeiraaparicao[a] < primeiraaparicao[b];
}

//ordena os caracteres por frequencia e ordem de primeira aparicao
void ordenar(vector<int> &caracteres, int frequencia[], int primeiraaparicao[]){
    //comeca pelo segundo elemento, pois o primeiro ja forma uma lista ordenada
    for (int i = 1; i < caracteres.size(); i++){
        int atual = caracteres[i]; //caractere que sera colocado na posicao correta
        int j = i - 1;

        //desloca para a direita os caracteres que devem vir depois do atual
        while (j >= 0 && comparar(atual, caracteres[j], frequencia, primeiraaparicao)){
            caracteres[j + 1] = caracteres[j];
            j--;
        }

        //coloca o caractere atual no espaco que ficou livre
        caracteres[j + 1] = atual;
    }
}