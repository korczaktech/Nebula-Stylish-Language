# Arquitetura executável — Fase 2

A Fase 2 implementa o sistema declarativo e a resolução estática de estilos. Ela não calcula layout físico, não gera Style-IR, não associa a árvore estrutural da NML e não renderiza pixels. Esses itens permanecem na Fase 3.

## Modelo e composição

O módulo `source/nsl_style_engine.nbx` implementa:

- `StyleProperty`: propriedade normalizada com valor, origem e prioridade.
- `StyleSet`: conjunto de propriedades já composto.
- `nsl_style_declaracao`: extrai propriedades de um bloco.
- `nsl_style_mesclar`: normaliza propriedades repetidas e mantém o valor de maior prioridade.
- `nsl_style_prioridade`: ordem oficial: ambiente (0), global (1), tipo (2), reutilizável (3), referência direta (4), responsivo (5), estado (6).
- `nsl_style_resolver` e `nsl_style_resolver_referencia`: herança reutilizável e referências qualificadas em namespaces.
- `nsl_style_resolver_cascata`: compõe ambiente, global, tipo, reutilizável, regra direta, faixa selecionada e estado.
- `nsl_style_resolver_cascata_estados`: aplica vários estados simultâneos em ordem oficial.
- `nsl_style_resolver_ambiente`: seleciona automaticamente uma faixa por largura, altura, orientação e densidade.
- `nsl_style_resolver_projeto_cascata` e `nsl_style_resolver_projeto_ambiente`: executam a resolução sobre as unidades carregadas pelo gerenciador de módulos.
- `nsl_style_resolver_tema`: resolve valores de estilos para o tema selecionado.
- `nsl_animacao_resolver` e `nsl_transicao_resolver`: retornam definições estáticas com referências de tokens resolvidas.

A composição é independente da ordem textual das camadas. Conflitos entre declarações de regra com a mesma referência são rejeitados semanticamente. Quando mais de uma faixa corresponde ao ambiente, a faixa com mais condições é escolhida; empates mantêm a primeira faixa declarada.

## Tokens, temas e valores visuais

- Tokens são referências estáticas e possuem detecção de dependência circular.
- Temas podem sobrescrever tokens declarados.
- Referências locais e referências exportadas por módulos são verificadas.
- Cores hexadecimais, RGB e RGBA são validadas, incluindo limites dos canais e alpha.
- Gradientes lineares e radiais validam direção, paradas de cor e posições percentuais em ordem crescente.
- Valores dimensionais, tempos, enumerações e listas são verificados pelo catálogo tipado.

## Layout, tipografia e acabamento visual

O catálogo e a análise semântica cobrem as propriedades de Flexbox, Grid, dimensionamento, posicionamento, overflow, tipografia, bordas, sombras, recortes e transformações.

O Grid valida trilhas `dp`, `%`, `fr`, palavras dimensionais e chamadas `minmax`. A NSL apenas descreve e valida essas configurações nesta fase; o cálculo efetivo de Flexbox/Grid pertence ao motor integrado na Fase 3.

A validação numérica restringe opacidade, dimensões não negativas, peso tipográfico, altura de linha, escala, repetição e duração. As propriedades de keyframes e transições são limitadas à lista de propriedades interpoláveis.

## Estados, animações e transições

Estados reconhecidos: `normal`, `ativo`, `selecionado`, `sobreposto`, `foco`, `pressionado` e `desabilitado`.

Quando vários estados estão ativos, a precedência aplicada é:

1. normal
2. ativo
3. selecionado
4. sobreposto
5. foco
6. pressionado
7. desabilitado

O último estado aplicável vence conflitos de propriedade. A NSL resolve as definições estáticas; detecção de interação, interpolação, interrupção, reversão e ciclo de execução pertencem ao ambiente da Fase 3.

Keyframes exigem percentuais de 0% a 100%. Animações exigem duração. Transições exigem duração e lista de propriedades interpoláveis. Repetições não podem ser negativas.

## Responsividade

As faixas podem definir limites de largura, altura, orientação e densidade. Limites dimensionais usam `dp`; faixas com limites contraditórios são rejeitadas. A seleção recebe as métricas do ambiente e escolhe a faixa compatível de maior especificidade. A alteração de viewport e a invalidação seletiva em runtime pertencem à Fase 3.

## Módulos e namespaces

A resolução de projeto compõe as unidades carregadas pelo `ModuleProject`, permitindo que estilos do arquivo de entrada utilizem tokens exportados por módulos importados. Estilos reutilizáveis podem ser localizados por referências qualificadas de namespace. Ciclos de herança são rejeitados também dentro de namespaces.

## Testes e CI

`tests/run.nbx` e `tests/run-phase2.nbx` contêm suítes separadas de conformidade para parser, semântica, módulos, namespaces, tokens, temas, cascata, estados simultâneos, responsividade, cores, gradientes, Grid, tipografia, animações e transições.

O workflow `.github/workflows/ci.yml` instala o Nebula, valida os módulos centrais, executa a suíte e valida um projeto com importações. A conclusão da fase depende de uma execução verde no GitHub Actions sobre o commit final.

## Limites deliberados da Fase 2

Não fazem parte desta fase: Style-IR, serialização binária, contrato com NML, Taffy, HarfBuzz, Skia, adaptadores gráficos, renderização CPU/GPU, cálculo real de layout, ciclo de vida visual em runtime e execução temporal de animações.
