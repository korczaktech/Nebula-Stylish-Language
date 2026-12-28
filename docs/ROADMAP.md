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
- [ ] Tabelas especializadas independentes: existem doze tabelas tipadas em `nsl_style_ir_tables.nbx`, com builder e validador próprios; falta completar a extração de metadados da AST e incorporá-las à serialização/desserialização versionada
- [x] Builder da Style-IR
- [x] Validador da Style-IR
- [x] Serialização e desserialização versionadas
- [x] Contrato de integração Style-IR v1 com NML
- [x] Associação de propriedades por ID numérico dos elementos NML
- [ ] Integração nativa com Taffy
- [ ] Integração nativa com HarfBuzz
- [ ] Integração nativa com Skia
- [x] Adaptador para o layout e rasterizador CPU nativos da NML
- [x] Renderização CPU com estilos NSL aplicados
- [ ] Renderização GPU
- [x] Aplicação de estilos em tempo de execução
- [x] Atualização de estados visuais
- [x] Atualização responsiva
- [x] Execução de animações
- [x] Testes de integração ponta a ponta entre Style-IR, layout e rasterizador NML

**Estado técnico:** 14 de 19 entregas verificadas (73,7%). As tabelas especializadas já possuem uma implementação inicial tipada e testada, mas ainda não satisfazem integralmente o contrato de metadados e serialização da especificação v2.0. O backend CPU integrado usa o layout e rasterizador nativos da NML. Taffy, HarfBuzz, Skia e GPU permanecem pendentes; a linguagem Nebula ainda não oferece uma ABI/FFI para ligar esses motores como bibliotecas externas. Não marcar a Fase 3 como concluída enquanto esses quatro itens não tiverem implementações nativas testadas.

## Fase 4 — Consolidação e maturidade (25%)

- [ ] Compilação incremental, cache e invalidação seletiva
- [ ] Otimização de memória, layout e tipografia
- [ ] Gerenciamento de recursos gráficos
- [ ] Acessibilidade e preferências do ambiente
- [ ] Compatibilidade multiplataforma e ZenithOS
- [ ] Exportação CSS opcional, inspetores e depuração
- [ ] Testes de estresse/regressão, documentação e estabilização 1.0
