# Projeto EAN-8 — lista de testes e guia de execução
**Versão de referência:** arquivos finais comentados (V1.1) • 05/12/2026

## Preparação (fora da gravação)
- Use uma cópia de trabalho exclusiva para o ensaio, com os oito arquivos C/H e o Makefile final. A raiz é a pasta que contém o Makefile. Todos os comandos desta lista são de terminal Linux, nessa raiz. Use outra cópia limpa para gravar, evitando perguntas inesperadas de sobrescrita.
- Extraia `EAN8_Imagens_de_Teste.zip` na raiz. A pasta `demo_ean8/` terá 18 arquivos de teste (incluindo alguns intencionalmente inválidos). Não a envie ao GitHub por obrigação; são materiais auxiliares de demonstração.
- Na cópia de gravação, confirme que `codigo.pbm`, `demo_ean8/personalizado.pbm` e `demo_ean8/minimo.pbm` ainda não existem. `demo_ean8/inexistente.pbm` e `demo_ean8/pasta_ausente/` devem permanecer ausentes. Não apague arquivos importantes.
- Abra o repositório remoto no navegador, o editor, o terminal e um visualizador local que abra PBM (por exemplo, GIMP, se já instalado). Prepare a visualização dos arquivos padrão e personalizado. Não exponha tokens ou dados privados.
- Confira se o remoto contém os mesmos fontes, comentários, Makefile e README da versão apresentada. O acesso remoto não pôde ser verificado nesta revisão. Não faça push ou alterações sem decidir por conta própria.
- Execute T01–T50 em ordem durante o ensaio. No vídeo, execute os 44 marcados **VÍDEO**; os seis marcados **ENSAIO** reforçam caminhos com mensagens repetidas e podem ser mencionados sem executá-los novamente. Todos os grupos precedem os slides.
- O gerador é silencioso no sucesso; a ajuda e a pergunta de sobrescrita vão a stdout, mensagens de erro a stderr. Após qualquer comando de interesse, use `echo $?` imediatamente para ver o retorno. Tente não misturar a saída de `echo` com a do extrator.

## Resultados verificados
Os 50 casos abaixo foram executados em cópia isolada dos arquivos finais anexados, no Linux com GCC/Make. Todos tiveram o retorno e a mensagem/saída esperados; T01 compilou sem avisos. Três imagens geradas (padrão, personalizada após sobrescrita e mínima) também tiveram cabeçalho e todos os pixels conferidos contra uma representação construída independentemente usando as tabelas EAN-8. Os resultados não confirmam o conteúdo remoto nem a sua futura execução. Não são cobertura exaustiva de todos os caminhos internos: falhas reais de malloc/calloc, de escrita/fechamento e de E/S não foram forçadas sistematicamente.


## A — Compilação e ajuda

### T01 — VÍDEO
```bash
make clean && make
```
- **Esperado:** gcc | retorno `0`.
- **O que demonstrar:** Dois executáveis; nenhum main duplicado.

### T02 — VÍDEO
```bash
./gerar_codigo --help
```
- **Esperado:** GERADOR DE CÓDIGOS DE BARRAS EAN-8 | retorno `0`.
- **O que demonstrar:** Sintaxe, defaults, limites e retornos.

### T03 — VÍDEO
```bash
./ler_codigo --help
```
- **Esperado:** EXTRATOR DE CÓDIGOS DE BARRAS EAN-8 | retorno `0`.
- **O que demonstrar:** Sintaxe e retornos do extrator.


## B — Geração e extração

### T04 — VÍDEO
```bash
./gerar_codigo 40170725
```
- **Esperado:** Nenhuma mensagem no sucesso. | retorno `0`.
- **O que demonstrar:** Defaults; gera codigo.pbm (209 × 58); sucesso silencioso.

### T05 — VÍDEO
```bash
head -n 2 codigo.pbm
```
- **Esperado:** P1 / 209 58 | retorno `0`.
- **O que demonstrar:** Cabeçalho PBM P1 e dimensões.

### T06 — VÍDEO
```bash
./ler_codigo codigo.pbm
```
- **Esperado:** 40170725 | retorno `0`.
- **O que demonstrar:** Recuperação do identificador padrão.

### T07 — VÍDEO
```bash
./gerar_codigo 01234565 5 2 80 demo_ean8/personalizado.pbm
```
- **Esperado:** Nenhuma mensagem no sucesso. | retorno `0`.
- **O que demonstrar:** Quatro opcionais; 144 × 90; zero inicial.

### T08 — VÍDEO
```bash
head -n 2 demo_ean8/personalizado.pbm
```
- **Esperado:** P1 / 144 90 | retorno `0`.
- **O que demonstrar:** Confere largura 67×2+10 e altura 80+10.

### T09 — VÍDEO
```bash
./ler_codigo demo_ean8/personalizado.pbm
```
- **Esperado:** 01234565 | retorno `0`.
- **O que demonstrar:** Escala 2 detectada; zero inicial preservado.

### T10 — VÍDEO
```bash
./gerar_codigo 00000000 0 1 1 demo_ean8/minimo.pbm
```
- **Esperado:** Nenhuma mensagem no sucesso. | retorno `0`.
- **O que demonstrar:** Margem zero, escala e altura mínimas; DV zero; 67 × 1.

### T11 — VÍDEO
```bash
./ler_codigo demo_ean8/minimo.pbm
```
- **Esperado:** 00000000 | retorno `0`.
- **O que demonstrar:** Limites válidos e DV zero.

### T12 — VÍDEO
```bash
./ler_codigo demo_ean8/referencia.pbm
```
- **Esperado:** 40170725 | retorno `0`.
- **O que demonstrar:** PBM externo com espaços e comentários, não gerado pelo programa.


## C — Sobrescrita

### T13 — VÍDEO
```bash
./gerar_codigo 12345670 5 2 80 demo_ean8/personalizado.pbm
```
Quando o programa perguntar, digite `n` e pressione Enter.
- **Esperado:** sobrescrita não foi autorizada | retorno `1`.
- **O que demonstrar:** Recusar: digitar n e Enter.

### T14 — VÍDEO
```bash
./ler_codigo demo_ean8/personalizado.pbm
```
- **Esperado:** 01234565 | retorno `0`.
- **O que demonstrar:** Confirma conteúdo anterior preservado.

### T15 — VÍDEO
```bash
./gerar_codigo 12345670 5 2 80 demo_ean8/personalizado.pbm
```
Quando o programa perguntar, digite `s` e pressione Enter.
- **Esperado:** Deseja sobrescrevê-lo? | retorno `0`.
- **O que demonstrar:** Autorizar: digitar s e Enter.

### T16 — VÍDEO
```bash
./ler_codigo demo_ean8/personalizado.pbm
```
- **Esperado:** 12345670 | retorno `0`.
- **O que demonstrar:** Confirma novo conteúdo.


## D — Erros do gerador

### T17 — VÍDEO
```bash
./gerar_codigo
```
- **Esperado:** Identificador EAN-8 não informado | retorno `1`.
- **O que demonstrar:** Obrigatório ausente.

### T18 — VÍDEO
```bash
./gerar_codigo 40170725 4 3 50 demo_ean8/novo.pbm extra
```
- **Esperado:** Quantidade excessiva de argumentos | retorno `1`.
- **O que demonstrar:** Número máximo de argumentos.

### T19 — VÍDEO
```bash
./gerar_codigo 4017072
```
- **Esperado:** Comprimento inválido | retorno `1`.
- **O que demonstrar:** Sete caracteres.

### T20 — VÍDEO
```bash
./gerar_codigo 40170A25
```
- **Esperado:** Identificador contém caracteres inválidos | retorno `1`.
- **O que demonstrar:** Oito caracteres, um não numérico.

### T21 — VÍDEO
```bash
./gerar_codigo 40170726
```
- **Esperado:** Dígito verificador incorreto | retorno `1`.
- **O que demonstrar:** DV esperado: 5.

### T22 — VÍDEO
```bash
./gerar_codigo 40170725 -1
```
- **Esperado:** Margem inválida | retorno `1`.
- **O que demonstrar:** Margem negativa.

### T23 — VÍDEO
```bash
./gerar_codigo 40170725 abc
```
- **Esperado:** Margem inválida | retorno `1`.
- **O que demonstrar:** Falha de conversão textual.

### T24 — VÍDEO
```bash
./gerar_codigo 40170725 4 0
```
- **Esperado:** Quantidade de pixels por módulo inválida | retorno `1`.
- **O que demonstrar:** Escala zero.

### T25 — VÍDEO
```bash
./gerar_codigo 40170725 4 3 0
```
- **Esperado:** Altura das barras inválida | retorno `1`.
- **O que demonstrar:** Altura zero.

### T26 — VÍDEO
```bash
./gerar_codigo 40170725 4 3 50 demo_ean8/saida.PNG
```
- **Esperado:** Nome do arquivo de saída inválido | retorno `1`.
- **O que demonstrar:** Extensão diferente de .pbm.

### T27 — VÍDEO
```bash
./gerar_codigo 40170725 2147483647 1 1 demo_ean8/overflow.pbm
```
- **Esperado:** Dimensões da imagem excedem o limite de inteiros | retorno `1`.
- **O que demonstrar:** Proteção de int (ambiente int de 32 bits).

### T28 — VÍDEO
```bash
./gerar_codigo 40170725 0 150 1 demo_ean8/grande.pbm
```
- **Esperado:** Não foi possível criar a imagem | retorno `1`.
- **O que demonstrar:** Largura 10.050 > 10.000.

### T29 — VÍDEO
```bash
./gerar_codigo 40170725 0 100 2000 demo_ean8/area.pbm
```
- **Esperado:** Não foi possível criar a imagem | retorno `1`.
- **O que demonstrar:** Área 13.400.000 > 10.000.000; dimensões individuais válidas.

### T30 — VÍDEO
```bash
./gerar_codigo 40170725 4 3 50 demo_ean8/obstrucao.pbm/saida.pbm
```
- **Esperado:** Não foi possível verificar o arquivo de destino | retorno `1`.
- **O que demonstrar:** Componente do caminho é arquivo, não diretório (Linux).

### T31 — VÍDEO
```bash
./gerar_codigo 40170725 4 3 50 demo_ean8/pasta_ausente/saida.pbm
```
- **Esperado:** Não foi possível salvar a imagem | retorno `1`.
- **O que demonstrar:** Pasta inexistente; fopen em escrita falha.


## E — Erros do extrator

### T32 — VÍDEO
```bash
./ler_codigo
```
- **Esperado:** Arquivo de entrada não informado | retorno `1`.
- **O que demonstrar:** Argumento obrigatório ausente.

### T33 — VÍDEO
```bash
./ler_codigo codigo.pbm extra
```
- **Esperado:** Quantidade excessiva de argumentos | retorno `1`.
- **O que demonstrar:** Extrator aceita um arquivo.

### T34 — VÍDEO
```bash
./ler_codigo demo_ean8/inexistente.pbm
```
- **Esperado:** Não foi possível carregar a imagem PBM | retorno `1`.
- **O que demonstrar:** Arquivo não existe.

### T35 — VÍDEO
```bash
./ler_codigo demo_ean8/formato_invalido.pbm
```
- **Esperado:** Não foi possível carregar a imagem PBM | retorno `1`.
- **O que demonstrar:** Formato P2, não P1.

### T36 — ENSAIO
```bash
./ler_codigo demo_ean8/separador_invalido.pbm
```
- **Esperado:** Não foi possível carregar a imagem PBM | retorno `1`.
- **O que demonstrar:** P1 sem separador.

### T37 — VÍDEO
```bash
./ler_codigo demo_ean8/dimensao_invalida.pbm
```
- **Esperado:** Não foi possível carregar a imagem PBM | retorno `1`.
- **O que demonstrar:** Dimensão zero.

### T38 — ENSAIO
```bash
./ler_codigo demo_ean8/dimensao_texto.pbm
```
- **Esperado:** Não foi possível carregar a imagem PBM | retorno `1`.
- **O que demonstrar:** Dimensão não numérica.

### T39 — ENSAIO
```bash
./ler_codigo demo_ean8/dimensao_grande.pbm
```
- **Esperado:** Não foi possível carregar a imagem PBM | retorno `1`.
- **O que demonstrar:** Dimensão acima do limite.

### T40 — VÍDEO
```bash
./ler_codigo demo_ean8/pixel_invalido.pbm
```
- **Esperado:** Não foi possível carregar a imagem PBM | retorno `1`.
- **O que demonstrar:** Pixel diferente de 0/1.

### T41 — VÍDEO
```bash
./ler_codigo demo_ean8/truncado.pbm
```
- **Esperado:** Não foi possível carregar a imagem PBM | retorno `1`.
- **O que demonstrar:** Menos pixels que o declarado.

### T42 — VÍDEO
```bash
./ler_codigo demo_ean8/extra.pbm
```
- **Esperado:** Não foi possível carregar a imagem PBM | retorno `1`.
- **O que demonstrar:** Mais pixels que o declarado.

### T43 — VÍDEO
```bash
./ler_codigo demo_ean8/branco.pbm
```
- **Esperado:** Nenhum código EAN-8 válido encontrado | retorno `2`.
- **O que demonstrar:** Imagem válida sem barras.

### T44 — ENSAIO
```bash
./ler_codigo demo_ean8/largura_invalida.pbm
```
- **Esperado:** Nenhum código EAN-8 válido encontrado | retorno `2`.
- **O que demonstrar:** Largura candidata não divisível por 67.

### T45 — VÍDEO
```bash
./ler_codigo demo_ean8/modulo_irregular.pbm
```
- **Esperado:** Nenhum código EAN-8 válido encontrado | retorno `2`.
- **O que demonstrar:** Largura divisível, mas módulos não uniformes.

### T46 — VÍDEO
```bash
./ler_codigo demo_ean8/marcador_invalido.pbm
```
- **Esperado:** Nenhum código EAN-8 válido encontrado | retorno `2`.
- **O que demonstrar:** Marcador inicial alterado.

### T47 — ENSAIO
```bash
./ler_codigo demo_ean8/lcode_invalido.pbm
```
- **Esperado:** Nenhum código EAN-8 válido encontrado | retorno `2`.
- **O que demonstrar:** Grupo L não existe na tabela.

### T48 — ENSAIO
```bash
./ler_codigo demo_ean8/rcode_invalido.pbm
```
- **Esperado:** Nenhum código EAN-8 válido encontrado | retorno `2`.
- **O que demonstrar:** Grupo R não existe na tabela.

### T49 — VÍDEO
```bash
./ler_codigo demo_ean8/dv_invalido.pbm
```
- **Esperado:** Nenhum código EAN-8 válido encontrado | retorno `2`.
- **O que demonstrar:** Estrutura válida, DV incorreto.

### T50 — VÍDEO
```bash
./ler_codigo demo_ean8/linha_posterior.pbm
```
- **Esperado:** 40170725 | retorno `0`.
- **O que demonstrar:** Ignora linha inválida e encontra a próxima.

## Verificações visuais (durante B)
Depois de T04–T06, abra `codigo.pbm` no visualizador e aponte margens brancas, barras verticais e ausência de dígitos desenhados; abra também o arquivo como texto no editor, mostrando `P1`, `209 58` e os pixels. Depois de T07–T09, faça o mesmo com `demo_ean8/personalizado.pbm` e compare a altura e a escala. Se o editor não visualizar PBM, use um visualizador instalado previamente. T10–T11 é um caso de borda matemático; não é uma imagem para impressão comercial.

## Mapa dos critérios do enunciado (p. 9–10)
| Critério | Evidência no vídeo | Explicação nos slides |
|---|---|---|
| Argumentos e valores padrão | T02–T09, T17–T26, T32–T33 | 09–14, 21, 31 |
| Validação e codificação do EAN-8 | T04–T12, T19–T21, T49 | 04–08, 28–30 |
| Transformação em imagem e gravação | T04–T11 e visualização; T13–T16, T27–T31 | 15–20 |
| Leitura, presença de código, largura e identificação | T06, T09, T11–T12, T32–T50 | 21–30 |
| Definições comuns, compilação separada | GitHub, editor, T01 | 03–04, 32 |
| Alocação e desalocação | Explicação do código (não deduzir ausência de vazamentos só pelos testes) | 15–17, 19–25 |
| Organização e documentação | GitHub, README, fontes e comentários; T02–T03 | 03, 31–33 |
| GitHub (extra, até 2 pontos para extras no conjunto) | Árvore, README e histórico realmente visíveis | 33 |

**Não afirmar** que todos os pontos adicionais foram implementados: P4, interface gráfica e dígitos sob as barras estão fora do escopo. Não prometer nota. Após o vídeo, confira áudio, legibilidade, completude e submissão pelo Classroom (arquivo de vídeo ou link não listado do YouTube).
