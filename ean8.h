#ifndef EAN8_H
#define EAN8_H

#include <stdbool.h>
#include <stddef.h>

#define EAN8_DIGITOS 8
#define EAN8_MODULOS_TOTAIS 67 /* 3 (início) + 28 (L) + 5 (centro) + 28 (R) + 3 (fim) */
#define BITS_POR_DIGITO 7

typedef struct {
    int largura;
    int altura;
    int **pixeis; /* Matriz dinâmica [altura][largura] com valores 0 ou 1 */ 
} ImagemPBM;

/* Gestão de memória para imagens PBM */
ImagemPBM *criar_imagem_pbm(int largura, int altura);
void destruir_imagem_pbm(ImagemPBM *img);

/* Leitura e escrita de ficheiros PBM no formato ASCII (P1) */
bool ler_imagem_pbm(const char *caminho, ImagemPBM **img_out);
bool escrever_imagem_pbm(const char *caminho, const ImagemPBM *img);

/* Validação do identificador EAN-8 */
int calcular_digito_verificador(const char *sete_digitos);
bool validar_identificador_ean8(const char *identificador);

/* Codificação e descodificação EAN-8 */
bool construir_sequencia_ean8(const char *identificador, char *sequencia_out);
bool extrair_identificador_da_imagem(const ImagemPBM *img, char *identificador_out);

#endif /* EAN8_H */
