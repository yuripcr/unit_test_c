#ifndef HANDLE_COMMANDS_H
#define HANDLE_COMMANDS_H

#define MAX_COMANDOS 10
#define MAX_TOKENS 10

typedef int (*nome_funcao)(int, int *);

typedef struct {
    const char *name;
    nome_funcao funcao;
} Comando_add;

void init(void);

int add_comando(char *comando, nome_funcao funcao);

int comando(char * comando);

int led_on(int quant, int * arg);

#endif