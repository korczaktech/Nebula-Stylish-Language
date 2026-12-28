# Testes da NSL

Execute a suíte a partir da raiz do repositório:

```sh
nebula run tests/run.nbx
```

A suíte cobre parsing válido/inválido, tipos de propriedades, propriedades desconhecidas e duplicadas, importação relativa, exportação e montagem do grafo de módulos.

Para validar um arquivo:

```sh
nebula run source/nsl_main.nbx check caminho/arquivo.nsl
```


## Suíte de consolidação (Fase 4)

```sh
nebula run tests/run-phase4.nbx
```

A suíte verifica cache incremental e invalidação de dependências, orçamento LRU, cache de layout/tipografia, ciclo de vida de recursos, contraste WCAG, alto contraste, escala de fontes, movimento reduzido, fallback de backend, exportação CSS, inspeção/trace e estresse com 250 entradas.
