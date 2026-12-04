#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    int capacidade;
    Livro *livros;
} Acervo;

void inicializarAcervo(Acervo *acervo, int capacidade);
int expandirAcervo(Livro *livros, int capacidade);
void cadastrarLivro(Acervo *acervo);
void listarLivros(Livro *l, int qtd);
void imprimeDadosLivro(Livro *livro, int pos);
int buscarLivro(Acervo *a, int id);
void editarLivro(Acervo *a, int pos);
void removerLivro(Acervo *a, int pos);
void menu(Acervo *a, int capacidade);

void inicializarAcervo(Acervo *acervo, int capacidade) {
    acervo->livros = (Livro *)malloc(capacidade * sizeof(Livro));

    if (acervo->livros == NULL) {
        printf("Erro ao alocar memoria para os livros.\n");
        exit(1);
    }

    acervo->qtd = 0;
    acervo->proximo_id = 1;
}

int expandirAcervo(Livro *livros, int capacidade) {
    capacidade *= 2;
    Livro *aux = realloc(livros, capacidade * sizeof(Livro));

    if (aux == NULL) {
        printf("Falha em alocar memória para expansão do acervo.\n");
        free(livros);
        return -1;
    }

    livros = aux;

    printf("Expansão do acervo realizada com sucesso.\n");
    printf("Agora o acervo tem capacidade para %d livros.\n", capacidade);

    return capacidade;
}

void cadastrarLivro(Acervo *acervo) {
    Livro novo_livro;
    novo_livro.id = acervo->proximo_id;

    printf("Digite o titulo do livro: ");
    fgets(novo_livro.titulo, sizeof(novo_livro.titulo), stdin);
    novo_livro.titulo[strcspn(novo_livro.titulo, "\n")] = '\0';
    getchar(); // Limpar o buffer do teclado

    printf("Digite o autor do livro: ");
    fgets(novo_livro.autor, sizeof(novo_livro.autor), stdin);
    novo_livro.autor[strcspn(novo_livro.autor, "\n")] = '\0';
    getchar(); // Limpar o buffer do teclado

    printf("Digite o valor do livro: ");
    // getchar(); // Limpar o buffer do teclado
    scanf("%f", &novo_livro.valor);

    acervo->livros[acervo->qtd] = novo_livro;

    printf("Livro %s cadastrado com sucesso!\n", acervo->livros[acervo->qtd].titulo);

    acervo->qtd++;
    acervo->proximo_id++;
}

void listarLivros(Livro *l, int qtd) {
    if (qtd <= 0) {
        printf("O acervo está vazio\n");
        return;
    }

    int i;

    for (i = 0; i < qtd; i++) {
        printf("\nLivro %d:\n", i + 1);
        // imprimeDadosLivro(&l[i], i);
        printf("Nome: %s", l[i].titulo);
        printf("Autor: %s", l[i].autor);
        printf("ID: %d\n", l[i].id);
        printf("Valor: %.2f\n", l[i].valor);
    }
    printf("\n");
}

void imprimeDadosLivro(Livro *livro, int pos) {
    printf("Nome: %s", livro[pos].titulo);
    printf("Autor: %s", livro[pos].autor);
    printf("ID: %d\n", livro[pos].id);
    printf("Valor: %.2f\n", livro[pos].valor);
}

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

void editarLivro(Acervo *a, int pos) {
    Livro *l = &a->livros[pos];

    int opc;

    printf("Qual atributo deseja modificar?\n");
    printf("1 - Título\n");
    printf("2 - Autor\n");
    printf("3 - Valor\n");
    printf("Opção: ");
    scanf("%d", &opc);

    switch (opc) {
    case 1:
        printf("Informe o novo título:\n");
        fgets(l->titulo, sizeof(l->titulo), stdin);
        l->titulo[strcspn(l->titulo, "\n")] = '\0';
        // getchar();
        printf("Título atualizado: %s\n", l->titulo);
        break;
    case 2:
        printf("Informe o novo nome do autor:\n");
        fgets(l->autor, sizeof(l->autor), stdin);
        l->autor[strcspn(l->autor, "\n")] = '\0';
        // getchar();
        printf("Autor atualizado: %s\n", l->autor);
        break;
    case 3:
        printf("Informe o novo valor:\n");
        scanf("%f", &l->valor);
        printf("Valor atualizado: %.2f\n", l->valor);
        break;
    default:
        printf("Opção incorreta! Tente novamente.\n");
    }
}

void removerLivro(Acervo *a, int pos) {
    Livro *livros = a->livros;
    int i = 0, j;

    for (j = pos + 1; j < a->qtd; j++) {
        livros[j - 1] = livros[j];
    }

    a->qtd--;
}

void menu(Acervo *a, int capacidade) {
    int opc;

    do {
        printf("Qual operação deseja executar:\n");
        printf("1 - Cadastrar um livro no acervo.\n");
        printf("2 - Listar os livros.\n");
        printf("3 - Buscar um livro.\n");
        printf("4 - Editar um livro.\n");
        printf("5 - Remover um livro.\n");
        printf("0 - Sair.\n");
        printf("Opção: ");
        scanf("%d", &opc);
        printf("\n");

        switch (opc) {
        case 1: {
            if (a->qtd == capacidade) {
                capacidade = expandirAcervo(a->livros, capacidade);
            }
            cadastrarLivro(a);
            printf("\n");
            break;
        }
        case 2: {
            listarLivros(a->livros, a->qtd);
            printf("\n");
            break;
        }
        case 3: {
            int pos;
            int id;
            printf("Digite o ID do livro que deseja buscar: ");
            scanf("%d", &id);
            pos = buscarLivro(a, id);
            if (pos < 0) {
                printf("Livro não encontrado!\n");
                break;
            }
            printf("Livro encontrado!\n");
            imprimeDadosLivro(a->livros, pos);
            printf("\n");
            break;
        }
        case 4: {
            int pos;
            int id;
            printf("Digite o ID do livro que deseja editar: ");
            scanf("%d", &id);
            pos = buscarLivro(a, id);
            if (pos < 0) {
                printf("Livro não encontrado!\n");
                break;
            }
            printf("Livro encontrado!\n");
            editarLivro(a, pos);
            printf("\n");
            break;
        }
        case 5: {
            int pos;
            int id;
            printf("Digite o ID do livro que deseja remover: ");
            scanf("%d", &id);
            pos = buscarLivro(a, id);
            if (pos < 0) {
                printf("Livro não encontrado!\n");
                break;
            }
            printf("Livro encontrado!\n");
            removerLivro(a, pos);
            printf("\n");
            break;
        }
        case 0: {
            printf("Saindo...\n");
            break;
        }
        default:
            printf("Opção inválida!\n");
            printf("\n");
        }
    } while (opc != 0);
}

int main() {
    int capacidade = 10;

    Acervo *a = (Acervo *)malloc(sizeof(Acervo));
    if (a == NULL) {
        printf("Erro ao alocar memoria para o acervo.\n");
        return 1;
    }
    inicializarAcervo(a, capacidade);

    menu(a, capacidade);

    free(a->livros);
    free(a);

    return 0;
}
