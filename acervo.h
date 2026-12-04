#ifndef ACERVO_H
#define ACERVO_H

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

void inicializarAcervo(Acervo *acervo);
int expandirAcervo(Acervo *a);
void cadastrarLivro(Acervo *acervo);
void listarLivros(Livro *l, int qtd);
void imprimeDadosLivro(Livro livro);
int buscarLivro(Acervo *a, int id);
void editarLivro(Acervo *a, int pos);
void removerLivro(Acervo *a, int pos);

#endif
