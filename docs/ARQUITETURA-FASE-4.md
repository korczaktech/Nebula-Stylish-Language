# Arquitetura executável — Fase 4

## Escopo

A Fase 4 consolida os recursos já implementados sem alterar a semântica da NSL nem tornar CSS, DOM ou uma plataforma específica parte do núcleo. O módulo `source/nsl_phase4.nbx` reúne os serviços de cache, compilação incremental, gerenciamento de recursos, acessibilidade, seleção de backend, integração de apresentação com ZenithOS, exportação web opcional e ferramentas de inspeção.

## Compilação incremental e invalidação

`NslCompileCache` mantém entradas identificadas por chave de módulo, fingerprint exato da fonte, fingerprint de dependências, lista de dependências, saída serializada, geração e último uso.

- `nsl_compilar_incremental` compila Style-IR apenas quando a fonte ou o fingerprint de dependências muda.
- Um acerto devolve a saída serializada previamente produzida, sem reconstruir a Style-IR.
- `nsl_cache_invalidar_dependentes` propaga invalidação transitiva por até 64 rodadas, protegendo contra ciclos patológicos.
- `nsl_cache_inserir` aplica limite de memória configurável e remoção LRU.
- `nsl_layout_cache_*` e `nsl_tipografia_cache_*` fornecem namespaces de cache separados para resultados de layout e runs de glifos.

O fingerprint de fonte é o conteúdo integral, não um hash probabilístico; a comparação não depende de colisões. O fingerprint de dependências é fornecido pelo gerenciador de módulos chamador. A métrica `budget_chars` é uma estimativa de caracteres armazenados, não uma medição de bytes físicos do heap.

## Memória e recursos gráficos

`NslResourceManager` mantém ID, URI, estado, contagem de referências, custo estimado e instante lógico de uso. A API permite adquirir, compartilhar, marcar como carregado/falho, liberar e coletar recursos não referenciados quando o orçamento é excedido. A leitura/decodificação do arquivo permanece no host NML/plataforma; o gerenciador NSL controla o ciclo de vida e o orçamento dos recursos já conhecidos pelo runtime.

O cache LRU limitado pode ser usado para Style-IR, layout e shaping. A API mantém contadores de hits, misses e evictions para testes e observabilidade.

## Layout e tipografia

Os adaptadores `nsl_layout_cache_obter/inserir` isolam resultados por chave de árvore e constraints. Os adaptadores `nsl_tipografia_cache_obter/inserir` isolam runs por fonte/variante e fingerprint do texto. Uma mudança em constraints ou conteúdo produz miss e evita reutilização de resultado incompatível.

A execução Taffy/HarfBuzz/Skia permanece na Fase 3; a Fase 4 adiciona políticas de reutilização e limites de memória sem modificar os motores.

## Acessibilidade

`nsl_acessibilidade_contraste` calcula luminância relativa sRGB usando tabela de linearização de 256 canais e a fórmula WCAG. São suportadas cores `#RRGGBB`.

- Texto normal: mínimo 4.5:1.
- Texto grande: mínimo 3:1.
- Modo de alto contraste: mínimo 7:1 para texto normal e 4.5:1 para texto grande.
- `nsl_acessibilidade_escalar_fonte` aplica fator configurável entre 0.5× e 3×, preservando a unidade.
- `nsl_acessibilidade_movimento_reduzido` remove duração e repetição contínua quando a preferência do ambiente está ativa.

As funções retornam diagnósticos; não alteram silenciosamente cores ou estilos declarados.

## Compatibilidade de plataformas e ZenithOS

`NslPlatformCapabilities` descreve capacidades de CPU, GPU, shaping, layout e framebuffer. `nsl_backend_selecionar` escolhe Skia GPU quando solicitada e disponível, com fallback explícito para Skia CPU; rejeita plataformas sem os requisitos mínimos de layout e shaping.

`nsl_zenithos_apresentar` conecta o resultado de pixels ao contrato nativo de framebuffer do Nebula: consulta `graphics_info`, valida dimensões, stride e capacidade do buffer e chama `graphics_present`. O código de formato é passado explicitamente pelo adaptador NML/ZenithOS, sem assumir que todos os framebuffers usam o mesmo packing.

A integração requer um runtime Nebula compilado com a API de framebuffer e um host ZenithOS que exponha o driver. O CI Linux não finge possuir um framebuffer ZenithOS; testes unitários cobrem validação de capacidades e buffers, e a chamada real é exercitada no ambiente alvo.

## Exportação web opcional

`nsl_css_exportar` gera CSS a partir da Style-IR com seletores estáveis `[data-nsl-id]`. O mapeamento é explícito e limitado às propriedades suportadas. Propriedades sem equivalente são preservadas na Style-IR e retornadas como diagnósticos. Valores contendo delimitadores de bloco ou declaração (`;`, `{`, `}`) são recusados para evitar injeção. O exportador é uma ferramenta opcional; CSS não é entrada, IR ou dependência do compilador NSL.

## Inspetor e depuração

- `nsl_style_ir_inspecionar`: lista versão, nós, IDs, propriedades, valores, prioridades e origens.
- `nsl_style_ir_debug`: gera trace de cada elemento e da origem de cada propriedade, incluindo prioridade efetiva.

As ferramentas operam sobre Style-IR validada e não mudam o documento.

## Testes de consolidação

`tests/run-phase4.nbx` cobre:
- acertos/misses, fingerprint alterado, invalidação transitiva, limite LRU e compilação incremental;
- caches separados de layout e tipografia;
- aquisição, compartilhamento, liberação e coleta de recursos;
- contraste WCAG, alto contraste, escala tipográfica e movimento reduzido;
- seleção GPU/CPU e fallback;
- exportação CSS, inspetor e trace;
- estresse com 250 entradas e regressão de invalidação.

A CI valida `source/nsl_phase4.nbx` e executa a suíte de Fase 4 junto às suítes anteriores. O teste de hardware ZenithOS é separado da CI host Linux porque depende do driver e do framebuffer do sistema operacional alvo.
