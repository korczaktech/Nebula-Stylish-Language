# Gramática formal da NSL — Fase 1

Versão da linguagem: 2.0. Extensão: `.nsl`.

A gramática descreve a estrutura declarativa do documento. O parser constrói a Style-AST; ele não executa layout, animações ou renderização.

## EBNF

```ebnf
DOCUMENTO          = "nsl", RAIZ, "(", IDENTIFICADOR, ")", ":", BLOCO, ";" ;
RAIZ               = "programa-base" | "visual" ;
BLOCO              = "{", { ITEM }, "}" ;
ITEM               = DECLARACAO_BLOCO | DECLARACAO_SIMPLES
                   | PROPRIEDADE | IMPORTACAO | EXPORTACAO ;

DECLARACAO_BLOCO   = IDENTIFICADOR, [ "(", [ ARGUMENTOS ], ")" ], ":", BLOCO, ";" ;
DECLARACAO_SIMPLES = IDENTIFICADOR, "(", [ ARGUMENTOS ], ")", ":", VALOR, ";" ;
PROPRIEDADE        = IDENTIFICADOR, ":", VALOR, ";" ;
ARGUMENTOS         = ARGUMENTO, { ",", ARGUMENTO } ;
ARGUMENTO          = VALOR | IDENTIFICADOR, ":", VALOR ;

IMPORTACAO         = "importar", "(", TEXTO, ")", ";" ;
EXPORTACAO         = "exportar", "(", ALVO_EXPORTACAO, ")", ";" ;
ALVO_EXPORTACAO     = [ "@" ], IDENTIFICADOR, { ".", IDENTIFICADOR } ;

VALOR              = TEXTO | NUMERO_UNIDADE | NUMERO | BOOLEANO | NULO
                   | LISTA | REFERENCIA | CHAMADA | IDENTIFICADOR ;
LISTA              = "[", [ VALOR, { ",", VALOR } ], "]" ;
CHAMADA            = IDENTIFICADOR, "(", [ ARGUMENTOS ], ")" ;
REFERENCIA         = "@", IDENTIFICADOR, { ".", IDENTIFICADOR } ;
NUMERO_UNIDADE     = NUMERO, ("dp" | "%" | "fr" | "ms" | "s" | "deg") ;

IDENTIFICADOR      = (LETRA | "_"), { LETRA | DIGITO | "_" | "-" } ;
NUMERO             = [ "-" ], DIGITO, { DIGITO }, [ ".", DIGITO, { DIGITO } ] ;
BOOLEANO           = "verdadeiro" | "falso" ;
NULO               = "nulo" ;
TEXTO              = '"', { CARACTERE | ESCAPE }, '"' ;
ESCAPE             = "\\", ("n" | "r" | "t" | '"' | "\\") ;
```

## Regras léxicas

- A comparação de palavras reservadas é case-sensitive.
- Identificadores aceitam letras Unicode, dígitos após o primeiro caractere, sublinhado e hífen.
- Strings são delimitadas por aspas duplas. Escapes válidos: `\\n`, `\\r`, `\\t`, `\\"` e `\\\\`.
- Comentários de linha usam `//`; comentários de bloco usam `/* ... */`, não são aninháveis e precisam ser encerrados.
- O Lexer registra linha, coluna e deslocamento em bytes UTF-8.
- Referências começam com `@`; seus segmentos são separados por ponto.
- Todo item simples e todo bloco termina com `;`.
- Os números reconhecem sufixos `dp`, `%`, `fr`, `ms`, `s` e `deg` (este último para ângulos em valores gráficos).

## Raízes e contextos

- `programa-base`: declara `arquivo`, `visual` e `versao`.
- `visual`: declara `tokens`, `tema`, `estilo`, `regra`, `animacao`, `transicao`, `adaptacao` e `namespace`.
- `tokens`, `tema` e `namespace` aceitam nomes de valores definidos pelo projeto.
- `estilo`, `regra`, `estado`, `quadro`, `faixa` e `aplicar` validam propriedades pelo catálogo.
- `importar("arquivo.nsl");` carrega um módulo relativo ao arquivo atual.
- `exportar(estilo.nome);` exporta uma referência declarada no módulo; a forma `exportar(@estilo.nome);` também é aceita.
- No manifesto `programa-base`, `arquivo(...)` identifica o arquivo NML e cada declaração `visual(...)` identifica um arquivo NSL. Mais de um arquivo visual é permitido; somente arquivos declarados ou importados são carregados.
- Os aliases `arq(...)` e `vers(...)` são normalizados pelo parser para `arquivo(...)` e `versao(...)`.

## Tipos

| Tipo | Representação aceita |
|---|---|
| `numero` | inteiro ou decimal |
| `texto` | string |
| `booleano` | `verdadeiro` ou `falso` |
| `cor` | string de cor ou referência |
| `dimensao` | número com unidade, valor especial ou lista dimensional |
| `tempo` | número com `ms` ou `s` |
| `lista` | lista ordenada |
| `referencia` | referência `@...` |
| `enum` | identificador ou string |
| `gradiente` | chamada de função, como `linear(...)` |
| `nulo` | `nulo` |

Valores especiais reconhecidos: `automatico`, `minimo`, `maximo`, `preencher`, `verdadeiro`, `falso` e `nulo`.

## Terminadores e erros

Declarações de bloco usam `};`. Declarações simples, propriedades, importações e exportações usam `;`. Um bloco vazio é sintaticamente válido. Identificadores de declaração e propriedades duplicados no mesmo escopo são erros semânticos.
