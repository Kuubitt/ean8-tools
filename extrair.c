#include "ean8.h"
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <arquivo_pbm>\n", argv[0]);
        return 1;
    }

    ImagemPBM *img = NULL;
    if (!ler_imagem_pbm(argv[1], &img)) {
        fprintf(stderr, "Erro: ficheiro PBM inválido ou inexistente.\n");
        return 1;
    }

    char identificador[EAN8_DIGITOS + 1];
    if (!extrair_identificador_da_imagem(img, identificador)) {
        fprintf(stderr, "Erro: código de barras EAN-8 não encontrado na imagem.\n");
        destruir_imagem_pbm(img);
        return 1;
    }

    printf("%s\n", identificador);
    destruir_imagem_pbm(img);
    return 0;
}
