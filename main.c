#include <stdio.h>
#include "trie.h"

#define MAX_PAL 256

/* Entrada:
     N
     palavra_1 ... palavra_N      (uma por linha ou separadas por espaço)
     Q
     prefixo_1 ... prefixo_Q
*/
int main(void) {
    int n, q;
    char s[MAX_PAL];

    if (scanf("%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Entrada invalida: esperava o numero de palavras.\n");
        return 1;
    }

    Trie *t = trie_criar();
    if (!t) { fprintf(stderr, "Sem memoria.\n"); return 1; }

    for (int i = 0; i < n; i++) {
        if (scanf("%255s", s) != 1) {
            fprintf(stderr, "Entrada terminou antes das %d palavras.\n", n);
            trie_destruir(t);
            return 1;
        }
        if (trie_inserir(t, s) < 0)
            printf("Aviso: palavra ignorada (so letras a-z): %s\n", s);
    }
    printf("Palavras na trie: %d | nos: %d\n\n",
           trie_num_palavras(t), trie_num_nos(t));

    if (scanf("%d", &q) != 1 || q < 0) q = 0;
    for (int i = 0; i < q; i++) {
        if (scanf("%255s", s) != 1) break;
        printf("Prefixo \"%s\":\n", s);
        int r = trie_listar_prefixo(t, s, stdout, "  ");
        if (r < 0)      printf("  (prefixo invalido: use apenas letras)\n");
        else if (r == 0) printf("  (nenhuma palavra)\n");
        else            printf("  -> %d palavra(s)\n", r);
    }

    trie_destruir(t);
    return 0;
}
