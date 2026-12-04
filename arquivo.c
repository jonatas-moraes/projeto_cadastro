#include <stdio.h>
#include <string.h>
#include "arquivo.h"
#include "acervo.h"

// Salva todos os livros do acervo em um arquivo CSV.
int salvarAcervoCSV(Acervo *a) {
    FILE *arquivo = fopen("arquivo/acervo.csv", "w");
    if (arquivo == NULL) {
        perror("Falha ao abrir arquivo.");
        return 1;
    }

    // Escreve os nomes das colunas.
    fprintf(arquivo, "id,titulo,autor,valor\n");

    int i;
    for (i = 0; i < a->qtd; i++) {
        fprintf(arquivo, "%d,%s,%s,%.2f\n", a->livros[i].id,
                a->livros[i].titulo, a->livros[i].autor, a->livros[i].valor);
    }

    fclose(arquivo);

    return 0;
}

// Carrega os livros do CSV e ajusta o acervo conforme os dados encontrados.
int carregarAcervoCSV(Acervo *a) {
    FILE *arquivo = fopen("arquivo/acervo.csv", "r");
    if (arquivo == NULL) {
        perror("Falha ao abrir arquivo.");
        return 1;
    }

    char linha[256];

    // Ignora a primeira linha, que contém o cabeçalho.
    fgets(linha, sizeof(linha), arquivo);

    while (fgets(linha, sizeof(linha), arquivo)) {
        // Amplia o vetor caso não haja espaço para o próximo livro.
        if (a->qtd >= a->capacidade) {
            if (expandirAcervo(a)) {
                fclose(arquivo);
                return 1;
            }
        }

        Livro novo_livro;

        // Converte os campos da linha para os atributos da estrutura.
        if (sscanf(linha, "%d,%99[^,],%79[^,],%f", &novo_livro.id,
                   novo_livro.titulo, novo_livro.autor,
                   &novo_livro.valor) !=
            4) { // Verifica se a linha foi lida corretamente.
            printf("Erro ao ler linha: %s\n", linha);
            continue; // Pula para a próxima linha em caso de erro.
        }

        a->livros[a->qtd] = novo_livro;
        a->qtd++;

        // Mantém o próximo ID acima do maior ID carregado.
        if (novo_livro.id >= a->proximo_id) {
            a->proximo_id = novo_livro.id + 1;
        }
    }

    fclose(arquivo);
    return 0;
}
