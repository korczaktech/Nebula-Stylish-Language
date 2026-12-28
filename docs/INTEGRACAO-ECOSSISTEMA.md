# Integração do ecossistema Nebula

A integração de projeto com Nebula e NML segue o contrato central em [INTEGRACAO-NEBULA-NML-NSL](https://github.com/korczaktech/Nebula/blob/main/docs/INTEGRACAO-NEBULA-NML-NSL.md).

## Papel da NSL

A NSL é responsável por cascata, temas, tokens, estados visuais, responsividade, animações e geração de Style-IR. Não define estrutura de interface, não executa lógica de negócio e não controla Signals ou handlers.

## Associação com NML

- A NSL recebe bindings com element_id fornecidos pela NML.
- element_id é o ID do elemento na NML IR; node_id é identidade local da tabela Style-IR.
- Os IDs devem ser não nulos e únicos; referências sem elemento correspondente bloqueiam a integração.
- O emissor integrado deve gerar Style-IR v2, preservando os registros-base e tabelas especializadas.
- A NML continua responsável por validar e aplicar a IR ao seu modelo visual.

## Compatibilidade

A versão v1 permanece legível para compatibilidade. A versão v2 é a saída exigida para novos projetos integrados. O contrato completo do formato está em [CONTRATO-NSL-NML](CONTRATO-NSL-NML.md).

## Limite de escopo

A Etapa 1 define contratos, IDs e coordenação da compilação. A integração de estados visuais com Signals NML e atualização incremental pertence à Etapa 2.
