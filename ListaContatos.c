#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ListaContatos.h"

// Estrutura de nó da ista dinâmica duplamente ligada
struct elemento {
    struct elemento *ant;
    CONTATO dados;
    struct elemento *prox;
};
typedef struct elemento ELEM;

// Função padrão de validação de memória
void abortaPrograma() {
    printf("Erro: Falha na alocacao de memoria ou ponteiro invalido!\n");
    system("pause");
    exit(1);
}

LISTA* criaLista() {
    LISTA* li = (LISTA*) malloc(sizeof(LISTA));
    if(li != NULL)
        *li = NULL;
    return li;
}

void liberaLista(LISTA* li) {
    if(li != NULL) {
        ELEM* no;
        while((*li) != NULL) {
            no = *li;
            *li = (*li)->prox;
            free(no);
        }
        free(li);
    }
}

int insereListaOrdenada(LISTA* li, CONTATO ctt) {
    if(li == NULL) abortaPrograma();

    // Tenta criar o novo nó dinamicamente
    ELEM* no = (ELEM*) malloc(sizeof(ELEM));
    if(no == NULL) return 0;
    no->dados = ctt;

    // Se a lista estiver vazia, insere no início
    if((*li) == NULL) {
        no->prox = NULL;
        no->ant = NULL;
        *li = no;
        return 1;
    }

    // Busca a posição correta guardando o nó anterior
    ELEM *atual = *li;
    ELEM *anterior = NULL;

    while(atual != NULL && atual->dados.codigo < ctt.codigo) {
        anterior = atual;
        atual = atual->prox;
    }

    // Verifica se já existe um contato com o mesmo código/ID
    if(atual != NULL && atual->dados.codigo == ctt.codigo) {
        free(no);
        return 0; // Código duplicado
    }

    // Inserção no início da lista (quando o primeiro código já é maior)
    if(anterior == NULL) {
        no->ant = NULL;
        no->prox = *li;
        (*li)->ant = no;
        *li = no;
    } else {
        // Inserção no meio ou no fim
        no->prox = atual;
        no->ant = anterior;
        anterior->prox = no;
        if(atual != NULL) {
            atual->ant = no;
        }
    }
    return 1;
}

int removeLista(LISTA* li, int codigo) {
    if(li == NULL) abortaPrograma();
    if((*li) == NULL) return 0; // Lista está vazia

    ELEM *no = *li;
    while(no != NULL && no->dados.codigo != codigo) {
        no = no->prox;
    }
    if(no == NULL) return 0; // Não encontrou, então retornou 0

    // Arruma as setas da lista pra poder apagar o nó
    if(no->ant == NULL) {
        *li = no->prox; // Remove do início
    } else {
        no->ant->prox = no->prox; // Remove do meio ou fim
    }

    if(no->prox != NULL) {
        no->prox->ant = no->ant;
    }

    free(no);
    return 1;
}

int editaLista(LISTA* li, CONTATO ctt) {
    if(li == NULL) abortaPrograma();
    ELEM *no = *li;

    while(no != NULL && no->dados.codigo != ctt.codigo) {
        no = no->prox;
    }
    if(no == NULL) return 0; // Não encontrou, por isso retornou 0

    // Atualiza os dados, mantendo o código e os ponteiros sem nenhum alteração
    no->dados = ctt;
    return 1;
}

int buscaListaCodigo(LISTA* li, int codigo, CONTATO *ctt) {
    if(li == NULL) abortaPrograma();
    ELEM *no = *li;

    while(no != NULL && no->dados.codigo != codigo) {
        no = no->prox;
    }
    if(no == NULL) return 0; // Não encontrou, por isso retornou 0

    *ctt = no->dados;
    return 1;
}

void exibeListaTotal(LISTA* li) {
    if(li == NULL) abortaPrograma();
    if((*li) == NULL) {
        printf("A lista de contatos esta vazia.\n");
        return;
    }

    ELEM *no = *li;
    while(no != NULL) {
        printf("----------------------------------------\n");
        printf("Codigo: %d | Nome: %s\n", no->dados.codigo, no->dados.nome);
        printf("Empresa: %s | Depto: %s\n", no->dados.firma, no->dados.dp);
        printf("Tel: %s | Cel: %s\n", no->dados.tel, no->dados.cll);
        printf("E-mail: %s\n", no->dados.email);
        no = no->prox;
    }
    printf("----------------------------------------\n");
}

void buscaListaNome(LISTA* li, const char* nome) {
    if(li == NULL) abortaPrograma();
    ELEM *no = *li;
    int encontrou = 0;

    while(no != NULL) {
        // A busca como Case Sensitive porque é uma regra do projeto
        if(strcmp(no->dados.nome, nome) == 0) {
            printf("----------------------------------------\n");
            printf("Codigo: %d | Nome: %s\n", no->dados.codigo, no->dados.nome);
            printf("Empresa: %s | Depto: %s\n", no->dados.firma, no->dados.dp);
            printf("Tel: %s | Cel: %s\n", no->dados.tel, no->dados.cll);
            printf("E-mail: %s\n", no->dados.email);
            encontrou = 1;
        }
        no = no->prox;
    }
    if(!encontrou) {
        printf("Nenhum contato com o nome '%s' foi encontrado.\n", nome);
    }
}

// Caso houver uma persistência binária, recupera apenas a carga de dados (struct contato)
int carregaDadosArquivo(LISTA* li, const char* nomeArquivo) {
    if(li == NULL) abortaPrograma();
    FILE *arquivo = fopen(nomeArquivo, "rb");
    if(arquivo == NULL) return 0; // Arquivo não existe ainda

    CONTATO ctt;
    // Lê enquanto conseguir ler o tamanho de um contato completo
    while(fread(&ctt, sizeof(CONTATO), 1, arquivo) == 1) {
        insereListaOrdenada(li, ctt);
    }

    fclose(arquivo);
    return 1;
}

// Caso houver uma persistência binária - salva apenas a carga de dados (struct)
int salvaDadosArquivo(LISTA* li, const char* nomeArquivo) {
    if(li == NULL) abortaPrograma();
    FILE *arquivo = fopen(nomeArquivo, "wb");
    if(arquivo == NULL) return 0;

    ELEM *no = *li;
    while(no != NULL) {
        fwrite(&no->dados, sizeof(CONTATO), 1, arquivo);
        no = no->prox;
    }

    fclose(arquivo);
    return 1;
}
