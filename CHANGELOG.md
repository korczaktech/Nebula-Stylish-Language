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

## Distribuição nativa independente

- Adicionado build da CLI nativa Linux x86_64 a partir dos fontes Nebula via backend C11.
- A execução da CLI não exige `nebula run` nem Nebula instalado.
- Adicionados stubs explícitos de engines gráficas somente para o binário de CLI; o pipeline gráfico real continua no adaptador nativo de runtime.
- Instalador baixa binário de release, valida SHA-256 e oferece atualização e remoção.
- CI adicionada para build nativo e execução em ambiente isolado sem variáveis de ambiente.

Limite: a primeira distribuição é Linux x86_64; a release binária depende da criação de uma tag `v*` e da aprovação da CI.
