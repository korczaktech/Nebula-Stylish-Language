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
