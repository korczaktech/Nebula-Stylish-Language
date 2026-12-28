# Nebula Stylish Language (NSL)

Compilador da linguagem declarativa de estilização da Korczak Technologies.

- Implementação: Nebula (`.nbx`)
- Fontes da linguagem: `.nsl`
- Especificação de linguagem: v2.0
- Fase atual: **Fase 2 — Sistema completo de estilização**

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
```

## Testes

```sh
nebula run tests/run.nbx
nebula run tests/run-phase2.nbx
```

As suítes separadas mantêm o limite de passos do interpretador sob controle. Elas incluem análise léxica/sintática, tipagem e contextos, módulos e namespaces, referências e ciclos, resolução de tokens/temas, herança, precedência, Flexbox/Grid, responsividade, tipografia, transformações, bordas, sombras, estados, animações e transições.

## Documentação

- [Arquitetura da Fase 2](docs/ARQUITETURA-FASE-2.md)
- [Gramática formal](docs/GRAMATICA-NSL-FASE-1.md)
- [Arquitetura da Fase 1](docs/ARQUITETURA-FASE-1.md)
- [Catálogo de propriedades](docs/PROPRIEDADES-FASE-1.md)
- [Roadmap NSL](docs/ROADMAP.md)

A Fase 2 inclui resolução de tokens e temas, herança, precedência, composição de estilos e validação dos sistemas de layout, responsividade, tipografia, estados e animações. A geração da Style-IR, integração com NML e renderização permanecem na Fase 3.
