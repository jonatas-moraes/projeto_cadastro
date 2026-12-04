#include "entrada.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Lê um texto e remove a quebra de linha deixada pelo fgets.
void lerTexto(const char *mensagem, char *destino, size_t tamanho) {
    printf("%s", mensagem);

    if (fgets(destino, tamanho, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';
    }
}

// Lê uma linha e converte seu conteúdo para inteiro.
int lerInteiro(const char *mensagem) {
    char entrada[100];
    char *fim;
    long valor;

    printf("%s", mensagem);

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 0;
    }

    // Verifica se o primeiro caractere é um dígito, sinal de menos ou sinal de mais
    if (isdigit(entrada[0]) == 0 && entrada[0] != '-' && entrada[0] != '+') {
        printf("Entrada inválida!\n");
        return -1;
    }

    valor = strtol(entrada, &fim, 10);

    if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
        printf("Entrada inválida!\n");
        return 0;
    }

    return (int)valor;
}

// Lê uma linha e converte seu conteúdo para float.
float lerFloat(const char *mensagem) {
    char entrada[100];
    char *fim;
    float valor;

    printf("%s", mensagem);

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 0.0f;
    }

    // Verifica se o primeiro caractere é um dígito, sinal de menos ou sinal de mais
    if (isdigit(entrada[0]) == 0 && entrada[0] != '-' && entrada[0] != '+') {
        printf("Entrada inválida!\n");
        return -1;
    }

    valor = strtof(entrada, &fim);

    if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
        printf("Entrada inválida!\n");
        return 0.0f;
    }

    return valor;
}
