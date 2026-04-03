#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mclaren.h"

//Função para criar o primeiro nodo da trie
trie *create_First_Nodo_trie(){
    trie *newNodo = (trie *)malloc(sizeof(trie));
    if(newNodo == NULL) return NULL;

    newNodo->countWords = 0;
    newNodo->flag = 0;
    strcpy(newNodo->username, "");
    int i;
    for(i = 0; i < ALPHABET_SIZE; i++) { 
        newNodo->children[i] = NULL; 
    }

    return newNodo;
}

//Função para criar o primeiro nodo da avl
avl *create_First_Nodo_avl(){
    return NULL;
}

//Função para criar o primeiro nodo da fila
fila *create_First_Nodo_fila(){
    fila *newNodo = (fila *)malloc(sizeof(fila));
    if(newNodo == NULL) return NULL;

    newNodo->tamanho = 0;
    newNodo->start = newNodo->end = NULL;

    return newNodo;
}

//Função para adicionar um novo chuite na FILA
void push(fila *f, char *string){
    nodo *newNodo = (nodo *)malloc(sizeof(nodo));
    if(newNodo == NULL) return;

    strcpy(newNodo->chuite, string);
    newNodo->next = NULL;
    f->tamanho++;

    if(f->start == NULL){
        f->start = f->end = newNodo;
    }
    else{
        f->end->next = newNodo;
        f->end = newNodo;
    }
}

//Função para calcular a altura da árvore
int height(avl *a){
    if (a == NULL)
        return 0;

    int left_height = height(a->left);
    int right_height = height(a->right);

    if(left_height > right_height){
        return 1 + left_height;
    } else{
        return 1 + right_height;
    }
}   

//Função para calcular o balanceamento de um nodo
int get_Balance(avl *a){
    if (a == NULL)
        return 0;

    return height(a->left) - height(a->right);
}

//Função para rotacionar a árvore para a direita
avl *rotateRight(avl *a){
    avl *x = a->left;
    avl *T2 = x->right;

    x->right = a;
    a->left = T2;

    return x;
}

//Função para rotacionar a árvore para a esquerda
avl *rotateLeft(avl *a){
    avl *y = a->right;
    avl *T2 = y->left;

    y->left = a;
    a->right = T2;

    return y;
}

//Função para inserir um novo nodo na trie
void insert_In_Trie(trie *t, char *username, int x, char *string){
    avl *conteudo;
    conteudo = searchInTrie(t, username); //Verifica se o usuário já existe na trie
    if(conteudo == NULL){ //Caso o usuário não exista, é necessário criar um novo nodo na trie
        int i;
        for(i = 0; username[i] != '\0'; i++){
            int index = username[i] - 'a';
            if (t->children[index] == NULL){
                t->children[index] = (trie *)malloc(sizeof(trie));
                memset(t->children[index], 0, sizeof(trie));
            }
            t = t->children[index];
        }

        t->flag = 1;
        conteudo = create_First_Nodo_avl();
        conteudo = insert(conteudo, x, string); //Inserindo o a data e o chuite na AVL
        t->conteudo = conteudo;
        t->countWords++;
        strncpy(t->username, username, MAX_NAME - 1);
        t->username[MAX_NAME - 1] = '\0';
    }
    else{ //Caso o usuário já exista, só é preciso adicionar o chuite na AVL
        conteudo = insert(conteudo, x, string); 
        int i;
        for(i = 0; username[i] != '\0'; i++){
            t = t->children[username[i] - 'a'];
        }
        t->conteudo =conteudo;
    }
}

//Função para inserir um novo nodo na avl
avl *insert(avl *a, int x, char *string){
    if(a == NULL)
        return create_nodo(x, string); //Adiciona um novo nodo na folha da AVL 

    //Caso o valor a ser inserido seja menor que o valor do nodo atual, é necessário inserir na subárvore esquerda
    if(x < a->date)
        a->left = insert(a->left, x, string); 
    
    //Caso o valor a ser inserido seja maior que o valor do nodo atual, é necessário inserir na subárvore direita
    else if(x > a->date)
        a->right = insert(a->right, x, string);
    
    //Caso o valor a ser inserido seja igual ao valor do nodo atual, é necessário apenas adicionar o chuite na FILA
    else{
        push(a->text, string);
        return a;
    }

    //Atualizando a altura do nodo
    int balance = get_Balance(a);
    
    //Caso o nodo esteja desbalanceado, é necessário fazer as rotações
    if(balance > 1 && x < a->left->date)
        return rotateRight(a);

    if(balance < -1 && x > a->right->date)
        return rotateLeft(a);

    if(balance > 1 && x > a->left->date){
        a->left = rotateLeft(a);
        return rotateRight(a);
    }

    if(balance < -1 && x < a->right->date){
        a->right = rotateRight(a);
        return rotateLeft(a);
    }

    return a;
}

//Função para criar e adicionar um novo nodo na avl
avl *create_nodo(int x, char *string){
    avl *new = (avl *)malloc(sizeof(avl));
    if (new == NULL) {
        return NULL;
    }

    new->date = x;

    //Criando a fila para armazenar os chuites
    new->text = (fila *)malloc(sizeof(fila));
    if (new->text == NULL) {
        free(new);
        return NULL;
    }
    //Inicializando a fila
    new->text->start = NULL;
    new->text->end = NULL;
    new->text->tamanho = 0;

    push(new->text, string); //Adicionando o chuite na FILA
    new->left = new->right = NULL; //Inicializando os ponteiros para a esquerda e direita

    return new;
}

//Função para percorrer a avl e imprimir os chuites de um usuário em um intervalo de tempo
int printPeriod(avl *a, const char * username, time_t date1, time_t date2) {
    if (a == NULL)
        return 0;

    int count = 0;
    //Caso a data do chuite seja menor que a data inicial, é necessário percorrer a subárvore esquerda
    if (date1 < a->date){ 
        count += printPeriod(a->left, username, date1, date2); 
    }

    if (a->date >= date1 && a->date <= date2) { //Caso a data do chuite esteja no intervalo de tempo
        struct tm * time;
        time_t test = a->date;
        time = localtime(&test);
        
        //Imprimindo o chuite
        nodo *aux = a->text->start;
        while (aux != NULL) {
            printf("\n%s (%02d/%02d/%d %02d:%02d:%02d): %s", username, time->tm_mday, time->tm_mon + 1, time->tm_year + 1900, time->tm_hour, time->tm_min, time->tm_sec, aux->chuite);
            aux = aux->next;
            count++;
        }
    }
    //Caso a data do chuite seja maior que a data final, é necessário percorrer a subárvore direita
    if (date2 > a->date){
        count += printPeriod(a->right, username, date1, date2);
    }    
    return count;
}

//Função para percorrer a trie e buscar todos os usuários
int searchNameAux(trie* t, char* prefix, int level, time_t date1, time_t date2){
    if (t == NULL) return 0;
    int count = 0;
    if (t->flag == 1) { 
        prefix[level] = '\0'; 
        count += printPeriod(t->conteudo, t->username, date1, date2);   
    }
    int i;
    for(i = 0; i < ALPHABET_SIZE; i++) { 
        if (t->children[i] != NULL) { 
            prefix[level] = i + 'a'; 
            count += searchNameAux(t->children[i], prefix, level + 1, date1, date2); 
        } 
    } 
    return count;
}

//Função para percorrer a trie e buscar todos os usuários
int searchName(trie* t, time_t date1, time_t date2) { 
    char prefix[MAX_NAME] = {0};  
    return searchNameAux(t, prefix, 0, date1, date2);
}

//Função para percorrer a trie e buscar um usuário específico
int percorreTrie_with_username(trie *t, char *username, time_t date1, time_t date2) {
    int i;
    for(i = 0; username[i] != '\0'; i++){
        t = t->children[username[i] - 'a'];
    }

    int count = 0;
    count += printPeriod(t->conteudo, username, date1, date2);
    return count;
}

//Função para verificar se um usuário existe na trie
avl *searchInTrie(trie *t, char *username){
    int i;
    for(i = 0; username[i] != '\0'; i++){

        int indice = username[i] - 'a';
        if (indice < 0 || indice >= ALPHABET_SIZE) {
            return NULL;
        }
        if(t->children[indice] == NULL){
            return NULL;
        }
        else{
            t = t->children[indice];
        }
    }
    if(t != NULL && t->flag == 1)
        return t->conteudo; //Caso o usuário exista, retorna o conteúdo do usuário (AVL)

    return NULL;
}

//Função para converter a data e hora para Unix
time_t convertToUnix(char * interval, int operation){
    struct tm time;

    if(strcmp(interval, "* *") == 0){

        if(operation == 0){ 
            return 0; //
        }
        
        else{
            return __INT_MAX__;
        }
    }
    else{
        sscanf(interval, "%d/%d/%d %d:%d:%d", &time.tm_mday, &time.tm_mon, &time.tm_year, &time.tm_hour, &time.tm_min, &time.tm_sec);
        time.tm_mon --;
        time.tm_year -= 1900;
        time.tm_isdst = -1;
        time.tm_wday = 0;
        time.tm_yday = 0;
        mktime(&time);
    }
}

//Função para liberar a memória alocada para a avl
void freeAvl(avl *a){
    if(a == NULL)
        return;

    freeAvl(a->left);
    freeAvl(a->right);
    free(a);
}

//Função para liberar a memória alocada para a trie
void freeTrie(trie *t){
    if(t == NULL)
        return;

    int i;
    for(i = 0; i < ALPHABET_SIZE; i++){
        freeTrie(t->children[i]);
    }

    if(t->conteudo != NULL)
        freeAvl(t->conteudo);
    
    free(t);
}

//Função para liberar a memória alocada para a fila
void freeFila(fila *f){
    if(f == NULL)
        return;

    nodo *aux = f->start;
    while(aux != NULL){
        nodo *aux2 = aux;
        aux = aux->next;
        free(aux2);
    }
    free(f);
}