/*
 * Projeto Final - Sistema de Cadastro de Livros
 * Ana Paula Silva Amorim - 04218364
 * Clayton China Simões - 04153200
 * Jônatas Tiago Albuquerque de Moraes - 04214380
 * Lucas Jatene Tobias - 04217989
 *
 *
 * Modo de executar:
 * gcc -Wall -Wextra -Wpedantic -std=c11 \
 * main.c acervo.c entrada.c arquivo.c \
 * -o acervo
 * e em seguida ./acervo
 *
 * OU
 * rode make e em seguida ./acervo
 *
 * OU
 * rode make run
 *
 * em seguida:
 * make clean - para remover os arquivos .o e o executável
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include "acervo.h"
#include "entrada.h"
#include "arquivo.h"


int carregarAcervoCSV(Acervo *acervo);
void menu(Acervo *a);


// Exibe as opções e direciona cada operação para sua função.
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
                if (result) {
                    printf("Falha ao expandir o acervo.\n");
                    break;
                }
                printf("Expansão do acervo realizada com sucesso.\n");
                printf("Agora o acervo tem capacidade para mais %d livros.\n",
                       a->capacidade / 2);
                printf("\n");
            }

            result = cadastrarLivro(a);
            if (result) {
                printf("Falha ao cadastrar o livro.\n");
            } else {
                printf("Livro cadastrado com sucesso!\n");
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
