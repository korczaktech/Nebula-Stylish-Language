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

- [ ] Tokens e referências em execução
- [ ] Temas claros/escuros, cores e gradientes
- [ ] Herança e precedência determinística
- [ ] Estilos globais, reutilizáveis e locais
- [ ] Flexbox, Grid, dimensionamento, posicionamento e overflow
- [ ] Responsividade
- [ ] Tipografia
- [ ] Bordas, sombras e transformações
- [ ] Estados visuais, animações e transições

## Fase 3 — Integração e execução (25%)

- [ ] Style-IR tipada e tabelas contíguas
- [ ] Builder, validador, serialização e desserialização
- [ ] Contrato de integração com NML
- [ ] Associação entre elementos e regras
- [ ] Taffy, HarfBuzz, Skia e adaptadores gráficos
- [ ] Renderização CPU/GPU e execução de estilos
- [ ] Estados, responsividade e animações em runtime
- [ ] Testes ponta a ponta

## Fase 4 — Consolidação e maturidade (25%)

- [ ] Compilação incremental, cache e invalidação seletiva
- [ ] Otimização de memória, layout e tipografia
- [ ] Gerenciamento de recursos gráficos
- [ ] Acessibilidade e preferências do ambiente
- [ ] Compatibilidade multiplataforma e ZenithOS
- [ ] Exportação CSS opcional, inspetores e depuração
- [ ] Testes de estresse/regressão, documentação e estabilização 1.0
