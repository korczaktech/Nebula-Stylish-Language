# Integração do ecossistema Nebula

A integração de projeto com Nebula e NML segue o contrato central em [INTEGRACAO-NEBULA-NML-NSL](https://github.com/korczaktech/Nebula/blob/main/docs/INTEGRACAO-NEBULA-NML-NSL.md).

## Papel da NSL

A NSL é responsável por cascata, temas, tokens, estados visuais, responsividade, animações e geração de Style-IR. Não define estrutura de interface, não executa lógica de negócio e não controla Signals ou handlers.

## Associação com NML

- A NSL recebe bindings com `element_id` fornecidos pela NML.
- `element_id` é o ID do elemento na NML IR; `node_id` é identidade local da tabela Style-IR.
- Os IDs devem ser não nulos e únicos; referências sem elemento correspondente bloqueiam a integração.
- O emissor integrado gera Style-IR v2, preservando os registros-base e tabelas especializadas.
- A NML continua responsável por validar e aplicar a IR ao seu modelo visual.

## CLI e geração

O CLI NSL oferece:
- `nsl dependencies arquivo.nsl`: enumera todos os arquivos resolvidos no grafo transitivo;
- `nsl check arquivo.nsl`: valida o grafo de módulos e a semântica;
- `nsl emit-ir-v2 arquivo.nsl estilo id tag referencia tema largura altura orientacao densidade`: resolve o estilo no ambiente e emite Style-IR v2;
- `nsl inspect-ir arquivo.nslir`: inspeciona a representação serializada.

Para desenvolvimento integrado sem uma release nativa, use `bash tools/nsl-cli.sh` como launcher (ele delega a execução ao Nebula instalado). O build composto invoca o CLI para cada binding NML/NSL e combina as saídas v2, ajustando índices locais sem alterar os IDs dos elementos.

## Compatibilidade

A versão v1 permanece legível para compatibilidade. A versão v2 é a saída exigida para novos projetos integrados. O contrato completo do formato está em [CONTRATO-NSL-NML](CONTRATO-NSL-NML.md).

## Limite de escopo

A Etapa 1 define contratos, IDs e coordenação da compilação. A integração de estados visuais com Signals NML e atualização incremental pertence à Etapa 2.

## Runtime dinâmico — Etapa 2

O módulo `source/nsl_runtime.nbx` expõe `nsl_runtime_emitir_style_ir_v2`. A função recebe o caminho do projeto NSL, estilo, identidade NML do elemento, viewport, tema, geração atual e lista de estados ativos. Ela carrega o grafo de módulos, executa a análise semântica, resolve a cascata com estados e serializa uma nova Style-IR v2 com tabelas especializadas. Em caso de sucesso, retorna `generation_atual + 1`; em caso de erro, preserva a geração recebida. A função não executa lógica de aplicação nem altera Signals; o host Nebula controla a geração e entrega o resultado à NML.

A cada mudança de estado visual, o host solicita uma nova IR e informa à NML que o próximo frame exige redraw completo. Atualizações de propriedades reativas que não alteram o estado visual podem seguir o caminho incremental da NML.
