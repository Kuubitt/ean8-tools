#include "ean8.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ESPACAMENTO_PADRAO 4
#define PIXELS_POR_AREA_PADRAO 3
#define ALTURA_PADRAO 50
#define ARQUIVO_SAIDA_PADRAO "codigo_ean8.pbm"

static void exibir_uso(const char *prog) {
    fprintf(stderr,
            "Uso: %s <identificador_8_digitos> [espacamento_lateral] [pixels_por_area] [altura_codigo] [arquivo_saida]\n",
            prog);
}

static bool parse_inteiro_positivo(const char *str, int *valor_out) {
    if (!str || *str == '\0') {
        return false;
    }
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

static bool arquivo_existe(const char *caminho) {
    FILE *fp = fopen(caminho, "r");
    if (fp) {
        fclose(fp);
        return true;
    }
    return false;
}

static bool confirmar_sobrescrita(const char *caminho) {
    printf("O arquivo '%s' já existe. Deseja sobrescrevê-lo? (s/n): ", caminho);
    fflush(stdout);

    char resposta[64];
    if (!fgets(resposta, sizeof(resposta), stdin)) {
        return false;
    }

    /* Remove espaços e quebras de linha */
    size_t len = strlen(resposta);
    while (len > 0 && isspace((unsigned char)resposta[len - 1])) {
        resposta[--len] = '\0';
    }
    char *ini = resposta;
    while (*ini && isspace((unsigned char)*ini)) {
        ini++;
    }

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

    fprintf(stderr, "arquivo resultante já existe\n");
    return false;
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 6) {
        exibir_uso(argv[0]);
        return 1;
    }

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

    int espacamento = ESPACAMENTO_PADRAO;
    int pixels_area = PIXELS_POR_AREA_PADRAO;
    int altura_codigo = ALTURA_PADRAO;
    const char *nome_arquivo = ARQUIVO_SAIDA_PADRAO;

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

    if (arquivo_existe(nome_arquivo)) {
        if (!confirmar_sobrescrita(nome_arquivo)) {
            return 1;
        }
    }

    char sequencia[EAN8_MODULOS_TOTAIS + 1];
    if (!construir_sequencia_ean8(identificador, sequencia)) {
        fprintf(stderr, "Erro: falha ao codificar o identificador EAN-8.\n");
        return 1;
    }

    int largura_codigo = EAN8_MODULOS_TOTAIS * pixels_area;
    int largura_total = largura_codigo + 2 * espacamento;
    int altura_total = altura_codigo + 2 * espacamento;

    ImagemPBM *img = criar_imagem_pbm(largura_total, altura_total);
    if (!img) {
        fprintf(stderr, "Erro: falha na alocação dinâmica de memória para a imagem.\n");
        return 1;
    }

    /* A matriz já vem inicializada com 0 (branco) via calloc */ 
    for (int y = espacamento; y < espacamento + altura_codigo; y++) {
        for (int m = 0; m < EAN8_MODULOS_TOTAIS; m++) {
            int bit = (sequencia[m] == '1') ? 1 : 0;
            for (int p = 0; p < pixels_area; p++) {
                int x = espacamento + m * pixels_area + p;
                img->pixeis[y][x] = bit;
            }
        }
    }

    if (!escrever_imagem_pbm(nome_arquivo, img)) {
        fprintf(stderr, "Erro: não foi possível escrever o ficheiro PBM '%s'.\n", nome_arquivo);
        destruir_imagem_pbm(img);
        return 1;
    }

    destruir_imagem_pbm(img);
    printf("Imagem '%s' gerada com sucesso para o código %s.\n", nome_arquivo, identificador);
    return 0;
}
