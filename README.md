# Static Web Server Assembly

Port experimental independente em Assembly com macros do pré-processador, libc e Winsock ou sockets POSIX. Referências [v2.44.4](https://github.com/static-web-server/static-web-server/releases/tag/v2.44.4) e [v3.0.0-beta.6](https://github.com/static-web-server/static-web-server/releases/tag/v3.0.0-beta.6). Versões próprias.

## Execução local

Para uma compilação HTTP sem TLS, compile no Linux com `gcc -pthread -static src/server.S -o sws` ou no Windows com LLVM e MSVC usando `clang src/server.S -o sws.exe -lws2_32 -llegacy_stdio_definitions`. Entre em public e execute `../sws` ou `..\sws.exe`. Para binários Linux baixados, conceda permissão de execução com chmod +x. Acesse http://127.0.0.1:18089/.

Use apenas uma pasta dedicada com arquivos públicos, sem links, arquivos privados ou dispositivos. Experimento local sem isolamento ou validação HTTP completa. No modo HTTP, quatro threads compartilham o socket de escuta e usam buffers independentes. Cada operação de envio ou recebimento tem limite de espera de trinta segundos por padrão. GET e HEAD aceitam subdiretórios e nomes ASCII simples, sem segmentos iniciados por ponto por padrão. O servidor recusa links identificados durante a verificação de cada componente. Use apenas árvores confiáveis e estáveis. A rota / usa index.html. O servidor informa Content-Length e seleciona o tipo MIME de HTML, CSS, JS, JSON, TXT, SVG, PNG, JPEG, WebP, ICO, WASM e PDF. Outras extensões usam application/octet-stream.

## Desenvolvimento

O arquivo src/abi.h adapta registradores e chamadas. src/server.S implementa o ciclo de conexão, leitura, seleção do arquivo e envio em blocos de 16 KiB. Após a compilação completa com tools/build.py, execute python tests/http_check.py ./sws com as portas 18329 a 18333 livres. A CI usa Windows x64 e ARM64, Linux x64 e QEMU para Linux ARM64 e RISC-V 64. Windows RISC-V aguarda plataforma e ferramentas compatíveis.

Abra PR para main. Em Actions → Native → Run workflow, selecione main e informe uma tag inédita como v0.1.0. Após os testes, o workflow publica os cinco binários e SHA256SUMS. Mudanças incompatíveis, recursos e correções seguem SemVer. Acompanhe as lacunas nas [issues](https://github.com/aloisiocosta-professor/static-web-server-asm/issues).

[GitIngest](https://gitingest.com/aloisiocosta-professor/static-web-server-asm) · [GitReverse](https://www.gitreverse.com/aloisiocosta-professor/static-web-server-asm) · [GitDiagram](https://gitdiagram.com/aloisiocosta-professor/static-web-server-asm)

[Quadro de acompanhamento](https://github.com/users/aloisiocosta-professor/projects/7) · [CI](https://github.com/aloisiocosta-professor/static-web-server-asm/actions) · [Binários](https://github.com/aloisiocosta-professor/static-web-server-asm/releases)

## Revisão de paridade

A cada versão, confira a [issue de auditoria](https://github.com/aloisiocosta-professor/static-web-server-asm/issues/8). Compare a árvore extraída com GitIngest, os requisitos reconstruídos pelo GitReverse e os componentes do GitDiagram com o código e os testes. O mapa inicial do GitDiagram descreve cinco componentes e seis conexões com base na documentação. Ele não verifica as instruções Assembly.

O workflow [Parity](https://github.com/aloisiocosta-professor/static-web-server-asm/actions/workflows/parity.yml) compara as versões toda segunda-feira às 12h17 UTC e em cada push na main. O resumo inclui os links para revisar GitReverse e GitDiagram manualmente e o inventário GitIngest fica disponível por 14 dias.

### Downloads parciais

Aceita um intervalo em bytes por requisição, incluindo início aberto ou sufixo. Retorna 206 com Content-Range ou 416 para posições fora do arquivo. Como na beta.6, GET usa o primeiro intervalo de uma lista e HEAD ignora Range. If-Range ainda recebe o arquivo inteiro.

### Configuração e saúde

Execute `sws --root public --port 8081 --health` e consulte http://127.0.0.1:8081/livez ou /readyz. As opções -d e -p abreviam --root e --port. A linha de comando tem precedência sobre SERVER_ROOT, SERVER_PORT e SERVER_HEALTH (true ou false). Use --help para consultar os padrões. A prontidão verifica o diretório de trabalho e ainda não acompanha desligamento gracioso.

No Windows, para comparar respostas, extraia os executáveis oficiais em dist/v2.44.4 e dist/v3.0.0-beta.6, compile sws.exe e execute `python tests/compare.py`. O script exibe status, intervalos, comprimentos e corpos de exemplo.

### Validação de cache

ETag fraco com tempo de modificação em nanossegundos e tamanho em hexadecimal, Last-Modified em GMT e respostas 304 e 412. If-Modified-Since e If-Range reconhecem a data emitida pelo servidor. A comparação de outras datas ainda é parcial.

### Diretórios e páginas HTML

Uma pasta sem barra final recebe redirecionamento 308. Com barra, o arquivo é index.html. Use --page404 ou SERVER_ERROR_PAGE_404 (padrão 404.html) e --page-fallback ou SERVER_FALLBACK_PAGE para páginas relativas à raiz. O fallback para GET considera Sec-Fetch-Dest e, na ausência dele, rotas sem extensão ou com .html. A negociação por Accept ainda é parcial.

### Arquivos pré-comprimidos

Para app.css, mantenha o original e, opcionalmente, app.css.gz, app.css.br ou app.css.zst. O servidor seleciona o primeiro formato disponível explicitamente aceito sem parâmetros em Accept-Encoding. Entradas com q são ignoradas. Sem variante em disco, a compilação completa usa libdeflate 1.27 para gzip ou deflate em textos de 256 bytes a 1 MiB. A representação original é mantida se o resultado não for menor. A resposta informa Vary e usa Cache-Control por tipo de arquivo.

### Operação

- --metrics ou SERVER_METRICS=true habilita /metrics com o contador global de conexões no formato Prometheus.
- --maintenance-mode ou SERVER_MAINTENANCE_MODE=true responde com 503 para conteúdo sem interromper sondas e métricas habilitadas.
- --security-headers ou SERVER_SECURITY_HEADERS=true adiciona X-Frame-Options, X-Content-Type-Options, Content-Security-Policy e Referrer-Policy.
- --cors-allow-origins ou SERVER_CORS_ALLOW_ORIGINS aceita apenas o valor * nesta versão. Essa opção permite todas as origens. Use apenas com conteúdo público.

### Configuração em arquivo

Use `sws -w server.toml`, `--config-file` ou SERVER_CONFIG_FILE. Mantenha o arquivo fora da pasta pública. A precedência é arquivo, linha de comando e ambiente. O leitor aceita um subconjunto de TOML com escalares simples em [general] e até 32 regras de caminho exato. Não expande padrões, escapes ou capturas. Usa primeiro redirecionamentos e depois uma reescrita interna. Os destinos devem começar com barra.

~~~toml
[general]
root = "public"
port = 18089
health = true

[[advanced.redirects]]
source = "/antigo"
destination = "/"
kind = 308

[[advanced.rewrites]]
source = "/inicio"
destination = "/index.html"
~~~

### HTTPS experimental

Use `python tools/build.py sws` (Windows, `python tools/build.py sws.exe`) com CMake, curl, tar e o compilador da plataforma no PATH. O script confere o SHA-256 da distribuição Mbed TLS 3.6.8 e vincula as bibliotecas estáticas. Consulte MBEDTLS-LICENSE.txt e LIBDEFLATE-LICENSE.txt. O código do servidor continua em Assembly.

Execute `sws --root public --tls --tls-cert /caminho/cert.pem --tls-key /caminho/key.pem` com caminhos absolutos para arquivos PEM fora da pasta pública. Use uma chave sem senha para este teste. O modo TLS usa uma thread e HTTP/1.1. O teste `python tests/tls_check.py ./sws` requer OpenSSL na linha de comando, usa a porta 18334 e verifica duas conexões com certificado temporário.

### Testes diferenciais

`python tests/differential.py ./sws` compara 24 casos com a distribuição oficial v3.0.0-beta.6, conferida por SHA-256. Compara status, tamanho declarado, intervalo, codificação e corpo. Inclui sondas, diretórios, cache, arquivo gzip e intervalos malformados ou que cobrem todo o conteúdo. No Linux a referência é o executável x86-64 do hospedeiro. Os testes usam as portas 18445 e 18446. São verificações de compatibilidade parcial.

### Limites configuráveis

O padrão é IPv4 local (127.0.0.1). --host aceita endereços IPv4. --max-header-size aceita 1 a 65535 bytes e usa 16384 por padrão. --idle-timeout usa segundos por operação e aceita 0 para desativar. --index-files aceita um único nome simples. --maintenance-mode-status aceita 400 a 599. --include-hidden permite nomes iniciados por ponto. Não habilite essa opção em pastas com arquivos privados.

Use --compression=false, --compression-static=false, --etag=false, --cache-control-headers=false e --redirect-trailing-slash=false para desativar os respectivos recursos. O leitor TOML aceita as chaves equivalentes em [general]. --version informa a versão de publicação ou dev em builds locais. Cada matriz da CI lista no resumo as opções ainda ausentes em relação ao binário oficial.
