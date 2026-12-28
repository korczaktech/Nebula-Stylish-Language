# Arquitetura executável — Fase 3

## Objetivo

Transformar o resultado estático da Fase 2 em uma representação de execução versionada, associada a elementos da NML e consumida pelo pipeline visual. A NSL continua responsável por estilos; a NML continua responsável por estrutura, runtime e apresentação.

## Style-IR

O módulo `source/nsl_style_ir.nbx` implementa uma IR independente da AST e do backend:

- `StyleIRNode`: identidade da entrada de estilo, ID numérico do elemento NML, tipo, referência e faixa contígua de propriedades.
- `StyleIRProperty`: nome, tipo do valor, valor resolvido, prioridade, origem e linha de origem.
- `StyleIRDocument`: versão do contrato, tabela de nós, tabela contígua de propriedades e diagnósticos.
- Builder: `nsl_style_ir_compilar`.
- Validador: `nsl_style_ir_validar`.
- Serialização: `nsl_style_ir_serializar`.
- Desserialização: `nsl_style_ir_desserializar`.

A implementação atual mantém tabelas contíguas de nós e propriedades, com valores compostos preservados em formato canônico. Ainda não materializa todas as tabelas especializadas exigidas pela especificação v2.0 (cores, dimensões, tokens, layouts, tipografia, animações, estados, adaptações, referências, módulos e recursos); essa etapa permanece pendente.\n\nO contrato v1 usa registros textuais versionados. Campos com separadores, percentuais, barras e quebras de linha são escapados. Os limites atuais são 250.000 nós e 1.000.000 de propriedades. A validação verifica versão, identidade, duplicidade, tipo de valor, prioridade, associação de propriedade ao nó e limites de cada faixa contígua. O validador especializado também confere índices, unidades, cores normalizadas e prioridades.

## Contrato com NML

O documento `docs/CONTRATO-NSL-NML.md` define o formato compartilhado. O adaptador `source/nsl_nml_adapter.nbx` normaliza nomes de propriedades para o vocabulário visual consumido pela NML. A CLI oferece `nsl emit-ir` para compilar um elemento, resolver seu estilo e exportar o documento serializado para stdout.

Na NML, `nml_external_style_desserializar` lê a Style-IR v1 e valida cabeçalho, registros, referências e contagens. `nml_layout_calcular_ir_com_estilos` associa cada propriedade ao ID determinístico do elemento NML e aplica o estilo antes do cálculo de layout. O layout resultante segue para o rasterizador já existente.

## Runtime

O módulo `source/nsl_style_runtime.nbx` implementa:

- compilação de estilos por elemento com tema, viewport e estados ativos;
- recomposição após mudanças de largura, altura, orientação ou densidade;
- atualização de estados visuais sem alterar a árvore NML;
- compilação de declarações `animacao` em timelines;
- criação de transições entre dois documentos Style-IR por comparação de propriedades;
- avanço temporal com atraso, duração, repetição e direção alternada;
- aplicação de frames sobre a Style-IR, mantendo as tabelas contíguas;
- serialização do resultado para atualização da NML.

O runtime não executa lógica de negócio nem handlers NML.

## Engines e adaptadores

O backend integrado desta entrega é o pipeline nativo existente da NML: cálculo de layout e rasterização por CPU. O contrato Style-IR não contém objetos de janela, DOM, HTML ou CSS.

Taffy, HarfBuzz e Skia permanecem engines substituíveis por adaptadores do hospedeiro; esta implementação não os incorpora como dependências binárias nem afirma aceleração GPU. A linguagem Nebula ainda não oferece ABI/FFI para ligar essas bibliotecas externas de forma nativa. O contrato de integração permite que esses backends sejam ligados sem alterar a gramática, a AST ou a Style-IR.

## Pipeline

```text
NSL source
  -> Style-AST
  -> semantic analysis + cascade
  -> Style-IR v1
  -> serialization
  -> NML Style-IR reader
  -> element/style association
  -> NML layout
  -> NML CPU rasterizer
  -> platform presentation adapter
```

## Testes

- `tests/run-phase3.nbx`: builder-base, doze tabelas especializadas, validação, round-trip da IR-base, adaptador NML, viewport, estados e animações.
- NML: teste ponta a ponta cria uma Style-IR serializada, associa a cor ao ID do botão, executa layout e confirma que o pixel chega ao rasterizador.
- CI da NSL valida os módulos de IR/runtime/adaptador, executa as três suítes, gera a Style-IR pela CLI, compara os fixtures dos dois repositórios e executa os testes NML com o documento gerado.
- CI da NML valida a implementação, gera o executor C11 de testes e executa a suíte de layout/renderização.

## Limites explícitos

A integração CPU com o layout e rasterizador da NML está ativa. A GPU e os binários Taffy/HarfBuzz/Skia não são ligados nesta fase porque o backend gráfico atual da NML é próprio e não expõe ABI compatível com esses motores. Não declarar esses motores como ativos até existir e passar um adaptador nativo real. A integração com ZenithOS continua sendo responsabilidade do backend NML/plataforma.
