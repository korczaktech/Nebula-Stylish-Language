# Nebula Stylish Language (NSL)

Compilador da linguagem declarativa de estilização da Korczak Technologies.

- Linguagem de implementação: Nebula (.nbx)
- Extensão dos fontes: .nsl
- Especificação: v2.0
- Escopo inicial: Fase 1 — Fundamentos da linguagem

## Responsabilidades

A NSL descreve exclusivamente a apresentação visual. Estrutura, componentes, lógica, eventos e reatividade pertencem à NML. O núcleo da NSL não depende de DOM, CSS ou APIs gráficas.

## Estado

Este repositório inicia a implementação do compilador. A Fase 1 cobre análise léxica e sintática, Style-AST, tipos, catálogo de propriedades, análise semântica, diagnósticos, referências, módulos, namespaces e conformidade.

## Comandos planejados

```sh
nsl tokens arquivo.nsl
nsl parse arquivo.nsl
nsl check arquivo.nsl
```

A geração e execução da Style-IR, integração com NML e renderização pertencem às fases posteriores.
