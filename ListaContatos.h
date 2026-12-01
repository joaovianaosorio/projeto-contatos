#ifndef LISTACONTATOS_H
#define LISTACONTATOS_H

// Estrutura de dados do contato (carga de dados do contato)
typedef struct contato {
    int codigo;
    char nome[100];
    char firma[100];
    char dp[50];
    char tel[20];
    char cll[20];
    char email[100];
} CONTATO;

// Tipo opaco que representa a lista dinâmica
typedef struct elemento* LISTA;

// Funções de gerenciamento da ista
LISTA* criaLista();
void liberaLista(LISTA* li);

// Funções de manipulação de dados do ctt
int insereListaOrdenada(LISTA* li, CONTATO ctt);
int removeLista(LISTA* li, int codigo);
int editaLista(LISTA* li, CONTATO ctt);

// Funções de busca e exibição
int buscaListaCodigo(LISTA* li, int codigo, CONTATO *ctt);
void buscaListaNome(LISTA* li, const char* nome);
void exibeListaTotal(LISTA* li);

// Funções de arqivo ( ou seja, gravação e recuperação binária)
int carregaDadosArquivo(LISTA* li, const char* nomeArquivo);
int salvaDadosArquivo(LISTA* li, const char* nomeArquivo);

#endif
