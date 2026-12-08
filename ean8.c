#include "ean8.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *L_CODE[10] = {
    "0001101", /* 0 */
    "0011001", /* 1 */
    "0010011", /* 2 */
    "0111101", /* 3 */
    "0100011", /* 4 */
    "0110001", /* 5 */
    "0101111", /* 6 */
    "0111011", /* 7 */
    "0110111", /* 8 */
    "0001011"  /* 9 */
};

static const char *R_CODE[10] = {
    "1110010", /* 0 */
    "1100110", /* 1 */
    "1101100", /* 2 */
    "1000010", /* 3 */
    "1011100", /* 4 */
    "1001110", /* 5 */
    "1010000", /* 6 */
    "1000100", /* 7 */
    "1001000", /* 8 */
    "1110100"  /* 9 */
};

ImagemPBM *criar_imagem_pbm(int largura, int altura) {
    if (largura <= 0 || altura <= 0) {
        return NULL;
    }

    ImagemPBM *img = (ImagemPBM *)malloc(sizeof(ImagemPBM));
    if (!img) {
        return NULL;
    }

    img->largura = largura;
    img->altura = altura;
    img->pixeis = (int **)malloc((size_t)altura * sizeof(int *));
    if (!img->pixeis) {
        free(img);
        return NULL;
    }

    for (int y = 0; y < altura; y++) {
        img->pixeis[y] = (int *)calloc((size_t)largura, sizeof(int));
        if (!img->pixeis[y]) {
            for (int k = 0; k < y; k++) {
                free(img->pixeis[k]);
            }
            free(img->pixeis);
            free(img);
            return NULL;
        }
    }

    return img;
}

void destruir_imagem_pbm(ImagemPBM *img) {
    if (!img) {
        return;
    }
    if (img->pixeis) {
        for (int y = 0; y < img->altura; y++) {
            free(img->pixeis[y]);
        }
        free(img->pixeis);
    }
    free(img);
}

static int proximo_token_pbm(FILE *fp, char *buf, size_t tam_buf) {
    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '#') {
            /* Ignora comentários até ao fim da linha */ 
            while ((c = fgetc(fp)) != EOF && c != '\n') {
            }
        } else if (!isspace(c)) {
            size_t idx = 0;
            buf[idx++] = (char)c;
            while (idx + 1 < tam_buf && (c = fgetc(fp)) != EOF && !isspace(c) && c != '#') {
                buf[idx++] = (char)c;
            }
            if (c == '#') {
                ungetc(c, fp);
            }
            buf[idx] = '\0';
            return 1;
        }
    }
    return 0;
}

bool ler_imagem_pbm(const char *caminho, ImagemPBM **img_out) {
    if (!caminho || !img_out) {
        return false;
    }

    FILE *fp = fopen(caminho, "r");
    if (!fp) {
        return false;
    }

    char token[64];
    if (!proximo_token_pbm(fp, token, sizeof(token)) || strcmp(token, "P1") != 0) {
        fclose(fp);
        return false;
    }

    if (!proximo_token_pbm(fp, token, sizeof(token))) {
        fclose(fp);
        return false;
    }
    char *endptr = NULL;
    long largura = strtol(token, &endptr, 10);
    if (*token == '\0' || *endptr != '\0' || largura <= 0 || largura > 100000) {
        fclose(fp);
        return false;
    }

    if (!proximo_token_pbm(fp, token, sizeof(token))) {
        fclose(fp);
        return false;
    }
    long altura = strtol(token, &endptr, 10);
    if (*token == '\0' || *endptr != '\0' || altura <= 0 || altura > 100000) {
        fclose(fp);
        return false;
    }

    ImagemPBM *img = criar_imagem_pbm((int)largura, (int)altura);
    if (!img) {
        fclose(fp);
        return false;
    }

    /* Lê os pixeis (0 ou 1) ignorando espaços/quebras de linha */
    for (int y = 0; y < img->altura; y++) {
        for (int x = 0; x < img->largura; x++) {
            int c;
            bool leu_pixel = false;
            while ((c = fgetc(fp)) != EOF) {
                if (c == '#') {
                    while ((c = fgetc(fp)) != EOF && c != '\n') {
                    }
                } else if (!isspace(c)) {
                    if (c == '0') {
                        img->pixeis[y][x] = 0;
                        leu_pixel = true;
                        break;
                    } else if (c == '1') {
                        img->pixeis[y][x] = 1;
                        leu_pixel = true;
                        break;
                    } else {
                        destruir_imagem_pbm(img);
                        fclose(fp);
                        return false;
                    }
                }
            }
            if (!leu_pixel) {
                destruir_imagem_pbm(img);
                fclose(fp);
                return false;
            }
        }
    }

    /* Verifica se existem caracteres inválidos/extra inesperados além de espaços/comentários */
    char extra[16];
    if (proximo_token_pbm(fp, extra, sizeof(extra))) {
        destruir_imagem_pbm(img);
        fclose(fp);
        return false;
    }

    fclose(fp);
    *img_out = img;
    return true;
}

bool escrever_imagem_pbm(const char *caminho, const ImagemPBM *img) {
    if (!caminho || !img || !img->pixeis) {
        return false;
    }

    FILE *fp = fopen(caminho, "w");
    if (!fp) {
        return false;
    }

    fprintf(fp, "P1\n%d %d\n", img->largura, img->altura);
    for (int y = 0; y < img->altura; y++) {
        for (int x = 0; x < img->largura; x++) {
            fputc(img->pixeis[y][x] ? '1' : '0', fp);
        }
        fputc('\n', fp);
    }

    fclose(fp);
    return true;
}

int calcular_digito_verificador(const char *sete_digitos) {
    int soma = 0;
    /* Índices 0, 2, 4, 6 correspondem às 1ª, 3ª, 5ª e 7ª posições (peso 3) */
    /* Índices 1, 3, 5 correspondem às 2ª, 4ª e 6ª posições (peso 1) */
    for (int i = 0; i < 7; i++) {
        int digito = sete_digitos[i] - '0';
        int peso = (i % 2 == 0) ? 3 : 1;
        soma += peso * digito;
    }
    int resto = soma % 10;
    return (resto == 0) ? 0 : (10 - resto);
}

bool validar_identificador_ean8(const char *identificador) {
    if (!identificador) {
        return false;
    }
    if (strlen(identificador) != EAN8_DIGITOS) {
        return false;
    }
    for (int i = 0; i < EAN8_DIGITOS; i++) {
        if (!isdigit((unsigned char)identificador[i])) {
            return false;
        }
    }

    int calculado = calcular_digito_verificador(identificador);
    int informado = identificador[7] - '0';
    return calculado == informado;
}

bool construir_sequencia_ean8(const char *identificador, char *sequencia_out) {
    if (!validar_identificador_ean8(identificador) || !sequencia_out) {
        return false;
    }

    size_t pos = 0;

    /* Marcador inicial: 101 */
    memcpy(sequencia_out + pos, "101", 3);
    pos += 3;

    /* 4 primeiros dígitos com L-code */
    for (int i = 0; i < 4; i++) {
        int d = identificador[i] - '0';
        memcpy(sequencia_out + pos, L_CODE[d], BITS_POR_DIGITO);
        pos += BITS_POR_DIGITO;
    }

    /* Marcador central: 01010 */
    memcpy(sequencia_out + pos, "01010", 5);
    pos += 5;

    /* 4 últimos dígitos com R-code */
    for (int i = 4; i < 8; i++) {
        int d = identificador[i] - '0';
        memcpy(sequencia_out + pos, R_CODE[d], BITS_POR_DIGITO);
        pos += BITS_POR_DIGITO;
    }

    /* Marcador final: 101 */
    memcpy(sequencia_out + pos, "101", 3);
    pos += 3;

    sequencia_out[pos] = '\0';
    return true;
}

static int casar_digito_l(const char *padrao) {
    for (int d = 0; d < 10; d++) {
        if (strncmp(padrao, L_CODE[d], BITS_POR_DIGITO) == 0) {
            return d;
        }
    }
    return -1;
}

static int casar_digito_r(const char *padrao) {
    for (int d = 0; d < 10; d++) {
        if (strncmp(padrao, R_CODE[d], BITS_POR_DIGITO) == 0) {
            return d;
        }
    }
    return -1;
}

static bool decodificar_linha_bits(const char *bits, int total_bits, char *identificador_out) {
    if (total_bits != EAN8_MODULOS_TOTAIS) {
        return false;
    }

    /* Verifica marcador inicial (101), marcador central (01010) e marcador final (101) */
    if (strncmp(bits, "101", 3) != 0) {
        return false;
    }
    if (strncmp(bits + 3 + 28, "01010", 5) != 0) {
        return false;
    }
    if (strncmp(bits + 3 + 28 + 5 + 28, "101", 3) != 0) {
        return false;
    }

    /* 4 primeiros dígitos (L-code) */
    int offset = 3;
    for (int i = 0; i < 4; i++) {
        int d = casar_digito_l(bits + offset);
        if (d < 0) {
            return false;
        }
        identificador_out[i] = (char)('0' + d);
        offset += BITS_POR_DIGITO;
    }

    /* Salta marcador central (5 módulos) */
    offset += 5;

    /* 4 últimos dígitos (R-code) */
    for (int i = 4; i < 8; i++) {
        int d = casar_digito_r(bits + offset);
        if (d < 0) {
            return false;
        }
        identificador_out[i] = (char)('0' + d);
        offset += BITS_POR_DIGITO;
    }

    identificador_out[EAN8_DIGITOS] = '\0';
    return validar_identificador_ean8(identificador_out);
}

bool extrair_identificador_da_imagem(const ImagemPBM *img, char *identificador_out) {
    if (!img || !img->pixeis || !identificador_out) {
        return false;
    }

    /* Percorre as linhas da imagem procurando um código de barras válido */
    for (int y = 0; y < img->altura; y++) {
        int x = 0;
        while (x < img->largura) {
            if (img->pixeis[y][x] == 1) {
                /* Mede a largura da primeira barra do marcador inicial '1' */
                int w = 0;
                while (x + w < img->largura && img->pixeis[y][x + w] == 1) {
                    w++;
                }

                if (w > 0 && x + EAN8_MODULOS_TOTAIS * w <= img->largura) {
                    char *bits = (char *)malloc((size_t)(EAN8_MODULOS_TOTAIS + 1));
                    if (!bits) {
                        return false;
                    }

                    bool valido = true;
                    for (int m = 0; m < EAN8_MODULOS_TOTAIS; m++) {
                        int primeiro = img->pixeis[y][x + m * w];
                        for (int p = 1; p < w; p++) {
                            if (img->pixeis[y][x + m * w + p] != primeiro) {
                                valido = false;
                                break;
                            }
                        }
                        if (!valido) {
                            break;
                        }
                        bits[m] = primeiro ? '1' : '0';
                    }
                    bits[EAN8_MODULOS_TOTAIS] = '\0';

                    if (valido && decodificar_linha_bits(bits, EAN8_MODULOS_TOTAIS, identificador_out)) {
                        free(bits);
                        return true;
                    }

                    free(bits);
                }

                x += w;
            } else {
                x++;
            }
        }
    }

    return false;
}
