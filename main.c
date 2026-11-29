#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char nome[50], autor[50];
    int id;
    float valor;
} Livro;

int main() {
    int qtd = 3, i;
    Livro *livros = (Livro*)malloc(qtd * sizeof(Livro));

    for (i = 0; i < qtd; i++) {
        printf("Digite o nome do livro: ");
        fgets(livros[i].nome, 50, stdin);

        printf("Digite o autor do livro: ");
        fgets(livros[i].autor, 50, stdin);

        printf("Digite o ID do livro: ");
        scanf("%d", &livros[i].id);

        printf("Digite o valor do livro: ");
        scanf("%f", &livros[i].valor);

        getchar();
        printf("\n");
    }

    for (i = 0; i < qtd; i++) {
        printf("\nLivro %d:\n", i + 1);
        printf("Nome: %s", livros[i].nome);
        printf("Autor: %s", livros[i].autor);
        printf("ID: %d\n", livros[i].id);
        printf("Valor: %.2f\n", livros[i].valor);
    }

    free(livros);

    return 0;
}
