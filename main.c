#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char nome[50], autor[50];
    int id;
    float valor;
} Livro;

void imprimirLivros(Livro *l, int qtd) {
    int i;

    for (i = 0; i < qtd; i++) {
        printf("\nLivro %d:\n", i + 1);
        printf("Nome: %s", l[i].nome);
        printf("Autor: %s", l[i].autor);
        printf("ID: %d\n", l[i].id);
        printf("Valor: %.2f\n", l[i].valor);
    }
}

Livro cadastrarLivro(){
    Livro l;
    int tam_str = 50;

    printf("Digite o nome do livro: ");
    fgets(l.nome, tam_str, stdin);

    printf("Digite o autor do livro: ");
    fgets(l.autor, tam_str, stdin);

    printf("Digite o ID do livro: ");
    scanf("%d", &l.id);

    printf("Digite o valor do livro: ");
    scanf("%f", &l.valor);

    return l;
}

int main() {
    int qtd = 3, i;
    Livro *livros = (Livro*)malloc(qtd * sizeof(Livro));

    for (i = 0; i < qtd; i++) {
        livros[i] = cadastrarLivro();

        getchar();
        printf("\n");
    }

    imprimirLivros(livros, qtd);

    free(livros);

    return 0;
}
