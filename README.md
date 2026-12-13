# Projeto Final – Estrutura de Dados 

Nome = Muriele justino siqueira 
Matricula = 20230102457
Algoritmo =  14: Trie (árvore de prefixos)
Vídeo = 

## O que o programa faz
Carrega uma lista de palavras numa trie e, para cada prefixo consultado, lista
as palavras que começam com ele, em ordem alfabética.

## Arquivos
 `trie.h`: interface do TAD (`trie_criar`, `trie_inserir`, `trie_buscar`, `trie_listar_prefixo`, `trie_destruir`)
 `trie.c`: implementação (cada nó tem 26 filhos, de `a` a `z`, e uma marca de fim de palavra)
`main.c`: leitura da entrada e impressão dos resultados


## Compilar
```
gcc -Wall -Wextra -std=c99 -o trie main.c trie.c
```

## Executar
```
./trie
```
No Windows: `trie.exe`

Depois de executar, digite  a entrada no terminal

## Formato da entrada
```
N               número de palavras
palavra_1       N palavras (uma por linha ou separadas por espaço)
...
palavra_N
Q               número de consultas
prefixo_1       Q prefixos
...
prefixo_Q
```
- Apenas letras `a-z`; maiúsculas são convertidas para minúsculas.
- Sem acentos, números ou espaços dentro da palavra.
- Cada palavra ou prefixo com até 255 caracteres.
- Palavras inválidas são ignoradas com um aviso; palavras repetidas contam uma só vez.

## Exemplo
Entrada (digitada no terminal):
5
fogo
fogao
foca
foto
filme
3
fo
fog
fi

Saída esperada:
Palavras na trie: 5 | nos: 15

Prefixo "fo":
  foca
  fogao
  fogo
  foto
  -> 4 palavra(s)
Prefixo "fog":
  fogao
  fogo
  -> 2 palavra(s)
Prefixo "fi":
  filme
  -> 1 palavra(s)








Também é possível rodar com `./trie` e digitar a entrada manualmente.
