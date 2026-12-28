# Catálogo de propriedades — Fase 1

O catálogo executável está em `source/nsl_catalog.nbx`. Cada entrada associa um nome a um tipo e contexto permitido.

| Propriedade | Tipo | Contexto |
|---|---|---|
| arquivo, visual | texto | programa-base |
| versao | numero | programa-base |
| modo_layout, direcao, alinhamento, distribuir | enum | estilo |
| espacamento, margem, preenchimento, largura, altura | dimensao | estilo |
| largura_minima, largura_maxima, altura_minima, altura_maxima | dimensao | estilo |
| colunas, linhas | lista | estilo |
| quebra_linha | booleano | estilo |
| crescimento, reducao, escala, opacidade, rotacao | numero | estilo |
| familia_fonte | texto | estilo |
| tamanho_fonte, espacamento_letras, espacamento_palavras | dimensao | estilo |
| peso_fonte, altura_linha, linhas_maximas | numero | estilo |
| alinhamento_texto, decoracao_texto, quebra_texto | enum | estilo |
| fundo, cor, cor_texto, borda_cor, sombra_cor | cor | estilo |
| fundo_gradiente | gradiente | estilo |
| raio, borda_largura, sombra_x, sombra_y, sombra_desfoque, sombra_expansao | dimensao | estilo |
| borda_estilo, recorte | enum | estilo |
| mascara, herda | referencia | estilo |
| deslocamento_x, deslocamento_y | dimensao | estilo |
| duracao, atraso | tempo | animacao |
| repeticoes | numero | animacao |
| curva | enum | animacao |
| propriedades | lista | transicao |

Em `tokens`, `tema` e `namespace`, os nomes de propriedades são definidos pelo usuário e seus valores ainda passam pela validação estrutural e de referência. Propriedades desconhecidas em blocos de estilo tipados produzem `NSL-S002`.
