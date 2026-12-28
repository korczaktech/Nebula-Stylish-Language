# Nebula Stylish Language (NSL)

Compilador da linguagem declarativa de estilização da Korczak Technologies.

- Implementação: Nebula (`.nbx`)
- Fontes da linguagem: `.nsl`
- Especificação de linguagem: v2.0
- Fase atual: **Fase 3 — Integração e execução**

A NSL controla exclusivamente a apresentação visual. Estrutura, componentes, lógica, eventos e reatividade pertencem à NML. O núcleo da NSL não depende de DOM, CSS ou APIs gráficas.

## Dependência do Nebula

O repositório usa a biblioteca padrão oficial do Nebula como submódulo Git fixado em uma versão específica. Os arquivos `runtime_texto.nbx` e `sistema.nbx` em `source/` são links simbólicos para esse submódulo; o código da biblioteca não é copiado para este repositório.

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
```

## Testes

```sh
nebula run tests/run.nbx
nebula run tests/run-phase2.nbx
nebula run tests/run-phase3.nbx
```

As suítes separadas mantêm o limite de passos do interpretador sob controle. Elas incluem análise léxica/sintática, tipagem e contextos, módulos e namespaces, referências e ciclos, resolução de tokens/temas, herança, precedência, Flexbox/Grid, responsividade, tipografia, transformações, bordas, sombras, estados, animações e transições.

## Documentação

- [Arquitetura da Fase 2](docs/ARQUITETURA-FASE-2.md)
- [Arquitetura da Fase 3](docs/ARQUITETURA-FASE-3.md)
- [Contrato NSL–NML Style-IR v1](docs/CONTRATO-NSL-NML.md)
- [Gramática formal](docs/GRAMATICA-NSL-FASE-1.md)
- [Arquitetura da Fase 1](docs/ARQUITETURA-FASE-1.md)
- [Catálogo de propriedades](docs/PROPRIEDADES-FASE-1.md)
- [Roadmap NSL](docs/ROADMAP.md)

A Fase 3 adiciona Style-IR v1, doze tabelas especializadas tipadas (`source/nsl_style_ir_tables.nbx`), builder integrado, exportação pela CLI, atualização de estados/viewport/animações em runtime e consumo da Style-IR pelo layout e rasterizador CPU da NML. Os backends Taffy, HarfBuzz, Skia e GPU ainda não estão ligados como dependências nativas; ver a arquitetura da Fase 3.
