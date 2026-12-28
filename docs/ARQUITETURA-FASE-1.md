# Arquitetura do compilador NSL — Fase 1

## Pipeline

```text
arquivo .nsl
   |
   v
scanner / Lexer
   |
   v
tokens com spans de origem
   |
   v
parser
   |
   v
Style-AST
   |
   v
resolução do grafo de módulos
   |
   v
análise semântica
   |
   v
diagnósticos estruturados
```

## Módulos Nebula

Os módulos executáveis ficam diretamente em `source/` e usam prefixo `nsl_`. Essa disposição é intencional: o carregador de módulos do Nebula resolve imports a partir do diretório do arquivo e do diretório `source/`; manter os módulos NSL como irmãos permite resolver todos os módulos próprios sem alterar o compilador Nebula. As operações de texto, caminho e I/O usam os módulos oficiais `runtime_texto` e `sistema`, fornecidos por um submódulo Git do repositório Nebula fixado em commit. Os caminhos em `source/` são links simbólicos; o conteúdo da biblioteca não é copiado nem redistribuído neste repositório.

- `nsl_tokens.nbx`: categorias de token, intervalos e construtores.
- `nsl_scanner.nbx`: UTF-8, comentários, strings, números, unidades, referências e pontuação.
- `nsl_ast.nbx`: Style-AST, valores, declarações, propriedades e spans.
- `nsl_parser.nbx`: documento raiz, blocos, declarações, listas, chamadas e referências.
- `nsl_catalog.nbx`: catálogo de declarações e propriedades tipadas.
- `nsl_semantic.nbx`: contextos, duplicações, assinaturas, tipos e referências.
- `nsl_diagnostics.nbx`: códigos, severidade e formatação.
- `nsl_modules.nbx` e `nsl_module_loader.nbx`: símbolos, namespaces, importações, exportações, caminhos relativos, ciclos e limites. O carregador registra o arquivo NML e todos os arquivos visuais declarados pelo manifesto, sem incorporar arquivos não declarados. O `ModuleGraph` mantém símbolos privados/públicos, arestas de importação e referências exportadas; o `ModuleProject` expõe esse grafo junto às listas de arquivos.
- `nsl_main.nbx`: CLI `tokens`, `parse` e `check`.

## Style-AST

A AST separa cinco categorias de item: bloco, declaração simples, propriedade, importação e exportação. Valores são tipados como texto, número, booleano, nulo, identificador, referência, lista ou chamada. Cada token e nó mantém intervalos de origem completos, incluindo os terminadores, para diagnóstico.

## Sistema semântico

O catálogo define tipos esperados por propriedade e o contexto em que podem aparecer. A análise verifica:

- raiz e declarações permitidas;
- quantidade de argumentos de declarações;
- propriedades desconhecidas e tipos incompatíveis;
- propriedades e declarações duplicadas;
- referências internas a tokens, temas, estilos, regras e namespaces;
- aliases `arq`/`vers` normalizados para `arquivo`/`versao`;
- carregamento de múltiplos arquivos visuais declarados e validação de existência/escopo dos caminhos;
- existência das referências explicitamente exportadas;
- caminhos de importação relativos, arquivos ausentes, ciclos e escapes da raiz do projeto.

Referências a elementos NML, como `@botao.confirmar`, permanecem referências externas. A resolução contra a árvore real do NML pertence ao contrato de integração da Fase 3.

## Limites explícitos desta fase

A Fase 1 não gera Style-IR, não calcula precedência ou herança, não aplica temas, não resolve breakpoints, não calcula Flexbox/Grid, não faz shaping tipográfico e não renderiza. Esses recursos pertencem às fases seguintes do roadmap.
