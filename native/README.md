# Motores nativos da NSL

Este diretório contém a camada ABI que conecta a NSL aos motores nativos.

## Arquitetura

- **Taffy**: crate Rust compilado como biblioteca dinâmica com funções `extern "C"`. O adaptador recebe uma lista plana de nós com índice do pai, display flex/grid, direção, largura, altura e gap; devolve caixas calculadas.
- **HarfBuzz**: faz shaping UTF-8 e retorna IDs de glifos, clusters e avanços/offsets em unidades 26.6.
- **Skia CPU**: rasteriza retângulos e runs de glifos em uma superfície raster.
- **Skia GPU**: usa Ganesh/OpenGL com contexto EGL, inclusive em execução headless.

A ponte C++ valida tamanhos, capacidades, dimensões e valores antes de atravessar a ABI. As listas Nebula e `NslNebulaList` compartilham o mesmo layout C; `NslTaffyNode`, `NslTaffyLayout` e `NslGlyph` têm estruturas `repr(C)` equivalentes.

A API de sistema está em `source/Nebula/source/sistema.nbx`; a fachada tipada consumida por código NSL está em `source/nsl_native_engines.nbx`.

## Testes

Para execução local, use o compilador Nebula construído a partir do `main` atual; binários de versões anteriores podem não conter as novas APIs `nsl_*` de sistema. O CI constrói esse compilador com Stage2 antes dos testes.

Execute na raiz do repositório:

```sh
bash native/build-and-test.sh
```

Dependências de desenvolvimento: Rust/Cargo, C/C++, `pkg-config`, HarfBuzz, Skia com Ganesh/OpenGL, FontConfig, FreeType, EGL e OpenGL.

O CI executa a rota GPU por EGL/OpenGL em modo headless com Mesa. Nesse ambiente o driver pode ser llvmpipe (renderização por software); isso valida o backend GPU/API sem afirmar que a máquina de CI possui uma GPU física. Em produção, EGL/Skia usa o driver disponível no sistema.

## Limites explícitos do adaptador Taffy

A ABI atual cobre hierarquia pai/filho, Flexbox em linha/coluna, Grid de duas colunas fracionárias, dimensões explícitas e gap. O modelo Taffy completo continua disponível na biblioteca Rust; novos campos podem ser adicionados ao contrato ABI sem alterar o formato serializado da Style-IR.
