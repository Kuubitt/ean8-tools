// extrair.c
//
// Programa que lê uma imagem PBM (P1) e imprime o identificador EAN-8 do
// código de barras presente nela.
//
// Uso:
//   ./extrair <arquivo_pbm>
//
// Retorna 0 em caso de sucesso e 1 em caso de erro (argumentos incorretos,
// arquivo inválido ou código de barras não encontrado).

#include "ean8.h"
#include <stdio.h>

int main(int argc, char *argv[]) {
    // O único argumento é o nome do arquivo (argc deve ser exatamente 2)
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <arquivo_pbm>\n", argv[0]);
        return 1;
    }

    // Lê o arquivo. Falha se ele não existir ou não for um PBM válido.
    ImagemPBM *img = NULL;
    if (!ler_imagem_pbm(argv[1], &img)) {
        fprintf(stderr, "Erro: ficheiro PBM inválido ou inexistente.\n");
        return 1;
    }

    // Procura o código de barras na imagem (8 dígitos + '\0')
    char identificador[EAN8_DIGITOS + 1];
    if (!extrair_identificador_da_imagem(img, identificador)) {
        fprintf(stderr, "Erro: código de barras EAN-8 não encontrado na imagem.\n");
        destruir_imagem_pbm(img); // libera a imagem antes de sair
        return 1;
    }

    // Sucesso: escreve o identificador na saída padrão
    printf("%s\n", identificador);
    destruir_imagem_pbm(img);
    return 0;
}
