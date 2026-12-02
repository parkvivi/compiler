#include "main.h"

bool modo_sistema = false;

int main(int argc, char **argv){
    
    if (argc <= 1){
        fprintf(stderr, "Argumentos insuficientes!");
        exit(1);
    }

    if (argc >= 4){
        fprintf(stderr, "Argumentos demais!");
        exit(1);
    }

    if (argc == 3) {
        if (strcmp(argv[2], "SISTEMA") == 0) {
            modo_sistema = true;
            fprintf(stdout, "Compilando '%s' em modo SISTEMA\n", argv[1]);
        }
    }

    if (modo_sistema == false) {
        fprintf(stdout, "Compilando '%s' em modo USUARIO\n", argv[1]);
    }
    
    yyin = fopen(argv[1], "r");
    if (yyin == NULL){
        fprintf(stderr, "Problema na leitura do arquivo!");
        exit(1);
    }
    
    yyparse();
    analisarSemantica();

    gerarDOT(raizAST);
    gerarCodigoIntermediario();
    gerarAssembly();
    gerarExecutavel();

    liberarTabSimbolos();
    liberaAST(raizAST);
    liberarQuadruplas();
    liberarInstrucoes();
    
    fclose(yyin);

    return 0;
}