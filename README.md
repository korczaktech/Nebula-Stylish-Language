# Nebula Stylish Language (NSL)

Compilador da linguagem declarativa de estilização da Korczak Technologies.

- Implementação: Nebula (`.nbx`)
- Fontes da linguagem: `.nsl`
- Especificação de linguagem: v2.0
- Fase atual: **Fase 1 — Fundamentos**

A NSL controla exclusivamente a apresentação visual. Estrutura, componentes, lógica, eventos e reatividade pertencem à NML. O núcleo da NSL não depende de DOM, CSS ou APIs gráficas.

## Compilador

Os módulos do compilador estão em `source/nsl_*.nbx`. O ponto de entrada é `source/nsl_main.nbx`.

```sh
nebula run source/nsl_main.nbx tokens tema.nsl
nebula run source/nsl_main.nbx parse tema.nsl
nebula run source/nsl_main.nbx check tema.nsl
```

## Testes

```sh
nebula run tests/run.nbx
```

A suíte inclui análise léxica/sintática, tipagem, propriedades duplicadas/desconhecidas, importação relativa e exportação.

## Documentação

- [Gramática formal](docs/GRAMATICA-NSL-FASE-1.md)
- [Arquitetura da Fase 1](docs/ARQUITETURA-FASE-1.md)
- [Catálogo de propriedades](docs/PROPRIEDADES-FASE-1.md)
- [Roadmap NSL](docs/ROADMAP.md)

A Fase 1 não inclui geração da Style-IR, layout, temas em execução, responsividade, tipografia ou renderização. Esses itens permanecem nas fases 2 e 3.
