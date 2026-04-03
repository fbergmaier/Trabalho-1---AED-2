#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "mclaren.h"

int main()
{
    trie *t = create_First_Nodo_trie();
    fila *f = create_First_Nodo_fila();

    
    FILE *fp = fopen(FILE_NAME, "r");
    if(fp == NULL){ 
        return -1;
    }
    int x;
    char line[256], username[MAX_NAME], string[MAX_TEXT];
    //Lendo o arquivo e inserindo nas estruturas
    while(fgets(line, sizeof(line), fp) != NULL){
        sscanf(line, "%s %d %[^\n]", &username, &x, &string);
        insert_In_Trie(t, username, x, string);
    }
    fclose(fp);
    
    char date1[15];
    char hour1[10];
    char date2[15];
    char hour2[10];
    int count;

    //Lendo os inputs e realizando as buscas
    while(scanf("%s", username) != EOF){
        scanf("%s", date1);
        scanf("%s", hour1);
        scanf("%s", date2);
        scanf("%s", hour2);

        char time1 [30];
        char time2 [30];

        snprintf(time1, sizeof(time1), "%s %s", date1, hour1);
        snprintf(time2, sizeof(time2), "%s %s", date2, hour2);

        time_t interval1 = convertToUnix(time1, 0);
        time_t interval2 = convertToUnix(time2, 1);
    
        if(strcmp(username, "*") == 0){
            count = searchName(t, interval1, interval2);

        } else{
            count = percorreTrie_with_username(t, username, interval1, interval2);
        }
        printf("\n%d chuites encontrado(s).", count);
        printf("\n\n");
    }

    freeTrie(t);
    freeFila(f);

    return 0;
}