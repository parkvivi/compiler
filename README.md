# Compilador `C-`

Este repositório contém um compilador para a linguagem `C-`, conforme especificada por Louden (2004), modificado para a geração de linguagem de máquina com base no projeto [ARM-32bit](https://github.com/parkvivi/ARM-32bit).

## Requisitos

- **Flex** (Gerador de Analisador Léxico)
- **Bison/Yacc** (Gerador de Analisador Sintático)
- **GCC** (GNU Compiler Collection)
- **Graphviz** (Visualização da AST)
- **Make** (Ferramenta de Automação)

## Estrutura do Repositório
```
compiler/
├── documentacao/   # DOCUMENTAÇÃO
│   ├── compilador/             # documentação do compilador
│   └── mariOS/                 # documentação do sistema operacional mariOS
├── mariOS/         # código-fonte do sistema operacional mariOS
├── bios/           # código-fonte da BIOS
├── user-programs/  # programas de usuário
├── src/            # CÓDIGO-FONTE
│   ├── lexico/                 # analisador léxico
│   ├── sintatico/              # analisador sintático
│   ├── ast/                    # tratamento da AST
│   ├── dot/                    # geração da representação DOT da AST
│   ├── semantico/              # analisador semântico
│   ├── gci/                    # gerador de código intermediário
│   ├── assembly/               # gerador de código assembly
│   ├── executavel/             # gerador de código binário
│   └── main/                   # código principal
├── .gitignore
├── Makefile        # automação da compilação
└── README.md       # documentação do repositório
```

## Compilação

Execute os comandos na raiz do repositório.

```powershell
make
```

Sem especificar um alvo, o Makefile executa `all` e gera o compilador em:

- Windows: `build\parser.exe`
- Linux/macOS: `build/parser`

A compilação também gera os arquivos intermediários do Flex e Bison em `build/`.

## Execução com Make

### Processar todos os exemplos

```powershell
make run
```

O alvo `run`:

1. Compila o parser, caso necessário;
2. Processa `mariOS/mariOS.c` em modo `SISTEMA`;
3. Processa `bios/bios.c` em modo `SISTEMA`;
4. Processa todos os programas de `user-programs/` em modo `USUARIO`.

Os programas disponíveis são:

- `fatorial`
- `fibonacci`
- `gcd`
- `inverte-vetor`
- `media-aritmetica`
- `mod`
- `potencia`
- `raiz-quadrada`
- `soma-digitos`
- `sort`

### Processar somente o SO ou a BIOS

```powershell
make run-os
make run-bios
```

Os arquivos gerados são escritos, respectivamente, nas pastas `mariOS/` e `bios/`.

### Processar todos os programas de usuário

```powershell
make run-user-programs
```

Para processar apenas um programa:

```powershell
make compile-user-fatorial
make compile-user-fibonacci
make compile-user-gcd
make compile-user-inverte-vetor
make compile-user-media-aritmetica
make compile-user-mod
make compile-user-potencia
make compile-user-raiz-quadrada
make compile-user-soma-digitos
make compile-user-sort
```

Cada programa usa como entrada o arquivo `.c` correspondente dentro da própria pasta e grava os artefatos na mesma pasta.

## Artefatos gerados

Após a execução, cada entrada processada gera:

- `arvore.dot`: árvore sintática em formato DOT
- `tabsimbolos.txt`: tabela de símbolos, separada por escopo
- `codigointermediario.txt`: código intermediário
- `assembly.txt`: código assembly gerado
- `executavel.txt`: representação binária gerada pelo compilador

Os modos `SISTEMA` e `USUARIO` são selecionados internamente pelo Makefile e alteram o contexto de compilação do programa.

## Execução direta

Também é possível executar o compilador diretamente:

```powershell
build\parser.exe caminho\para\arquivo.c USUARIO
build\parser.exe caminho\para\arquivo.c SISTEMA
```

No Linux/macOS:

```bash
build/parser caminho/para/arquivo.c USUARIO
build/parser caminho/para/arquivo.c SISTEMA
```

O segundo argumento é opcional. Quando não é informado como `SISTEMA`, o compilador usa o modo `USUARIO`.

Por padrão, os artefatos são escritos em `build/`. Para escolher outra pasta no Windows:

```powershell
$env:COMPILER_OUTPUT_DIR="user-programs\fatorial"
build\parser.exe user-programs\fatorial\fatorial.c USUARIO
```

No Linux/macOS:

```bash
COMPILER_OUTPUT_DIR=user-programs/fatorial build/parser user-programs/fatorial/fatorial.c USUARIO
```

## Alvos do Makefile

- `make` ou `make all`: compila o parser
- `make parser`: compila o parser
- `make run`: processa o OS, o BIOS e todos os programas de usuário
- `make run-os`: executa somente `mariOS/mariOS.c`
- `make run-bios`: executa somente `bios/bios.c`
- `make run-user-programs`: executa todos os programas de usuário
- `make compile-user-<nome>`: executa somente um programa de usuário
- `make clean-user-<nome>`: remove os artefatos gerados por um programa de usuário
- `make clean`: remove `build` e os artefatos gerados em `mariOS/`, `bios/` e `user-programs/`

## Referências

> LOUDEN, Kenneth C. Compiladores: princípios e práticas. São Paulo: Cengage Learning, 2004.
