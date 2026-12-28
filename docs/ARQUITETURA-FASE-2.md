# Arquitetura executável — Fase 2

A Fase 2 entrega um sistema declarativo de estilização independente de backend gráfico. Ela não gera Style-IR, não associa estilos a nós da NML e não renderiza pixels; esses contratos pertencem à Fase 3.

## Núcleo executável

O módulo `source/nsl_style_engine.nbx` concentra as operações de resolução estática:

- `StyleProperty`: propriedade normalizada com valor, origem e nível de precedência.
- `StyleSet`: conjunto de propriedades resolvidas.
- `nsl_style_declaracao`: extrai propriedades de uma declaração de estilo ou regra.
- `nsl_style_mesclar`: combina camadas por nome de propriedade e precedência numérica.
- `nsl_style_prioridade`: retorna a ordem oficial: ambiente (0), global (1), tipo (2), reutilizável (3), referência direta (4), responsivo (5), estado (6).
- `nsl_style_resolver`: resolve herança de estilos reutilizáveis.
- `nsl_valor_resolver`: resolve referências de tokens.
- `nsl_valor_resolver_tema`: resolve tokens e referências `@tema.*` para o tema ativo.
- `nsl_tema_existe`: valida a seleção do tema antes da resolução.

Temas podem sobrescrever tokens autorizados por meio de blocos `tokens(nome)` internos ao tema. A resolução prioriza a sobrescrita do tema ativo e recorre ao token-base quando não existe sobrescrita.

A resolução possui limite defensivo de profundidade para referências. A análise semântica rejeita ciclos de tokens e, nesta fase, também ciclos de herança.

## Sistemas declarativos cobertos

- Tokens e referências; temas nomeados (incluindo claro e escuro); cores hexadecimais e chamadas RGB/RGBA.
- Gradientes lineares e radiais reconhecidos como valores tipados.
- Estilos reutilizáveis, herança e composição determinística de camadas.
- Flexbox e Grid, dimensões, posicionamento e overflow pelo catálogo tipado.
- Faixas responsivas declaradas por adaptações.
- Tipografia, alinhamento, decoração, quebra e espaçamento de texto.
- Bordas, raios, sombras, recortes, máscaras e transformações 2D.
- Estados visuais oficiais, keyframes, curvas, repetição, atraso e transições.

A NSL descreve esses recursos e os valida; o cálculo de layout, shaping tipográfico, interpolação em tempo real e renderização permanecem no escopo da Fase 3.

## Testes automatizados

`tests/run.nbx` cobre resolução de tokens e temas, herança, precedência, Flexbox, Grid, dimensões, transformações, bordas, sombras, estados, animações, transições, responsividade e rejeição de ciclos/estados inválidos.

O workflow `.github/workflows/ci.yml` executa a suíte em cada push para `main`, em pull requests e manualmente por `workflow_dispatch`. A suíte exige um resumo de sucesso e falha quando qualquer verificação reprova.
