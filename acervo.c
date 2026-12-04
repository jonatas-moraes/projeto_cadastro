#include "acervo.h"
#include "entrada.h"
#include <stdio.h>
#include <stdlib.h>

// Prepara o acervo e reserva espaço inicial para 10 livros.
void inicializarAcervo(Acervo *acervo) {
    acervo->capacidade = 10;
    acervo->livros = (Livro *)malloc(acervo->capacidade * sizeof(Livro));

    if (acervo->livros == NULL) {
        printf("Erro ao alocar memoria para os livros.\n");
        exit(1);
    }

    acervo->qtd = 0;
    acervo->proximo_id = 1;
}

// Dobra a capacidade do vetor quando não há mais espaço disponível.
int expandirAcervo(Acervo *a) {
    int cap = a->capacidade * 2;
    Livro *aux = realloc(a->livros, cap * sizeof(Livro));

    if (aux == NULL) {
        printf("Falha em alocar memória para expansão do acervo.\n");
        return 1;
    }

    a->livros = aux;
    a->capacidade = cap;

    return 0;
}

// Cria um livro, atribui seu ID e adiciona ao final do vetor.
int cadastrarLivro(Acervo *acervo) {
    Livro novo_livro;
    novo_livro.id = acervo->proximo_id;

    lerTexto("Digite o titulo do livro: ", novo_livro.titulo,
             sizeof(novo_livro.titulo));

    lerTexto("Digite o autor do livro: ", novo_livro.autor,
             sizeof(novo_livro.autor));

    float result = lerFloat("Digite o valor do livro: ");
    if (result < 0) {
        return 1;
    }
    novo_livro.valor = result;

    acervo->livros[acervo->qtd] = novo_livro;

    acervo->qtd++;
    acervo->proximo_id++;

    return 0;
}

// Percorre o acervo e exibe os dados de cada livro.
void listarLivros(Livro *l, int qtd) {
    if (qtd <= 0) {
        printf("O acervo está vazio\n");
        return;
    }

    int i;

    for (i = 0; i < qtd; i++) {
        printf("\nLivro %d:\n", i + 1);
        imprimeDadosLivro(l[i]);
    }
    printf("\n");
}

// Exibe os dados de um único livro.
void imprimeDadosLivro(Livro livro) {
    printf("Nome: %s\n", livro.titulo);
    printf("Autor: %s\n", livro.autor);
    printf("ID: %d\n", livro.id);
    printf("Valor: %.2f\n", livro.valor);
}

// Procura um livro pelo ID e retorna sua posição no vetor.
// Retorna -1 caso não encontre o livro.
int buscarLivro(Acervo *a, int id) {
    Livro *livros = a->livros;
    int i = 0;

    while (i < a->qtd) {
        if (livros[i].id == id) {
            return i;
        }
        i++;
    }

    return -1;
}

// Permite alterar o título, o autor ou o valor de um livro.
void editarLivro(Acervo *a, int pos) {
    Livro *l = &a->livros[pos];

    int opc;

    printf("Qual atributo deseja modificar?\n");
    printf("1 - Título\n");
    printf("2 - Autor\n");
    printf("3 - Valor\n");
    opc = lerInteiro("Opção: ");

    switch (opc) {
    case 1:
        lerTexto("Informe o novo título:", l->titulo, sizeof(l->titulo));
        printf("Título atualizado: %s\n", l->titulo);
        break;
    case 2:
        lerTexto("Informe o novo nome do autor:", l->autor, sizeof(l->autor));
        printf("Autor atualizado: %s\n", l->autor);
        break;
    case 3:
        l->valor = lerFloat("Informe o novo valor: \n");
        printf("Valor atualizado: %.2f\n", l->valor);
        break;
    default:
        printf("Opção incorreta! Tente novamente.\n");
    }
}

// Remove o livro e desloca os seguintes para ocupar sua posição.
void removerLivro(Acervo *a, int pos) {
    Livro *livros = a->livros;
    int i;

    for (i = pos + 1; i < a->qtd; i++) {
        livros[i - 1] = livros[i];
    }

    a->qtd--;
}
