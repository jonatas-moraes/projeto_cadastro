#ifndef ENTRADA_H
#define ENTRADA_H

#include <stddef.h>

void lerTexto(const char *mensagem, char *destino, size_t tamanho);
int lerInteiro(const char *mensagem);
float lerFloat(const char *mensagem);

#endif
