# Catálogo de propriedades — Fase 1

O catálogo executável está em `source/nsl_catalog.nbx`. Cada entrada associa um nome a um tipo e ao contexto em que pode ser declarado. Propriedades desconhecidas em blocos tipados produzem `NSL-S002`; valores incompatíveis produzem `NSL-S003`.

| Propriedade | Tipo | Contexto |
|---|---|---|
| `arquivo`, `visual` | texto | `programa-base` |
| `versao` | numero | `programa-base` |
| `fundo_app`, `fundo_cartao`, `texto_principal` | cor | tema |
| `fundo`, `cor`, `cor_texto`, `cor_fundo`, `cor_borda`, `cor_sombra`, `cor_destaque`, `cor_texto_secundario`, `cor_foco` | cor | estilo e tema |
| `fundo_gradiente` | gradiente | estilo |
| `modo_layout`, `direcao`, `alinhar_itens`, `alinhar_conteudo`, `distribuir`, `alinhamento_horizontal`, `alinhamento_vertical` | enum | estilo |
| `espacamento`, `margem`, `preenchimento`, `largura`, `altura`, `largura_minima`, `largura_maxima`, `altura_minima`, `altura_maxima`, `base_flexivel` | dimensao | estilo |
| `espacamento_colunas`, `espacamento_linhas` | dimensao | estilo |
| `colunas`, `linhas` | lista | estilo |
| `quebra_linha`, `visivel` | booleano | estilo |
| `crescimento`, `reducao`, `opacidade`, `escala`, `rotacao`, `peso_fonte`, `altura_linha`, `linhas_maximas` | numero | estilo |
| `posicionamento`, `overflow`, `estilo_fonte`, `alinhamento_texto`, `decoracao_texto`, `quebra_texto`, `borda_estilo`, `recorte` | enum | estilo |
| `orientacao` | enum | adaptação |
| `familia_fonte` | texto | estilo |
| `tamanho_fonte`, `espacamento_letras`, `espacamento_palavras` | dimensao | estilo |
| `raio`, `borda_largura`, `espessura_borda`, `sombra_x`, `sombra_y`, `sombra_desfoque`, `sombra_expansao`, `deslocamento_x`, `deslocamento_y` | dimensao | estilo |
| `borda_cor`, `sombra_cor` | cor | estilo |
| `mascara`, `herda` | referencia | estilo |
| `duracao`, `atraso` | tempo | animação |
| `repeticoes` | numero | animação |
| `curva` | enum | animação |
| `propriedades` | lista | transição |
| `largura_minima_tela`, `largura_maxima_tela`, `altura_minima_tela`, `altura_maxima_tela`, `densidade_minima`, `densidade_maxima` | dimensão/número | adaptação |

Unidades dimensionais aceitas nesta fase: `dp`, `%` e `fr`. Unidades de tempo: `ms` e `s`. O scanner também reconhece ângulos em `deg` para argumentos de gradiente.

Valores enum são validados por propriedade. Entre os conjuntos suportados estão: layout (`flex`, `grade`); direção (`linha`, `coluna`, `linha_reversa`, `coluna_reversa`); alinhamento (`inicio`, `centro`, `fim`, `esticar`, `base`); posicionamento (`normal`, `relativo`, `absoluto`); overflow (`visivel`, `oculto`, `rolagem`, `automatico`); orientação (`retrato`, `paisagem`); e alinhamento de texto (`esquerda`, `centro`, `direita`, `justificado`).

Em `tokens`, os nomes e valores são definidos pelo usuário, mas referências e dependências circulares são verificadas. Em `tema`, os valores passam pelo catálogo tipado. `namespace` aceita declarações aninhadas e rejeita propriedades diretas. Os arquivos do manifesto são resolvidos relativamente ao manifesto e não podem escapar da raiz do projeto.
