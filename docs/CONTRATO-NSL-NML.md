# Contrato NSL ↔ NML — Style-IR v1

## Responsabilidades

- NSL resolve cascata, temas, tokens, estados, faixas responsivas e animações.
- NSL emite Style-IR v1 sem depender da AST ou de estruturas internas da NML.
- NML fornece IDs determinísticos dos elementos e consome a Style-IR sem reinterpretar arquivos NSL.
- NML aplica propriedades antes do cálculo de layout e encaminha o resultado ao seu renderer.

## Formato textual canônico

O formato é UTF-8, versionado e delimitado por linhas. Cada linha termina com LF.

Cabeçalho: NSL-STYLE-IR|1|<node_count>|<property_count>

Nó: N|<node_id>|<element_id>|<tag>|<reference>|<property_start>|<property_count>

Propriedade: P|<node_id>|<name>|<value_kind>|<value>|<priority>|<origin>|<source_line>

Campos textuais escapam % como %25, | como %7C, barra invertida como %5C, LF como %0A e CR como %0D. A decodificação ocorre após a separação dos campos.

## Regras de integridade

- Versão obrigatória igual a 1.
- IDs de nó e de elemento são não nulos e únicos no documento.
- property_start e property_count descrevem faixas contíguas dentro da tabela de propriedades.
- Toda propriedade pertence a um nó existente e aparece dentro da faixa declarada por esse nó.
- Prioridade válida: 0 a 6, seguindo a cascata NSL.
- Tipos de valor: texto, numero, booleano, nulo, identificador, referencia, lista e chamada.
- Máximo de 250.000 nós e 1.000.000 de propriedades.
- Um documento inválido nunca é aplicado parcialmente.

## Associação com NML

element_id é o ID numérico do nó element produzido pela IR da NML. tag e reference são metadados para inspeção e diagnóstico; o ID é a chave de associação.

API de entrada NML: nml_external_style_desserializar(serializado)

API de layout NML: nml_layout_calcular_ir_com_estilos(documento, viewport, style_ir_serializada)

A NML valida o documento completo antes de aplicar qualquer propriedade. Propriedades de estilo são aplicadas na árvore visual convertida, antes da medição e distribuição do layout.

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

Uma mudança de viewport ou estado gera uma nova Style-IR com geração incrementada no runtime NSL. Cada frame de animação atualiza a tabela de propriedades do elemento alvo, preservando os intervalos contíguos. O hospedeiro serializa o novo documento e o entrega à NML para recomposição.

O runtime NML continua responsável por Signals, eventos e ciclo de vida da aplicação. A NSL não executa handlers nem lógica de negócio.

## Compatibilidade

Uma versão major diferente deve ser rejeitada. Campos e propriedades novos exigem revisão do contrato e testes de compatibilidade nos dois repositórios. A NML não deve inferir uma versão ausente.
