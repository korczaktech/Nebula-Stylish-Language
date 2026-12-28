# Contrato NSL ↔ NML — Style-IR v2

## Responsabilidades

- NSL resolve cascata, temas, tokens, estados, faixas responsivas e animações.
- NSL emite Style-IR independente da AST e das estruturas internas da NML.
- NML fornece IDs determinísticos dos elementos e consome Style-IR sem reinterpretar arquivos NSL.
- NML aplica as propriedades visuais antes do cálculo de layout e encaminha o resultado ao renderer.
- A versão 2 acrescenta tabelas especializadas sem remover os registros-base da versão 1.

## Formato textual canônico

O formato é UTF-8, versionado e delimitado por linhas. Cada linha termina com LF.

Cabeçalho v1 ou v2:

```text
NSL-STYLE-IR|<version>|<node_count>|<property_count>
```

Registros-base, idênticos em v1 e v2:

```text
N|<node_id>|<element_id>|<tag>|<reference>|<property_start>|<property_count>
P|<node_id>|<name>|<value_kind>|<value>|<priority>|<origin>|<source_line>
```

Na versão 2, depois dos registros-base, podem aparecer os registros especializados:

| Tag | Campos depois da tag | Significado |
|---|---|---|
| C | node_id, property_index, argb_u32 | Cor ARGB normalizada |
| D | node_id, property_index, magnitude, unit | Dimensão com magnitude numérica e unidade |
| T | node_id, property_index, token_id, token_name, value | Token com ID numérico |
| R | node_id, property_index, priority, origin | Regra da cascata |
| L | node_id, property_index, property_name, value | Propriedade de layout |
| Y | node_id, property_index, property_name, value | Propriedade tipográfica |
| A | node_id, property_index, property_name, value | Propriedade de animação |
| S | node_id, property_index, state_name, property_name, value | Estado visual |
| B | node_id, property_index, adaptation_name, property_name, value | Adaptação responsiva |
| F | node_id, property_index, target | Referência |
| M | node_id, property_index, module_name, source | Módulo |
| Q | node_id, property_index, resource_name, resource_value | Recurso |

Rodapé da versão 2:

```text
X|END|<specialized_record_count>
```

A contagem do rodapé inclui todos os registros especializados, não os registros-base `N` e `P`. Campos textuais escapam `%` como `%25`, `|` como `%7C`, barra invertida como `%5C`, LF como `%0A` e CR como `%0D`. A decodificação ocorre após a separação dos campos.

## Tabelas especializadas

A Style-IR v2 define doze tabelas independentes: cores, dimensões, tokens, regras, layouts, tipografia, animações, estados, adaptações, referências, módulos e recursos.

- Cores são armazenadas como `u32` ARGB.
- Dimensões são armazenadas como `d64` e unidade separada; o formato textual preserva a magnitude decimal canônica.
- IDs de tokens são numéricos, contíguos e validados.
- Os índices `node_id` e `property_index` apontam para as tabelas-base. Metadados sem elemento resolvido usam a associação reservada `0|0`.
- Prioridades seguem o intervalo NSL de 0 a 6.

## Regras de integridade

- Versões aceitas pelo leitor atual: 1 e 2. Outras versões major são rejeitadas.
- IDs de nó e de elemento são não nulos e únicos no documento.
- `property_start` e `property_count` descrevem faixas contíguas dentro da tabela de propriedades.
- Toda propriedade pertence a um nó existente e aparece dentro da faixa declarada por esse nó.
- Tipos de valor: texto, numero, booleano, nulo, identificador, referencia, lista e chamada.
- O leitor v2 valida as tags e a quantidade de campos dos registros especializados e verifica o rodapé.
- Máximo de 250.000 nós e 1.000.000 de propriedades.
- Um documento inválido nunca é aplicado parcialmente.

## Associação com NML

`element_id` é o ID numérico do nó element produzido pela IR da NML. `tag` e `reference` são metadados para inspeção e diagnóstico; o ID é a chave de associação.

API de entrada NML: `nml_external_style_desserializar(serializado)`

API de layout NML: `nml_layout_calcular_ir_com_estilos(documento, viewport, style_ir_serializada)`

A NML valida o documento completo antes de aplicar qualquer propriedade. Propriedades da tabela-base são aplicadas na árvore visual convertida antes da medição e distribuição do layout. O leitor reconhece e valida as tabelas especializadas v2; o layout atual consome os valores-base `P` que têm mapeamento visual.

## Mapeamento de propriedades

| NSL | Propriedade visual NML |
|---|---|
| fundo | cor_fundo |
| cor_texto | cor_texto |
| cor_borda | cor_borda |
| largura_borda | largura_borda |
| raio | raio |
| opacidade | opacidade |
| largura / altura | largura / altura |
| min_largura / max_largura | min_largura / max_largura |
| min_altura / max_altura | min_altura / max_altura |
| margem / preenchimento / espacamento | margem / preenchimento / espacamento |
| direcao / alinhamento / distribuicao | direcao / alinhamento / distribuicao |
| proporcao / posicao_x / posicao_y | proporcao / posicao_x / posicao_y |
| recurso | recurso |

Propriedades NSL sem mapeamento no backend atual permanecem na Style-IR e geram aviso no adaptador NSL. A NML não deve descartar silenciosamente valores durante a desserialização.

## Runtime e atualizações

Uma mudança de viewport ou estado gera uma nova Style-IR com geração incrementada no runtime NSL. Cada frame de animação atualiza as tabelas do elemento alvo, preservando índices e associações. O hospedeiro serializa o novo documento e o entrega à NML para recomposição.

O runtime NML continua responsável por Signals, eventos e ciclo de vida da aplicação. A NSL não executa handlers nem lógica de negócio.

## Compatibilidade

A NML deve continuar aceitando documentos v1. A v2 acrescenta registros especializados e mantém os registros-base compatíveis. Uma versão major desconhecida deve ser rejeitada. Campos e propriedades novos exigem revisão do contrato e testes de compatibilidade nos dois repositórios. A NML não deve inferir uma versão ausente.

## Geração dinâmica de Style-IR v2

A API de runtime `nsl_runtime_emitir_style_ir_v2` aceita a lista ordenada de estados ativos e recompila a cascata do elemento com viewport, tema, referência e identidade NML atuais. O retorno contém a Style-IR v2 completa ou diagnósticos; uma IR inválida nunca deve ser aplicada. O host mantém a geração atual e a fornece à API; uma compilação bem-sucedida retorna a geração seguinte, enquanto falhas preservam a geração recebida. O host compara a nova IR com a anterior e solicita redraw completo quando houver mudança de estilo. A NML mantém a propriedade do layout, do contexto gráfico e da apresentação.
