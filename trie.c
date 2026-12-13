#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"

#define ALFABETO 26

typedef struct no {
    struct no *filho[ALFABETO];
    int fim;                      /* 1 se uma palavra termina aqui */
} No;

struct trie {
    No *raiz;
    int palavras;
    int nos;
    int maior;                    /* tamanho da maior palavra inserida */
};

static No *no_criar(void) {
    return calloc(1, sizeof(No));  /* filhos NULL, fim = 0 */
}

static void no_destruir(No *n) {
    if (!n) return;
    for (int i = 0; i < ALFABETO; i++) no_destruir(n->filho[i]);
    free(n);
}

/* Converte letra para índice 0..25; -1 se inválida. */
static int indice(char c) {
    c = (char)tolower((unsigned char)c);
    return (c >= 'a' && c <= 'z') ? c - 'a' : -1;
}

Trie *trie_criar(void) {
    Trie *t = malloc(sizeof(Trie));
    if (!t) return NULL;
    t->raiz = no_criar();
    if (!t->raiz) { free(t); return NULL; }
    t->palavras = 0;
    t->nos = 1;
    t->maior = 0;
    return t;
}

void trie_destruir(Trie *t) {
    if (!t) return;
    no_destruir(t->raiz);
    free(t);
}

int trie_inserir(Trie *t, const char *palavra) {
    if (!t || !palavra || !*palavra) return -1;
    for (const char *p = palavra; *p; p++)
        if (indice(*p) < 0) return -1;      /* valida antes de alterar */

    No *atual = t->raiz;
    for (const char *p = palavra; *p; p++) {
        int i = indice(*p);
        if (!atual->filho[i]) {
            atual->filho[i] = no_criar();
            if (!atual->filho[i]) return -1;
            t->nos++;
        }
        atual = atual->filho[i];
    }
    if (atual->fim) return 0;
    atual->fim = 1;
    t->palavras++;
    int tam = (int)strlen(palavra);
    if (tam > t->maior) t->maior = tam;
    return 1;
}

/* Desce pela trie seguindo 's'. Retorna o nó final ou NULL.
   *invalido = 1 se 's' tiver caractere fora do alfabeto. */
static No *descer(const Trie *t, const char *s, int *invalido) {
    *invalido = 0;
    No *atual = t->raiz;
    for (const char *p = s; *p; p++) {
        int i = indice(*p);
        if (i < 0) { *invalido = 1; return NULL; }
        if (atual) atual = atual->filho[i];
    }
    return atual;
}

int trie_buscar(const Trie *t, const char *palavra) {
    if (!t || !palavra || !*palavra) return 0;
    int inv;
    No *n = descer(t, palavra, &inv);
    return n && n->fim;
}

/* Percurso em profundidade visitando os filhos de 'a' a 'z':
   as palavras saem em ordem alfabética sem precisar ordenar. */
static int coletar(const No *n, char *buf, int tam, FILE *saida,
                   const char *indent) {
    int total = 0;
    if (n->fim) {
        buf[tam] = '\0';
        fprintf(saida, "%s%s\n", indent, buf);
        total++;
    }
    for (int i = 0; i < ALFABETO; i++) {
        if (n->filho[i]) {
            buf[tam] = (char)('a' + i);
            total += coletar(n->filho[i], buf, tam + 1, saida, indent);
        }
    }
    return total;
}

int trie_listar_prefixo(const Trie *t, const char *prefixo,
                        FILE *saida, const char *indent) {
    if (!t || !prefixo) return -1;
    int inv;
    No *n = descer(t, prefixo, &inv);
    if (inv) return -1;
    if (!n) return 0;

    char *buf = malloc((size_t)t->maior + 2);
    if (!buf) return -1;
    /* grava o prefixo (em minúsculas) no início do buffer */
    int tam = (int)strlen(prefixo);
    for (int i = 0; i < tam; i++)
        buf[i] = (char)('a' + indice(prefixo[i]));

    int total = coletar(n, buf, tam, saida, indent);
    free(buf);
    return total;
}

int trie_num_palavras(const Trie *t) { return t ? t->palavras : 0; }
int trie_num_nos(const Trie *t)      { return t ? t->nos : 0; }
