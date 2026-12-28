# Nebula Stylish Language (NSL)

Compilador da linguagem declarativa de estilização da Korczak Technologies.

- Implementação: Nebula (`.nbx`)
- Fontes da linguagem: `.nsl`
- Especificação de linguagem: v2.0
- Fase atual: **Fase 4 — consolidação e maturidade**

A NSL controla exclusivamente a apresentação visual. Estrutura, componentes, lógica, eventos e reatividade pertencem à NML. O núcleo da NSL não depende de DOM, CSS ou APIs gráficas.

## Dependência do Nebula

O repositório usa a biblioteca padrão oficial do Nebula como submódulo Git fixado no commit que contém a ABI C/FFI dos motores NSL. Os arquivos `runtime_texto.nbx` e `sistema.nbx` em `source/` são links simbólicos para esse submódulo; o código da biblioteca não é copiado para este repositório.

Clone com os submódulos:

```sh
git clone --recurse-submodules https://github.com/korczaktech/Nebula-Stylish-Language.git
```

Se o repositório já foi clonado:

```sh
git submodule update --init --recursive
```

## Compilador

Os módulos do compilador estão em `source/nsl_*.nbx`. O ponto de entrada é `source/nsl_main.nbx`.

```sh
nebula run source/nsl_main.nbx tokens tema.nsl
nebula run source/nsl_main.nbx parse tema.nsl
nebula run source/nsl_main.nbx check tema.nsl
nebula run source/nsl_main.nbx resolve tema.nsl cartao escuro
nebula run source/nsl_main.nbx emit-ir tema.nsl cartao 42 botao - - 800 600 paisagem 1000
nebula run source/nsl_main.nbx emit-ir-v2 tema.nsl cartao 42 botao - - 800 600 paisagem 1000
```

## Testes

```sh
nebula run tests/run.nbx
nebula run tests/run-phase2.nbx
nebula run tests/run-phase3.nbx
nebula run tests/run-phase4.nbx
bash native/build-and-test.sh
```

As suítes separadas mantêm o limite de passos do interpretador sob controle. Elas incluem análise léxica/sintática, tipagem e contextos, módulos e namespaces, referências e ciclos, resolução de tokens/temas, herança, precedência, Flexbox/Grid, responsividade, tipografia, transformações, bordas, sombras, estados, animações e transições.

## Documentação

- [Arquitetura da Fase 2](docs/ARQUITETURA-FASE-2.md)
- [Arquitetura da Fase 3](docs/ARQUITETURA-FASE-3.md)
- [Arquitetura da Fase 4](docs/ARQUITETURA-FASE-4.md)
- [Contrato NSL–NML Style-IR v2](docs/CONTRATO-NSL-NML.md)
- [Integração do ecossistema](docs/INTEGRACAO-ECOSSISTEMA.md)
- [Motores nativos e ABI](native/README.md)
- [Gramática formal](docs/GRAMATICA-NSL-FASE-1.md)
- [Arquitetura da Fase 1](docs/ARQUITETURA-FASE-1.md)
- [Catálogo de propriedades](docs/PROPRIEDADES-FASE-1.md)
- [Roadmap NSL](docs/ROADMAP.md)
- [Changelog](CHANGELOG.md)
- [Versão estável](VERSION)

A Fase 3 está concluída: Style-IR v2 com doze tabelas especializadas tipadas, builder AST, validação e round-trip versionado; compatibilidade NML v1/v2; runtime de estados, viewport, responsividade, animações e transições; ABI C/FFI no Nebula; integração testada com Taffy, HarfBuzz e Skia CPU/GPU. O pipeline nativo executa Style-IR v2 → Taffy → HarfBuzz → Skia. Consulte `docs/ARQUITETURA-FASE-3.md` e `native/README.md` para limites do adaptador e dependências.


## Consolidação da Fase 4

O módulo `source/nsl_phase4.nbx` oferece compilação incremental de Style-IR com fingerprint exato de fonte/dependências, invalidação transitiva, cache LRU limitado, caches de layout e tipografia, ciclo de vida de recursos gráficos, verificação de contraste WCAG, escala tipográfica, preferência de movimento reduzido, seleção de backend CPU/GPU, apresentação por framebuffer ZenithOS, exportação CSS opcional, inspetor e trace da Style-IR.

A versão estável do compilador é `1.0.0` (`nsl --version`). Consulte `CHANGELOG.md` para o conjunto de mudanças.

Comandos de ferramentas sobre um arquivo Style-IR v1:

```sh
nebula run source/nsl_main.nbx inspect-ir build/tema.nslir
nebula run source/nsl_main.nbx debug-ir build/tema.nslir
nebula run source/nsl_main.nbx export-css build/tema.nslir
```

A exportação CSS é explícita e não altera o núcleo da NSL. A apresentação ZenithOS usa as APIs `graphics_info` e `graphics_present` do runtime Nebula; depende de execução no host com framebuffer disponível. A métrica do orçamento de cache em caracteres é estimativa, não medição do heap físico.


### Plataformas

O núcleo NSL é independente de plataforma. Nesta versão, os adaptadores de execução validados são Linux (Skia CPU/GPU) e ZenithOS (framebuffer via API de sistema Nebula). Windows, macOS e Web ainda não possuem adaptadores NSL próprios e não são anunciados como suportados. A exportação CSS é uma saída opcional para integração web, não um backend de execução NSL.
