# Distribuição independente NSL

## Objetivo

A NSL é implementada em Nebula, mas sua CLI distribuída é um executável nativo. Nebula é necessário para compilar o fonte `.nbx` durante o build/release; o usuário final executa o binário sem `nebula run` e sem instalar Nebula.

## Build

```sh
bash tools/build-native-cli.sh
```

O script valida o compilador NSL, gera C a partir de `source/nsl_main.nbx` e liga o resultado com um compilador C. O executável padrão é `build/nsl`.

## Instalação

```sh
curl -fsSL https://raw.githubusercontent.com/korczaktech/Nebula-Stylish-Language/main/install.sh | bash
```

Comandos:

```sh
nsl check tema.nsl
nsl compile tema.nsl cartao 42 botao - - 800 600 paisagem 1000
nsl inspect-ir tema.nslir
nsl update
nsl uninstall
```

## Validação de independência

`tests/test-native-cli.sh` executa a CLI em um ambiente limpo com `env -i`, sem herdar PATH ou variáveis do shell do desenvolvedor. A CI compila e executa a CLI nativa antes de testar os motores gráficos.

## Limites atuais

A distribuição automatizada inicial é Linux x86_64. Os adaptadores Taffy, HarfBuzz e Skia continuam sendo dependências nativas separadas do pipeline gráfico, não são embutidos no executável de linha de comando NSL. A integração com NML continua baseada no contrato serializado Style-IR. Builds freestanding para ZenithOS e distribuição multiplataforma ainda exigem targets e adaptadores específicos.
