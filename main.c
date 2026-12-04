#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    // int ano;
    // int paginas;
    char titulo[100];
    char autor[80];
    float valor;
} Livro;

typedef struct {
    int qtd;
    int proximo_id;
    Livro *livros;
} Acervo;

void inicializarAcervo(Acervo *acervo, int capacidade) {
    acervo->qtd = 0;
    acervo->proximo_id = 1;
    acervo->livros = (Livro*)malloc(capacidade * sizeof(Livro));
}

void cadastrarLivro(Acervo *acervo) {
    Livro novo_livro;
    novo_livro.id = acervo->proximo_id;
    acervo->proximo_id++;

    printf("Digite o titulo do livro: ");
    fgets(novo_livro.titulo, sizeof(novo_livro.titulo), stdin);

    printf("Digite o autor do livro: ");
    fgets(novo_livro.autor, sizeof(novo_livro.autor), stdin);

    printf("Digite o valor do livro: ");
    scanf("%f", &novo_livro.valor);
    getchar(); // Limpar o buffer do teclado

    acervo->livros[acervo->qtd] = novo_livro;
    acervo->qtd++;
}

void listarLivros(Livro *l, int qtd) {
    int i;

    for (i = 0; i < qtd; i++) {
        printf("\nLivro %d:\n", i + 1);
        printf("Nome: %s", l[i].titulo);
        printf("Autor: %s", l[i].autor);
        printf("ID: %d\n", l[i].id);
        printf("Valor: %.2f\n", l[i].valor);
    }
}

// TODO: Implementar a função buscar livro

// TODO: Implementar a função editar livro

void removerLivro(Acervo *a, int id) {
    Livro *livros = a->livros;
    int i = 0, j;

    while (livros[i].id != id && i < a->qtd) {
        i++;
    }

    if (i == a->qtd) {
        printf("Livro nao encontrado!\n");
        return;
    }

    for (j = i + 1; j < a->qtd; j++) {
        livros[j-1] = livros[j];
    }

    a->qtd--;
}

int main() {
    int capacidade, i;
    int opc = 1;

    printf("Digite a capacidade do acervo: ");
    scanf("%d", &capacidade);

    Acervo *a = (Acervo*)malloc(sizeof(Acervo));
    inicializarAcervo(a, capacidade);

    while (opc != 0 && a->qtd < capacidade) {
        printf("Digite 1 para cadastrar um livro ou 0 para sair: ");
        scanf("%d", &opc);
        getchar(); // Limpar o buffer do teclado

        if (opc == 1) {
            cadastrarLivro(a);
        }
    }

    listarLivros(a->livros, a->qtd);

    printf("Quantidade de livros cadastrados: %d\n", a->qtd);

    int id;
    printf("Digite o ID do livro que deseja remover: ");
    scanf("%d", &id);
    removerLivro(a, id);

    listarLivros(a->livros, a->qtd);

    free(a->livros);
    free(a);

    return 0;
}
