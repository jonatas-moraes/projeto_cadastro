#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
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

void lerTexto(const char *mensagem, char *destino, size_t tamanho);
int lerInteiro(const char *mensagem);
float lerFloat(const char *mensagem);
void inicializarAcervo(Acervo *acervo);
int expandirAcervo(Acervo *a);
void cadastrarLivro(Acervo *acervo);
void listarLivros(Livro *l, int qtd);
void imprimeDadosLivro(Livro livro);
int buscarLivro(Acervo *a, int id);
void editarLivro(Acervo *a, int pos);
void removerLivro(Acervo *a, int pos);
int salvarAcervoCSV(Acervo *acervo);
int carregarAcervoCSV(Acervo *acervo);
void menu(Acervo *a);

void lerTexto(const char *mensagem, char *destino, size_t tamanho) {
    printf("%s", mensagem);

    if (fgets(destino, tamanho, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';
    }
}

int lerInteiro(const char *mensagem) {
    char entrada[100];
    char *fim;
    long valor;

    printf("%s", mensagem);

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 0;
    }

    valor = strtol(entrada, &fim, 10);

    if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
        printf("Entrada inválida!\n");
        return 0;
    }

    return (int)valor;
}

float lerFloat(const char *mensagem) {
    char entrada[100];
    char *fim;
    float valor;

    printf("%s", mensagem);

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 0.0f;
    }

    valor = strtof(entrada, &fim);

    if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
        printf("Entrada inválida!\n");
        return 0.0f;
    }

    return valor;
}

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

void cadastrarLivro(Acervo *acervo) {
    Livro novo_livro;
    novo_livro.id = acervo->proximo_id;

    lerTexto("Digite o titulo do livro: ", novo_livro.titulo,
             sizeof(novo_livro.titulo));

    lerTexto("Digite o autor do livro: ", novo_livro.autor,
             sizeof(novo_livro.autor));

    novo_livro.valor = lerFloat("Digite o valor do livro: ");

    acervo->livros[acervo->qtd] = novo_livro;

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
        imprimeDadosLivro(l[i]);
    }
    printf("\n");
}

void imprimeDadosLivro(Livro livro) {
    printf("Nome: %s\n", livro.titulo);
    printf("Autor: %s\n", livro.autor);
    printf("ID: %d\n", livro.id);
    printf("Valor: %.2f\n", livro.valor);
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

void removerLivro(Acervo *a, int pos) {
    Livro *livros = a->livros;
    int i;

    for (i = pos + 1; i < a->qtd; i++) {
        livros[i - 1] = livros[i];
    }

    a->qtd--;
}

int salvarAcervoCSV(Acervo *a) {
    FILE *arquivo = fopen("arquivo/acervo.csv", "w");
    if (arquivo == NULL) {
        perror("Falha ao abrir arquivo.");
        return 1;
    }

    fprintf(arquivo, "id,titulo,autor,valor\n");

    int i;
    for (i = 0; i < a->qtd; i++) {
        fprintf(arquivo, "%d,%s,%s,%.2f\n", a->livros[i].id,
                a->livros[i].titulo, a->livros[i].autor, a->livros[i].valor);
    }

    fclose(arquivo);

    return 0;
}

int carregarAcervoCSV(Acervo *a) {
    FILE *arquivo = fopen("arquivo/acervo.csv", "r");
    if (arquivo == NULL) {
        perror("Falha ao abrir arquivo.");
        return 1;
    }

    char linha[256];
    fgets(linha, sizeof(linha), arquivo);

    while (fgets(linha, sizeof(linha), arquivo)) {
        if (a->qtd >= a->capacidade) {
            if (expandirAcervo(a)) {
                fclose(arquivo);
                return 1;
            }
        }

        Livro novo_livro;
        if (sscanf(linha, "%d,%99[^,],%79[^,],%f", &novo_livro.id,
                   novo_livro.titulo, novo_livro.autor,
                   &novo_livro.valor) != 4) {
            printf("Erro ao ler linha: %s\n", linha);
            continue;
        }

        a->livros[a->qtd] = novo_livro;
        a->qtd++;

        if (novo_livro.id >= a->proximo_id) {
            a->proximo_id = novo_livro.id + 1;
        }
    }

    fclose(arquivo);
    return 0;
}

void menu(Acervo *a) {
    int opc;

    do {
        printf("Qual operação deseja executar:\n");
        printf("1 - Cadastrar um livro no acervo.\n");
        printf("2 - Listar os livros.\n");
        printf("3 - Buscar um livro.\n");
        printf("4 - Editar um livro.\n");
        printf("5 - Remover um livro.\n");
        printf("0 - Sair.\n");
        opc = lerInteiro("Opção: ");
        printf("\n");

        switch (opc) {
        case 1: {
            int result = 0;
            if (a->qtd == a->capacidade) {
                result = expandirAcervo(a);
                printf("Expansão do acervo realizada com sucesso.\n");
                printf("Agora o acervo tem capacidade para mais %d livros.\n", a->capacidade/2);
                printf("\n");
            }
            if (!result) {
                cadastrarLivro(a);
                printf("Livro cadastrado com sucesso!\n");
            } else {
                printf("Cadastro não realizado.\n");
                break;
            }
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
            id = lerInteiro("Digite o ID do livro que deseja buscar: ");
            pos = buscarLivro(a, id);
            if (pos < 0) {
                printf("Livro não encontrado!\n");
                printf("\n");
                break;
            }
            printf("Livro encontrado!\n");
            imprimeDadosLivro(a->livros[pos]);
            printf("\n");
            break;
        }
        case 4: {
            int pos;
            int id;
            id = lerInteiro("Digite o ID do livro que deseja editar: ");
            pos = buscarLivro(a, id);
            if (pos < 0) {
                printf("Livro não encontrado!\n");
                break;
            }
            printf("Livro encontrado!\n");
            imprimeDadosLivro(a->livros[pos]);
            editarLivro(a, pos);
            printf("\n");
            break;
        }
        case 5: {
            int pos;
            int id;
            id = lerInteiro("Digite o ID do livro que deseja remover: ");
            pos = buscarLivro(a, id);
            if (pos < 0) {
                printf("Livro não encontrado!\n");
                break;
            }
            printf("Livro encontrado!\n");
            imprimeDadosLivro(a->livros[pos]);
            removerLivro(a, pos);
            printf("Livro removido com sucesso!\n");
            printf("\n");
            break;
        }
        case 0: {
            printf("Saindo...\n");
            int sav = salvarAcervoCSV(a);
            if (!sav) {
                printf("Dados salvos com sucesso.\n");
            }
            break;
        }
        default:
            printf("Opção inválida!\n");
            printf("\n");
        }
    } while (opc != 0);
}

int main() {
    Acervo *a = (Acervo *)malloc(sizeof(Acervo));
    if (a == NULL) {
        printf("Erro ao alocar memoria para o acervo.\n");
        return 1;
    }

    inicializarAcervo(a);
    if (carregarAcervoCSV(a)) {
        printf("Falha ao carregar o acervo do arquivo CSV.\n");
    }

    menu(a);

    free(a->livros);
    free(a);

    return 0;
}
