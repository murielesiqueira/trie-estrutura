#ifndef TRIE_H
#define TRIE_H

#include <stdio.h>

/* TAD Trie (árvore de prefixos) para palavras com letras a-z.
   Letras maiúsculas são convertidas para minúsculas. */
typedef struct trie Trie;

Trie *trie_criar(void);
void trie_destruir(Trie *t);

/* Retorna 1 se inseriu, 0 se a palavra já existia, -1 se for inválida
   (vazia ou com caractere fora de a-z/A-Z). */
int trie_inserir(Trie *t, const char *palavra);

/* Retorna 1 se a palavra está na trie, 0 caso contrário. */
int trie_buscar(const Trie *t, const char *palavra);

/* Escreve em 'saida' (uma por linha, com 'indent' antes) todas as palavras
   que começam com 'prefixo', em ordem alfabética.
   Retorna a quantidade de palavras, ou -1 se o prefixo for inválido. */
int trie_listar_prefixo(const Trie *t, const char *prefixo,
                        FILE *saida, const char *indent);

int trie_num_palavras(const Trie *t);
int trie_num_nos(const Trie *t);

#endif
