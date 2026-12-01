# 📇 Sistema de Gerenciamento de Contatos

Aplicação desenvolvida em **Linguagem C** para controle, manipulação e persistência de uma carteira de clientes da empresa fictícia ACME S.A. O projeto utiliza **Lista Dinâmica** com alocação dinâmica de memória, modularização via Tipo Abstrato de Dados (TAD) e persistência de dados em arquivo binário (`contatos.bin`).

Projeto avaliativo desenvolvido para a disciplina de **Estruturas de Dados 1 (EDA1)** do curso de Tecnologia em Análise e Desenvolvimento de Sistemas — **IFSP Campus Guarulhos**.

---

## 🚀 Funcionalidades

O sistema opera através de um menu interativo contínuo no terminal, contando com as seguintes operações:

* **Inserção Ordenada:** Cadastro de novos clientes mantendo a lista sempre ordenada de forma crescente pelo **Código/ID**, com validação automática contra duplicidade de identificadores.
* **Relatório Geral:** Exibição completa de todos os clientes cadastrados na lista dinâmica.
* **Busca por Identificador:** Consulta individual detalhada a partir do código único do cliente.
* **Busca por Nome:** Pesquisa de clientes por nome, exibindo todos os registros correspondentes.
* **Edição de Dados:** Alteração cadastral (Nome, Empresa, Departamento, Telefone Fixo, Celular e E-mail) mediante confirmação, preservando o código de identificação original.
* **Remoção Segura:** Exclusão de clientes por código com etapa de confirmação antes da desalocação da memória.
* **Persistência Binária:** Carregamento automático do arquivo `contatos.bin` ao iniciar o programa e gravação segura das estruturas de dados (`CONTATO`) ao encerrar a sessão.

---

## 🏗️ Estrutura do Projeto

```text
├── main.c                          # Ponto de entrada, interface de menu e controle de fluxo
├── ListaContatos.h                 # Definição das estruturas (CONTATO, LISTA) e protótipos do TAD
├── ListaContatos.c                 # Implementação das operações da lista dinâmica e arquivos binários
└── Relatorio_ListaContatos_ABNT.pdf # Documentação técnica, fluxograma e testes do projeto
