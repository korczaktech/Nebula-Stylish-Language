# Roadmap oficial — NSL

Cada fase representa 25% do trabalho total planejado. Não antecipar recursos de fases posteriores para inflar a conclusão.

## Fase 1 — Fundamentos da linguagem (25%)

- [x] Lexer completo e tokens com posição de origem
- [x] Parser completo
- [x] Style-AST
- [x] Gramática formal
- [x] Sistema de tipos
- [x] Catálogo de propriedades e valores
- [x] Análise semântica
- [x] Diagnósticos estruturados
- [x] Resolução de identificadores e referências
- [x] Estrutura modular do compilador
- [x] Importação e exportação
- [x] Namespaces
- [x] Validação de declarações
- [x] Testes de conformidade sintática e semântica

Critério: o compilador interpreta e valida documentos NSL e seus módulos, produzindo uma representação estrutural consistente.

## Fase 2 — Sistema completo de estilização (25%)

- [x] Tokens e referências em execução
- [x] Temas claros/escuros, cores e gradientes
- [x] Herança e precedência determinística
- [x] Estilos globais, reutilizáveis e locais
- [x] Flexbox, Grid, dimensionamento, posicionamento e overflow
- [x] Responsividade
- [x] Tipografia
- [x] Bordas, sombras e transformações
- [x] Estados visuais, animações e transições

Critério: NSL descreve e resolve sistemas visuais completos sem depender de backend gráfico. Renderização e integração com NML permanecem na Fase 3.

## Fase 3 — Integração e execução (25%)

- [x] Implementação da Style-IR tipada
- [x] Estruturas numéricas contíguas para nós e propriedades
- [x] Doze tabelas especializadas independentes: cores, dimensões, tokens, regras, layouts, tipografia, animações, estados, adaptações, referências, módulos e recursos
- [x] Builder da Style-IR a partir de estilos resolvidos e metadados da AST
- [x] Validador da Style-IR, incluindo IDs de tokens, dimensões finitas, cores ARGB u32 e prioridades
- [x] Serialização e desserialização versionadas da Style-IR v2, mantendo leitura do formato v1
- [x] Contrato de integração Style-IR v2 com NML
- [x] Associação de propriedades por ID numérico dos elementos NML
- [x] Integração nativa com Taffy pela ABI C/FFI do Nebula
- [x] Integração nativa com HarfBuzz pela ABI C/FFI do Nebula
- [x] Integração nativa com Skia pela ABI C/FFI do Nebula
- [x] Adaptador tipado NSL para os motores nativos
- [x] Adaptador para o layout e rasterizador CPU nativos da NML
- [x] Renderização CPU com estilos NSL aplicados
- [x] Renderização GPU via Skia Ganesh/OpenGL/EGL
- [x] Aplicação de estilos em tempo de execução
- [x] Atualização de estados visuais e responsividade
- [x] Execução de animações e transições
- [x] Testes de integração ponta a ponta entre Style-IR, Taffy, HarfBuzz, Skia e NML

**Estado técnico: 19 de 19 entregas verificadas (100%).** A Style-IR v2 possui doze tabelas especializadas, builder AST, validação e round-trip versionado. NML aceita os formatos v1 e v2. A ponte nativa executa Taffy, HarfBuzz e Skia por ABI C; os testes exercitam Flexbox, Grid, shaping de texto, glifos e renderização CPU/GPU. O CI usa EGL/OpenGL com Mesa em modo headless; isso valida a rota GPU do Skia, mas não certifica aceleração em uma GPU física específica. O adaptador Taffy expõe atualmente Flexbox em linha/coluna, Grid de duas colunas, dimensões e gap. O compilador Nebula continua self-hosted; o adaptador Rust é a ponte para a biblioteca Taffy, e a ponte C++ conecta HarfBuzz/Skia.

## Fase 4 — Consolidação e maturidade (25%)

- [x] Compilação incremental da Style-IR por fingerprint exato de fonte e dependências
- [x] Cache de resultados compilados com métricas de hits, misses e evictions
- [x] Invalidação seletiva e transitiva de módulos dependentes
- [x] Otimização de memória com orçamento configurável e política LRU
- [x] Cache de layout separado por árvore e constraints
- [x] Cache tipográfico separado por fonte e fingerprint do texto
- [x] Gerenciamento do ciclo de vida e orçamento estimado de recursos gráficos
- [x] Verificador de contraste WCAG com luminância sRGB
- [x] Política de alto contraste (7:1 texto normal, 4.5:1 texto grande)
- [x] Escalonamento tipográfico configurável (0.5× a 3×)
- [x] Preferência de movimento reduzido aplicada às timelines
- [x] Seleção de backend por capacidades, com fallback GPU/CPU
- [x] Integração com framebuffer ZenithOS por `graphics_info` e `graphics_present`
- [x] Exportação CSS opcional e explícita, sem dependência no núcleo
- [x] Inspetor textual da Style-IR
- [x] Trace de depuração com origem e prioridade das propriedades
- [x] Testes automatizados do verificador de acessibilidade e preferências
- [x] Testes de estresse e regressão para cache, invalidação, recursos e CSS
- [x] Documentação definitiva de arquitetura, contrato, limites e execução
- [x] Estabilização da versão 1.0.0, com `VERSION`, changelog e CLI `--version`

**Estado de implementação: 20 de 20 entregas (100%).** A suíte de Fase 4 verifica cache incremental, invalidação, gestão de recursos, acessibilidade, seleção de backend, contrato de framebuffer, exportação CSS e ferramentas de inspeção. O CI valida as fontes e executa as suítes de Fases 1 a 4, a integração NML e os motores nativos. A apresentação física em ZenithOS depende de boot com framebuffer ativo; o CI Linux valida o contrato sem alegar possuir o dispositivo. O orçamento de cache é estimado em caracteres e o custo de recursos é informado pelo host, não representa medição exata do heap.

