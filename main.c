#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ListaContatos.h"

// Função ajudadora para remover o \n do fgets
void limpaString(char* str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '\n') {
            str[i] = '\0';
            break;
        }
        i++;
    }
}

int main() {
    LISTA* listaContatos = criaLista();
    const char* nomeArquivo = "contatos.bin";
    
    // Iniciando a seção, tenta recuperar os dados salvos
    carregaDadosArquivo(listaContatos, nomeArquivo);
    
    int opcao = 0;
    CONTATO ctt, cttEdicao;
    int codigoBusca;
    char nomeBusca[100];
    char confirmacao;

    do {
        system("cls"); // Apaga a tela a cada inicío de loop
        printf("===== ACME S.A. - LISTA DE CONTATOS =====\n");
        printf("1 - Inserir novo contato\n");
        printf("2 - Relatorio de contatos (Lista Total)\n");  
        printf("3 - Relatorio individual (Busca por Codigo/ID)\n");
        printf("4 - Relatorio individual (Busca por Nome)\n");
        printf("5 - Editar contato\n");
        printf("6 - Remover contato\n");
        printf("7 - Sair (Salvar dados)\n");
        printf("=========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // Limpa buffer

        switch(opcao) {
            case 1: // Inserção de novo contato
                printf("--- INSERIR NOVO CONTATO ---\n");
                printf("Digite o codigo/ID: ");
                scanf("%d", &ctt.codigo); 
                getchar();
                
                // Valida se o código já existe antes de coletr o resto dos dados
                if(buscaListaCodigo(listaContatos, ctt.codigo, &cttEdicao)) {
                    printf("ERRO: Codigo/ID %d ja existe no sistema. Operacao cancelada.\n", ctt.codigo);
                } else {
                    printf("Nome: "); fgets(ctt.nome, 100, stdin); limpaString(ctt.nome);
                    printf("Empresa: "); fgets(ctt.firma, 100, stdin); limpaString(ctt.firma);
                    printf("Departamento: "); fgets(ctt.dp, 50, stdin); limpaString(ctt.dp);
                    printf("Telefone Fixo: "); fgets(ctt.tel, 20, stdin); limpaString(ctt.tel);
                    printf("Celular: "); fgets(ctt.cll, 20, stdin); limpaString(ctt.cll);
                    printf("E-mail: "); fgets(ctt.email, 100, stdin); limpaString(ctt.email);
                    
                    if(insereListaOrdenada(listaContatos, ctt)) {
                        printf("Operacao concluida! Contato inserido com sucesso!\n");  
                    } else {
                        printf("Erro ao inserir contato na memoria do programa.\n");
                    }
                }
                break;

            case 2: // Lista total
                printf("--- RELATORIO TOTAL DE CONTATOS ---\n");
                exibeListaTotal(listaContatos);
                break;

            case 3: // Busca o contato (ctt) pelo código e exibe seus dados na tela
               
                printf("--- BUSCA POR CODIGO/ID ---\n");
                printf("Digite o código/ID que deseja buscar: ");
                scanf("%d", &codigoBusca); 
                getchar();
                
                if  (buscaListaCodigo(listaContatos, codigoBusca, &ctt)) {
                    printf("Codigo: %d | Nome: %s\n", ctt.codigo, ctt.nome);
                    printf("Empresa: %s | Depto: %s\n", ctt.firma, ctt.dp);
                    printf("Tel: %s | Cel: %s\n", ctt.tel, ctt.cll);
                    printf("E-mail: %s\n", ctt.email);
                } else {
                    printf("Contato com codigo/ID %d nao encontrado no sistema.\n", codigoBusca);
                    printf("Tente outro codigo.\n");
                }
                break;

            case 4: // Mesma coisa do de cima, porém busca o ctt pelo nome
                printf("--- BUSCA POR NOME ---\n");
                printf("Digite o nome exato: ");
                fgets(nomeBusca, 100, stdin); limpaString(nomeBusca);
                buscaListaNome(listaContatos, nomeBusca);
                break;

            case 5: // Edição de ctt
                printf("--- EDICAO DE CONTATO ---\n");
                printf("Digite o codigo/ID do contato a ser editado: ");
                scanf("%d", &codigoBusca);
                getchar();  
                
                if(buscaListaCodigo(listaContatos, codigoBusca, &ctt)) {
                    printf("\nDADOS ATUAIS:\n");
                    printf("Codigo: %d | Nome: %s\n", ctt.codigo, ctt.nome);
                    
                    printf("Empresa: %s | Depto: %s\n", ctt.firma, ctt.dp);
                    printf("Tel: %s | Cel: %s\n", ctt.tel, ctt.cll);
                    printf("E-mail: %s\n\n", ctt.email);
                    
                    printf("Deseja realmente editar este contato? (S/N): ");
                    scanf("%c", &confirmacao);
                    getchar();
                    
                    if(confirmacao == 'S' || confirmacao == 's') {
                        /* 
                        O código não pode ser alterado 
                        Mas os dados podem ser
                        */ 
                        printf("Novo Nome: "); fgets(ctt.nome, 100, stdin); limpaString(ctt.nome);
                        printf("Nova Empresa: "); fgets(ctt.firma, 100, stdin); limpaString(ctt.firma);
                        printf("Novo Departamento: "); fgets(ctt.dp, 50, stdin); limpaString(ctt.dp);
                        printf("Novo Telefone Fixo: "); fgets(ctt.tel, 20, stdin); limpaString(ctt.tel);
                        printf("Novo Celular: "); fgets(ctt.cll, 20, stdin); limpaString(ctt.cll);
                        printf("Novo E-mail: "); fgets(ctt.email, 100, stdin); limpaString(ctt.email);
                        
                        if(editaLista(listaContatos, ctt)) {
                            printf("Dados do contato atualizados com sucesso!\n");
                        }
                    } else {
                        printf("Edicao cancelada.\n");
                    }
                } else {
                    printf("Contato com codigo %d nao encontrado.\n", codigoBusca);
                    printf("Tente outro codigo.\n");
                }
                break; 

            case 6: // Remoção de contatos indevidos (não usados mais)
                printf("--- REMOVER CONTATO ---\n");
                printf("Digite o codigo/ID do contato a ser removido: ");
                scanf("%d", &codigoBusca);
                getchar();
                
                if(buscaListaCodigo(listaContatos, codigoBusca, &ctt)) {
                    printf("\nCodigo: %d | Nome: %s\n", ctt.codigo, ctt.nome);
                    printf("Deseja realmente remover este contato? (S/N): ");
                    scanf("%c", &confirmacao);
                    getchar();
                    
                    if(confirmacao == 'S' || confirmacao == 's') {
                        if(removeLista(listaContatos, codigoBusca)) {
                            printf("Contato excluido com sucesso!\n");
                        } else {

                            printf("Erro ao remover o contato.\n");
                        }
                    } else {
                        printf("Remocao cancelada.\n");
                    }
                } else{
                    printf("Contato com codigo %d nao encontrado.\n", codigoBusca);
                }
                break;

            case 7: // salvar e sair
                printf("Salvando dados...\n");
                if(salvaDadosArquivo(listaContatos, nomeArquivo)) {
                    printf("Dados salvos com sucesso em %s.\n", nomeArquivo);
                } else {
                    printf("Erro ao tentar salvar o arquivo.\n");
                }
                printf("Encerrando o programa...\n");
                break;

            default:
                printf("Opcao invalida! Tente novamente, por favor.\n");
                break;
        }
        
        if(opcao != 7){
            
            printf("\nPressione a tecla \"ENTER\" para continuar...");
            getchar();
        }

    } while(opcao != 7);

    liberaLista(listaContatos);
    return 0;
}