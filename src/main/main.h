#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "dot.h"
#include "gci.h"
#include "semantico.h"
#include "assembly.h"
#include "executavel.h"

extern FILE* yyin;
extern int linha_atual;
extern int yyparse();

extern bool modo_sistema;

#endif