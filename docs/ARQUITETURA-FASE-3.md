# Arquitetura executável — Fase 3

## Objetivo

Transformar o resultado da Fase 2 em uma representação de execução versionada, associada aos elementos da NML e consumida por backends de layout e renderização. A NSL continua responsável pela descrição e resolução de estilos; a NML continua responsável pela estrutura e pelo runtime da interface.

## Style-IR v2

O núcleo em `source/nsl_style_ir.nbx` mantém uma IR independente da AST e dos backends:

- `StyleIRNode`: identidade da entrada de estilo, ID numérico do elemento NML, tipo, referência e faixa contígua de propriedades.
- `StyleIRProperty`: nome, tipo do valor, valor resolvido, prioridade, origem e linha de origem.
- `StyleIRDocument`: versão do contrato, tabela de nós, tabela contígua de propriedades e diagnósticos.
- Builder-base: `nsl_style_ir_compilar`.
- Validador-base: `nsl_style_ir_validar`.

O módulo `source/nsl_style_ir_tables.nbx` implementa as doze tabelas especializadas independentes:

| Tabela | Conteúdo tipado |
|---|---|
| Cores | ARGB normalizado em `u32` |
| Dimensões | magnitude `d64` e unidade separada |
| Tokens | IDs numéricos contíguos, nome e valor |
| Regras | prioridade e origem |
| Layouts | propriedade e valor resolvido |
| Tipografia | família, tamanho, peso, alinhamento e demais propriedades tipográficas |
| Animações | parâmetros e propriedades da timeline |
| Estados | estado, propriedade e valor |
| Adaptações | breakpoint/adaptação, propriedade e valor |
| Referências | destino referenciado |
| Módulos | nome e origem do módulo |
| Recursos | nome e referência do recurso |

`nsl_ir_tabelas_compilar_com_tabelas_ast` combina propriedades resolvidas com metadados extraídos da AST. O validador verifica índices, IDs de tokens contíguos, dimensões numéricas finitas, unidades, prioridades e referências. Os registros especializados são mantidos em listas contíguas e referenciam numericamente as tabelas-base.

### Formato serializado

A versão 2 preserva os registros-base `N` e `P` e acrescenta registros especializados:

- `C`: cor ARGB;
- `D`: magnitude textual canônica e unidade, reconstruindo `d64` na leitura;
- `T`: ID numérico, nome e valor do token;
- `R`: prioridade e origem da regra;
- `L`, `Y`, `A`: layout, tipografia e animação;
- `S`, `B`: estados e adaptações;
- `F`, `M`, `Q`: referências, módulos e recursos;
- `X|END|...`: rodapé com a contagem de registros especializados.

O parser valida a quantidade de campos por registro. O formato v1 continua disponível por compatibilidade; a CLI mantém `nsl emit-ir` para v1 e `nsl emit-ir-v2` para v2.

## Contrato com NML

`docs/CONTRATO-NSL-NML.md` define o formato compartilhado. O adaptador `source/nsl_nml_adapter.nbx` normaliza nomes de propriedades para o vocabulário visual consumido pela NML.

A NML aceita Style-IR v1 e v2. O leitor valida cabeçalho, nós, propriedades, registros especializados e rodapé. O layout associa propriedades pelo ID determinístico do elemento e aplica os valores-base antes do cálculo de layout. O rasterizador CPU da NML continua sendo um backend funcional independente dos motores nativos.

O teste de integração verifica cor, raio, largura e altura recebidos da Style-IR v2. A suíte NML compila e executa em C11.

## Runtime

O módulo `source/nsl_style_runtime.nbx` implementa:

- compilação de estilos por elemento com tema, viewport e estados ativos;
- recomposição após mudanças de largura, altura, orientação ou densidade;
- atualização de estados visuais sem alterar a árvore NML;
- compilação de declarações de animação em timelines;
- criação de transições por comparação de propriedades entre documentos;
- avanço temporal com atraso, duração, repetição e direção alternada;
- aplicação de frames sobre a Style-IR;
- serialização do resultado para atualização da NML.

O runtime de estilos não executa lógica de negócio nem handlers da NML.

## Motores nativos e ABI

A ponte nativa está organizada em três camadas:

1. `native/taffy`: adaptador Rust compilado como biblioteca dinâmica e exportado por ABI C para o motor Taffy.
2. `native/graphics_bridge.cpp`: ponte C++ para HarfBuzz e Skia.
3. `source/nsl_native_engines.nbx`: fachada tipada NSL sobre as APIs de sistema do Nebula.

As APIs `nsl_taffy_compute`, `nsl_harfbuzz_shape`, `nsl_skia_render_rect`, `nsl_skia_gpu_render_rect` e as variantes de renderização de glifos atravessam a ABI C. As listas Nebula são verificadas quanto a capacidade, tamanho de elemento e limites antes do acesso nativo.

- **Taffy:** calcula hierarquias pai/filho, Flexbox em linha/coluna e Grid de duas colunas, com dimensões explícitas e gap.
- **HarfBuzz:** faz shaping UTF-8 e produz IDs de glifos, clusters, avanços e offsets em unidades 26.6.
- **Skia CPU:** rasteriza retângulos e runs de glifos em superfície raster.
- **Skia GPU:** usa Ganesh/OpenGL com contexto EGL e interface GL montada por carregamento de funções.

O compilador Nebula permanece self-hosted em `.nbx`. O adaptador Rust é a camada de interoperabilidade necessária para consumir Taffy, que é uma biblioteca Rust; a ponte C++ conecta HarfBuzz e Skia.

## Pipeline executável

```text
NSL source
  -> Style-AST
  -> análise semântica + cascata
  -> Style-IR v2 (nós/propriedades + 12 tabelas)
  -> serialização
  -> leitor NML v1/v2
  -> associação por ID do elemento
  -> layout e rasterizador CPU NML

Style-IR v2 + dados de layout/texto
  -> ABI C do Nebula
  -> Taffy
  -> HarfBuzz
  -> Skia CPU ou GPU
  -> pixels renderizados
```

## Testes e CI

- `tests/run-phase3.nbx`: tabelas especializadas, builder AST, validação, round-trip v2, adaptador NML, viewport, estados, responsividade, animações e transições.
- NML: teste de consumo v2, aplicação de cor/raio/dimensões, cálculo de layout e rasterização.
- `native/tests/test_native.cpp`: testes dos motores nativos.
- `native/tests/test_nsl_pipeline.cpp`: lê Style-IR v2, calcula layout com Taffy, modela texto com HarfBuzz e renderiza formas/glifos com Skia CPU/GPU.
- `tests/native-engines.nbx`: invoca os motores pela ABI de sistema do Nebula, incluindo Flexbox, Grid, shaping e renderização.
- `bash native/build-and-test.sh`: compila o adaptador Taffy, liga HarfBuzz/Skia e executa os testes nativos e FFI.
- CI constrói o compilador Nebula a partir do Stage2, valida as fontes, executa as três suítes NSL, gera a Style-IR pela CLI, compara fixtures NSL/NML e executa a suíte NML.

## Limites conhecidos

- O teste GPU do CI usa EGL/OpenGL headless com Mesa; pode usar llvmpipe. Isso valida o backend Skia GPU/API, mas não certifica aceleração em uma GPU física específica.
- O adaptador Taffy expõe atualmente Flexbox em linha/coluna, Grid de duas colunas, dimensões explícitas e gap; o modelo Taffy completo não está exposto campo a campo pela ABI.
- Para compilar localmente as APIs nativas, é necessário um compilador Nebula construído a partir do `main` atual. Binários pré-compilados mais antigos podem não conter as novas APIs `nsl_*`.
- A integração com ZenithOS continua sendo responsabilidade do backend NML/plataforma.
