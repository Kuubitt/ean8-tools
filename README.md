# ean8-tools

Projeto desenvolvido para a disciplina de **Introdução às Técnicas de Programação**, composto por dois programas modulares em C que compartilham estruturas e funções comuns por meio de um módulo reutilizável (`ean8.h` e `ean8.c`).

- **`gerar`**: valida um identificador numérico de 8 dígitos (incluindo o dígito verificador) e gera uma imagem no formato PBM (`P1`) contendo o código de barras EAN-8 com margens configuráveis.
- **`extrair`**: lê uma imagem PBM (`P1`), identifica a largura da área do código de barras, extrai e valida o identificador EAN-8 e o imprime na saída padrão.

## Estrutura do Projeto

- `ean8.h` — Definição da estrutura `ImagemPBM`, constantes do padrão EAN-8 e protótipos das funções compartilhadas.
- `ean8.c` — Implementação da validação do dígito verificador, codificação/decodificação (`L-code` e `R-code`), alocação/liberação dinâmica de memória, leitura/escrita PBM (`P1`) e extração do código.
- `gerar.c` — Programa de linha de comando responsável pela validação de argumentos, verificação de sobrescrita de arquivo e geração da imagem PBM.
- `extrair.c` — Programa de linha de comando responsável pela leitura do arquivo PBM e exibição do identificador extraído.
- `Makefile` — Automação da compilação separada e limpeza de arquivos auxiliares.

## Compilação

Com um compilador C (`gcc`) e `make` disponíveis no terminal, navegue até o diretório raiz do projeto e compile:

```bash
make
```
Caso prefira compilar manualmente em etapas separadas:
```
gcc -Wall -Wextra -std=c11 -c ean8.c -o ean8.o
gcc -Wall -Wextra -std=c11 gerar.c ean8.o -o gerar
gcc -Wall -Wextra -std=c11 extrair.c ean8.o -o extrair
```

## Como Usar
### Gerar o código de barras
```
./gerar <identificador_8_digitos> [espacamento_lateral] [pixels_por_area] [altura_codigo] [arquivo_saida.pbm]
```
Exemplos:
```
./gerar 40170725
./gerar 40170725 4 3 50 codigo_ean8.pbm
```
Os parâmetros opcionais assumem os valores padrão espacamento_lateral = 4, pixels_por_area = 3, altura_codigo = 50 e arquivo_saida.pbm = codigo_ean8.pbm. Se o arquivo de destino já existir, o programa solicita confirmação antes de sobrescrever; caso seja recusado, exibe "arquivo resultante já existe" sem alterar o arquivo.
### Extrair o código de barras
``` 
./extrair <arquivo.pbm>
```
Exemplo:
```
./extrair codigo_ean8.pbm
```
