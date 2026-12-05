# Projeto EAN-8

Projeto da terceira unidade de Introdução às Técnicas de Programação (ITP), desenvolvido em C. O objetivo é gerar códigos de barras EAN-8 em imagens PBM e recuperar seus identificadores por meio da leitura dessas imagens.

## Funcionalidades

- Geração de códigos EAN-8 com validação dos oito dígitos e do dígito verificador.
- Personalização da margem, da largura dos módulos, da altura das barras e do nome do arquivo.
- Confirmação antes de sobrescrever um arquivo existente.
- Leitura de imagens PBM ASCII (P1), com pixels consecutivos ou separados por espaços e comentários.
- Detecção e decodificação de códigos horizontais com módulos uniformes, preservando zeros à esquerda.
- Compartilhamento de funções entre dois programas com compilação independente.
- Ajuda integrada (`--help`) nos dois executáveis, com descrição dos argumentos, exemplos e códigos de retorno.
- Mensagens de erro explicativas enviadas à saída de erros (`stderr`).

## Requisitos e compilação

Os comandos abaixo consideram Linux ou um ambiente compatível, com GCC (C11) e GNU Make. Não são necessárias bibliotecas externas. Após clonar ou baixar o repositório, abra o terminal na raiz do projeto.

```bash
git clone https://github.com/KauanRafael26/Codigo-de-Barras-EAN8.git
cd Codigo-de-Barras-EAN8
```

O Git é necessário apenas para a opção de clonagem; o projeto também pode ser baixado como ZIP pelo GitHub.

### Com Makefile

```bash
make
```

São criados dois executáveis: `gerar_codigo` e `ler_codigo`.

Para compilar apenas um programa:

```bash
make gerar_codigo
make ler_codigo
```

Para remover os executáveis e recompilar:

```bash
make clean
make
```

O alvo `clean` não remove arquivos-fonte nem imagens PBM.

### Compilação manual (sem Make)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic gerar_codigo.c ean8.c pbm.c util.c -o gerar_codigo
gcc -std=c11 -Wall -Wextra -Wpedantic ler_codigo.c ean8.c pbm.c util.c -o ler_codigo
```

## Ajuda no terminal

Após compilar, consulte a sintaxe, os argumentos, os exemplos de uso e os códigos de retorno:

```bash
./gerar_codigo --help
./ler_codigo --help
```

A opção `--help` deve ser informada sozinha. Ela exibe a ajuda e encerra o programa com código de retorno `0`, sem gerar ou ler uma imagem.

## Uso do gerador

Sintaxe (colchetes indicam argumentos opcionais; não os digite):

```text
./gerar_codigo IDENTIFICADOR [MARGEM [PIXELS_POR_MODULO [ALTURA_BARRAS [ARQUIVO.pbm]]]]
```

| Argumento | Descrição | Valor padrão |
| --- | --- | --- |
| `IDENTIFICADOR` | Oito dígitos numéricos, incluindo o dígito verificador válido | Obrigatório |
| `MARGEM` | Margem branca ao redor do código, em pixels; inteiro maior ou igual a zero | `4` |
| `PIXELS_POR_MODULO` | Largura de um módulo em pixels; inteiro positivo | `3` |
| `ALTURA_BARRAS` | Altura das barras em pixels; inteiro positivo | `50` |
| `ARQUIVO.pbm` | Nome ou caminho de saída, terminado em `.pbm` (minúsculas) | `codigo.pbm` |

Os argumentos são posicionais. Para personalizar um argumento mais à direita, informe também os anteriores. O diretório de destino deve existir.

### Exemplos

Gerar `codigo.pbm` com os parâmetros padrão:

```bash
./gerar_codigo 40170725
```

Alterar somente a margem:

```bash
./gerar_codigo 40170725 8
```

Personalizar todas as opções:

```bash
./gerar_codigo 01234565 5 2 80 produto.pbm
```

Usar um nome com espaços (entre aspas):

```bash
./gerar_codigo 40170725 4 3 50 "meu codigo.pbm"
```

Se o arquivo já existir, o programa solicitará confirmação. Digite `s` ou `S` e pressione Enter para sobrescrever. Qualquer outra resposta cancela a operação e preserva o arquivo anterior. Quando o gerador salva uma imagem com sucesso, encerra com código de retorno `0`, sem imprimir uma mensagem de confirmação. A pergunta de sobrescrita, quando necessária, é exibida na saída padrão.

## Uso do extrator

Sintaxe:

```text
./ler_codigo ARQUIVO
```

O extrator recebe exatamente um argumento: o caminho para uma imagem PBM ASCII (P1). O conteúdo do arquivo é validado; a extensão, por si só, não determina o formato.

```bash
./ler_codigo produto.pbm
```

Saída esperada, considerando o exemplo anterior:

```text
01234565
```

O extrator imprime somente o identificador quando encontra um código válido.

## Exemplo completo

```bash
make
./gerar_codigo 01234565 4 3 50 teste.pbm
./ler_codigo teste.pbm
```

Resultado esperado da extração:

```text
01234565
```

O exemplo produz uma imagem de 209 × 58 pixels. O identificador mantém o zero inicial. Use um nome de teste que não corresponda a um arquivo importante.

## Formato e limites

A versão atual utiliza o formato PBM ASCII (P1), em que `0` representa um pixel branco e `1` representa um pixel preto. Cada código EAN-8 possui 67 módulos.

As dimensões da imagem gerada são calculadas por:

- Largura = 67 × pixels por módulo + 2 × margem.
- Altura = altura das barras + 2 × margem.

O gerador e o extrator compartilham os mesmos limites: até 10.000 pixels por dimensão e até 10.000.000 de pixels no total, sujeitos à disponibilidade de memória.

O extrator foi desenvolvido para imagens digitais com códigos horizontais, módulos uniformes e pelo menos uma linha em que não haja pixels pretos externos ao código. Não é um leitor de fotografias, códigos rotacionados ou imagens em formatos como PNG e JPEG.

## Erros comuns

Os erros são enviados a `stderr`. Quando o problema está nos argumentos, o programa indica também o comando `--help`. O extrator envia apenas o identificador a `stdout` quando a extração é bem-sucedida; a ajuda e a confirmação de sobrescrita também utilizam `stdout` nos respectivos programas.

Por exemplo:

```text
$ ./gerar_codigo 40170725 -5
Erro: Margem inválida.
Informe um número inteiro maior ou igual a zero.
Consulte './gerar_codigo --help' para mais informações.
```

| Problema | Como corrigir |
| --- | --- |
| Identificador ausente ou comprimento incorreto | Informe exatamente oito dígitos. |
| Caracteres inválidos | Utilize apenas os dígitos de 0 a 9. |
| Dígito verificador incorreto | Confira o último dígito do identificador. |
| Quantidade excessiva de argumentos | Informe somente os argumentos previstos na sintaxe. |
| Margem inválida | Use um inteiro maior ou igual a zero. |
| Largura do módulo ou altura inválida | Use inteiros maiores que zero. |
| Nome de saída inválido | Termine o nome com `.pbm` em minúsculas. |
| Falha ao criar a imagem | Verifique os limites de dimensões e a memória disponível. |
| Arquivo já existe | Escolha outro nome ou confirme a sobrescrita. |
| Falha de leitura ou salvamento | Confira o caminho, as permissões e, na leitura, o formato P1. |
| Nenhum EAN-8 válido encontrado | Confira a orientação, a uniformidade dos módulos e a validade do código. |

### Códigos de saída

| Programa | `0` | `1` | `2` |
| --- | --- | --- | --- |
| `gerar_codigo` | Sucesso ou ajuda | Erro ou cancelamento | — |
| `ler_codigo` | Sucesso ou ajuda | Argumentos incorretos ou falha de leitura | Nenhum EAN-8 válido encontrado |

Em um shell compatível com Bash, `echo $?` exibe o código de retorno do último comando.

É possível separar o identificador e as mensagens de erro:

```bash
./ler_codigo teste.pbm > identificador.txt 2> erros.txt
```

## Organização do código

```text
Codigo-de-Barras-EAN8/
├── gerar_codigo.c
├── ler_codigo.c
├── ean8.c
├── ean8.h
├── pbm.c
├── pbm.h
├── util.c
├── util.h
├── Makefile
├── README.md
└── .gitignore
```

O diretório `exemplos/` pode ser incluído para armazenar imagens de demonstração. Os executáveis são criados localmente por `make` e não precisam ser versionados.

| Arquivos | Responsabilidade |
| --- | --- |
| `gerar_codigo.c` | Argumentos, geração da imagem e salvamento. |
| `ler_codigo.c` | Leitura, extração dos módulos e apresentação do identificador. |
| `ean8.c` e `ean8.h` | Validação, cálculo do dígito verificador, codificação e decodificação. |
| `pbm.c` e `pbm.h` | Estrutura `Imagem`, alocação, liberação, leitura e escrita de PBM. |
| `util.c` e `util.h` | Conversão de inteiros, validação de nomes, confirmação de sobrescrita e mensagens de erro. |
| `Makefile` | Compilação dos dois programas. |
| `.gitignore` | Exclusão de executáveis, arquivos intermediários e imagens geradas. |

## Versionamento

O repositório armazena os arquivos-fonte, os cabeçalhos, o Makefile e a documentação. Os executáveis são gerados localmente pela compilação. Imagens selecionadas para demonstração podem ser mantidas em `exemplos/`.

## Escopo

Esta versão contempla a geração e a extração de códigos EAN-8 em PBM ASCII (P1), por linha de comando. A renderização de dígitos abaixo das barras, o formato PBM binário (P4) e uma interface gráfica não fazem parte do escopo.
