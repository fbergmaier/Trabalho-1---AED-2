#ifndef MCLAREN_H
#define MCLAREN_H

#include <time.h>

#define FILE_NAME "chuiter.txt"
#define MAX_NAME 26 //1 a mais para garantir que o último fique reservado ao '\0';
#define MAX_TEXT 256
#define ALPHABET_SIZE 26

//Declarando a struct nodo, fila, avl e trie
typedef struct nodo{
    char chuite[MAX_TEXT];
    struct nodo *next;
} nodo;

typedef struct fila{
    int tamanho;
    struct nodo *start, *end;
} fila;

typedef struct avl{
    int date;
    struct fila *text;
    struct avl *left, *right;
} avl;
 
typedef struct trie{
    char username[MAX_NAME];
    int flag, countWords;
    struct trie *children[ALPHABET_SIZE];
    avl *conteudo;
} trie;

//Declarando as funções
trie *create_First_Nodo_trie();
avl *create_First_Nodo_avl();
fila *create_First_Nodo_fila();
void push(fila *f, char *string);
int height(avl *a);
int get_Balance(avl *a);
avl *rotateRight(avl *a);
avl *rotateLeft(avl *a);
void insert_In_Trie(trie *t, char *username, int x, char *string);
avl *insert(avl *a, int x, char *string);
avl *create_nodo(int x, char *string);
int printPeriod(avl *a, const char * username, time_t date1, time_t date2);
int searchNameAux(trie* t, char* prefix, int level, time_t date1, time_t date2);
int searchName(trie* t, time_t date1, time_t date2);
int percorreTrie_with_username(trie *t, char *username, time_t date1, time_t date2);
avl *searchInTrie(trie *t, char *username);
time_t convertToUnix(char * interval, int operation);
void freeAvl(avl *a);
void freeTrie(trie *t);
void freeFila(fila *f);

#endif