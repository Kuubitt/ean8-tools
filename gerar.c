// gerar.c
//
// Programa que gera uma imagem PBM (P1) contendo o código de barras EAN-8 de
// um identificador.
//
// Uso:
//   ./gerar <identificador_8_digitos> [espacamento_lateral] [pixels_por_area]
//           [altura_codigo] [arquivo_saida]
//
// Somente o identificador é obrigatório. Os demais argumentos, se omitidos,
// assumem os valores padrão definidos abaixo.

#include "ean8.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Valores padrão dos argumentos opcionais
#define ESPACAMENTO_PADRAO 4                  // margem lateral, em pixels
#define PIXELS_POR_AREA_PADRAO 3              // largura de cada módulo, em pixels
#define ALTURA_PADRAO 50                      // altura das barras, em pixels
#define ARQUIVO_SAIDA_PADRAO "codigo_ean8.pbm" // nome do arquivo gerado

// Mostra na saída de erro como o programa deve ser usado.
static void exibir_uso(const char *prog) {
    fprintf(stderr,
            "Uso: %s <identificador_8_digitos> [espacamento_lateral] [pixels_por_area] [altura_codigo] [arquivo_saida]\n",
            prog);
}

// Converte um texto em inteiro positivo (de 1 a 10000).
// Retorna false se o texto estiver vazio, tiver algo que não seja dígito ou
// estiver fora do intervalo. O resultado é entregue em *valor_out.
static bool parse_inteiro_positivo(const char *str, int *valor_out) {
    if (!str || *str == '\0') {
        return false;
    }
    // Garante que todos os caracteres são dígitos (rejeita sinal, letras...)
    for (const char *p = str; *p; p++) {
        if (!isdigit((unsigned char)*p)) {
            return false;
        }
    }
    char *endptr = NULL;
    long val = strtol(str, &endptr, 10);
    if (*endptr != '\0' || val <= 0 || val > 10000) {
        return false;
    }
    *valor_out = (int)val;
    return true;
}

// Verifica se um arquivo já existe, tentando abri-lo para leitura.
static bool arquivo_existe(const char *caminho) {
    FILE *fp = fopen(caminho, "r");
    if (fp) {
        fclose(fp);
        return true;
    }
    return false;
}

// Pergunta ao usuário se o arquivo existente pode ser sobrescrito.
// Retorna true apenas se a resposta for "s" ou "sim". Para "n", "nao" ou
// qualquer outra resposta, mostra "arquivo resultante já existe" e retorna
// false.
static bool confirmar_sobrescrita(const char *caminho) {
    printf("O arquivo '%s' já existe. Deseja sobrescrevê-lo? (s/n): ", caminho);
    fflush(stdout);

    char resposta[64];
    if (!fgets(resposta, sizeof(resposta), stdin)) {
        return false; // não conseguiu ler a resposta
    }

    // Remove espaços e quebras de linha
    size_t len = strlen(resposta);
    while (len > 0 && isspace((unsigned char)resposta[len - 1])) {
        resposta[--len] = '\0'; // tira espaços do final
    }
    char *ini = resposta;
    while (*ini && isspace((unsigned char)*ini)) {
        ini++; // pula espaços do início
    }

    // Converte para minúsculas para aceitar "S", "Sim", "N" etc.
    for (char *p = ini; *p; p++) {
        *p = (char)tolower((unsigned char)*p);
    }

    if (strcmp(ini, "nao") == 0 || strcmp(ini, "não") == 0 || strcmp(ini, "n") == 0) {
        fprintf(stderr, "arquivo resultante já existe\n");
        return false;
    }

    if (strcmp(ini, "sim") == 0 || strcmp(ini, "s") == 0) {
        return true;
    }

    // Resposta não reconhecida: por segurança, não sobrescreve
    fprintf(stderr, "arquivo resultante já existe\n");
    return false;
}

int main(int argc, char *argv[]) {
    // Precisa do identificador (argc >= 2) e aceita no máximo 4 opcionais
    if (argc < 2 || argc > 6) {
        exibir_uso(argv[0]);
        return 1;
    }

    // --- Validação do identificador (cada problema tem sua mensagem) ---
    const char *identificador = argv[1];
    if (strlen(identificador) != EAN8_DIGITOS) {
        fprintf(stderr, "Erro: o identificador deve possuir exatamente 8 dígitos.\n");
        return 1;
    }
    for (int i = 0; i < EAN8_DIGITOS; i++) {
        if (!isdigit((unsigned char)identificador[i])) {
            fprintf(stderr, "Erro: o identificador contém valores não numéricos.\n");
            return 1;
        }
    }
    if (!validar_identificador_ean8(identificador)) {
        fprintf(stderr, "Erro: o dígito verificador do identificador é inválido.\n");
        return 1;
    }

    // --- Argumentos opcionais: começam com os valores padrão ---
    int espacamento = ESPACAMENTO_PADRAO;
    int pixels_area = PIXELS_POR_AREA_PADRAO;
    int altura_codigo = ALTURA_PADRAO;
    const char *nome_arquivo = ARQUIVO_SAIDA_PADRAO;

    // Cada argumento informado substitui o padrão, se for válido
    if (argc >= 3 && !parse_inteiro_positivo(argv[2], &espacamento)) {
        fprintf(stderr, "Erro: espaçamento lateral inválido.\n");
        return 1;
    }
    if (argc >= 4 && !parse_inteiro_positivo(argv[3], &pixels_area)) {
        fprintf(stderr, "Erro: quantidade de pixels por área inválida.\n");
        return 1;
    }
    if (argc >= 5 && !parse_inteiro_positivo(argv[4], &altura_codigo)) {
        fprintf(stderr, "Erro: altura do código de barras inválida.\n");
        return 1;
    }
    if (argc >= 6) {
        nome_arquivo = argv[5];
    }

    // --- Se o arquivo já existe, pede confirmação antes de sobrescrever ---
    if (arquivo_existe(nome_arquivo)) {
        if (!confirmar_sobrescrita(nome_arquivo)) {
            return 1;
        }
    }

    // --- Codificação: identificador -> 67 módulos ('0'/'1') ---
    char sequencia[EAN8_MODULOS_TOTAIS + 1];
    if (!construir_sequencia_ean8(identificador, sequencia)) {
        fprintf(stderr, "Erro: falha ao codificar o identificador EAN-8.\n");
        return 1;
    }

    // --- Dimensões da imagem ---
    // largura = 67 módulos x pixels por módulo + margem nos dois lados
    // altura  = altura das barras + margem em cima e embaixo
    int largura_codigo = EAN8_MODULOS_TOTAIS * pixels_area;
    int largura_total = largura_codigo + 2 * espacamento;
    int altura_total = altura_codigo + 2 * espacamento;

    ImagemPBM *img = criar_imagem_pbm(largura_total, altura_total);
    if (!img) {
        fprintf(stderr, "Erro: falha na alocação dinâmica de memória para a imagem.\n");
        return 1;
    }

    // --- Desenho das barras ---
    // A matriz já vem inicializada com 0 (branco) via calloc.
    // Para cada linha da área do código, cada módulo vira pixels_area
    // pixels consecutivos, pretos se o bit for '1'.
    for (int y = espacamento; y < espacamento + altura_codigo; y++) {
        for (int m = 0; m < EAN8_MODULOS_TOTAIS; m++) {
            int bit = (sequencia[m] == '1') ? 1 : 0;
            for (int p = 0; p < pixels_area; p++) {
                int x = espacamento + m * pixels_area + p;
                img->pixeis[y][x] = bit;
            }
        }
    }

    // --- Gravação do arquivo e liberação da memória ---
    if (!escrever_imagem_pbm(nome_arquivo, img)) {
        fprintf(stderr, "Erro: não foi possível escrever o ficheiro PBM '%s'.\n", nome_arquivo);
        destruir_imagem_pbm(img);
        return 1;
    }

    destruir_imagem_pbm(img);
    printf("Imagem '%s' gerada com sucesso para o código %s.\n", nome_arquivo, identificador);
    return 0;
}
