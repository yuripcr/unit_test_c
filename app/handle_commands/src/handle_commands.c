#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "handle_commands.h"

typedef int (*nome_funcao)(int, int *);
static int cont;

void init(){
    cont = 0;
}

static Comando_add tabela[MAX_COMANDOS];
int add_comando(char *comando, nome_funcao funcao)
{
    //preciso adicionar o comando e salvar a função pra verificar quando chamar comando se existe
    if (cont >= MAX_COMANDOS){
        printf("O numero maximo de comandos salvos foi atingido\n");
        return -1;
    }

    tabela[cont].name = comando;
    tabela[cont].funcao = funcao;

    cont++;

    return 0;
}

//criar uma função para receber o comando
int comando(char * comando)
{
    if (comando == NULL || strlen(comando) == 0) {
        printf("Comando nao recebido\n");
        return -1;
    }

    char buffer[50]; //copiar o char recebido para poder fazer modificações
    strncpy(buffer, comando, sizeof(buffer)-1);
    buffer[sizeof(buffer) - 1] = '\0';

    //preciso verificar se o comando existe e verificar a funçao salva
    //como recebe 1 char preciso quebrar para ver a função e os parametros
    char *tokens[MAX_TOKENS];
    int contador = 0;
    char *token = strtok(buffer, " ");
    while (token && contador < MAX_TOKENS) {
        tokens[contador] = token;
        //printf("%s\n", tokens[token_count]); 
        contador++;
        token = strtok(NULL, " ");
    }

    for (int i = 0; i < cont; i++) {
        if (strcmp(tokens[0], tabela[i].name) == 0) {
            printf("funcao %s encontrada\n", tokens[0]);
        
            int quant = 0;
            int arg[MAX_TOKENS] = {0};

            for (int j = 1; j < contador; j++) {
                arg[quant++] = atoi(tokens[j]); //transforma char em int
            }

            if (quant == 0) {
                printf("Erro, precisa informar os leds\n");
                return -1;
            }

            return tabela[i].funcao(quant, arg);
        } 
    }

    printf("funcao %s nao encontrada\n", tokens[0]);
    
    return -1;
}

int led_on(int quant, int * arg)
{    
    for(int i = 0; i < quant; i++){
        printf("Led %d acesso\n", arg[i]);
    }

    return 0;
}