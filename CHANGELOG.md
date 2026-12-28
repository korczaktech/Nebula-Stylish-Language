# Changelog NSL

## Não publicado — distribuição da CLI

- Instalador Linux via `install.sh`, com detecção de arquitetura e verificação do runtime Nebula.
- Launcher `nsl` com versão, validação, análise, compilação Style-IR v2, inspeção, atualização e desinstalação.
- Workflow de release para pacote-fonte com submódulos e checksums SHA-256.
- Testes de instalação, execução, atualização e remoção adicionados ao CI.
- A CLI continua dependendo do compilador/runtime Nebula; ainda não é um binário independente.

## 1.0.0 — 2026-12-28

Primeira versão estável da Nebula Stylish Language.

### Núcleo e runtime
- Compilador declarativo NSL em Nebula, com análise léxica, sintática, semântica e modular.
- Sistema de tokens, temas, herança, precedência, layout, tipografia, estados e animações.
- Style-IR v2 com tabelas especializadas, validação e serialização versionada.
- Integração NML e motores Taffy, HarfBuzz e Skia por ABI C.

### Consolidação
- Compilação incremental com fingerprint exato de fontes/dependências.
- Cache LRU limitado e invalidação transitiva.
- Caches especializados para layout e shaping tipográfico.
- Gerenciador de ciclo de vida e orçamento de recursos gráficos.
- Verificação WCAG, alto contraste, escala de texto e movimento reduzido.
- Seleção de backend CPU/GPU e integração de apresentação com framebuffer ZenithOS.
- Exportação CSS explícita, inspetor da Style-IR e trace de depuração.

### Compatibilidade e validação
- Style-IR v1 permanece disponível; v2 é o formato completo.
- CSS é exportação opcional, não dependência do núcleo.
- Testes de regressão e estresse integrados ao GitHub Actions.
- O teste GPU de CI usa EGL/OpenGL/Mesa; não certifica aceleração em GPU física.
- O orçamento do cache em caracteres e os custos estimados de recursos são métricas de gestão, não medição exata do heap.
- A integração de framebuffer ZenithOS depende de runtime e driver ativos no sistema alvo.
