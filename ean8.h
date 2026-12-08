// ean8.h
//
// Interface da biblioteca compartilhada entre os programas "gerar" e "extrair".
// Reúne tudo o que é comum aos dois: a estrutura da imagem PBM, a leitura e a
// escrita de arquivos PBM e as regras do padrão EAN-8 (validação do dígito
// verificador, codificação em barras e decodificação a partir da imagem).

#ifndef EAN8_H
#define EAN8_H

#include <stdbool.h> // tipo bool, true e false
#include <stddef.h>  // tipo size_t

// Quantidade de dígitos do identificador (7 de informação + 1 verificador)
#define EAN8_DIGITOS 8

// Total de módulos (áreas) do código de barras:
// 3 (marcador inicial) + 28 (4 dígitos L) + 5 (marcador central)
// + 28 (4 dígitos R) + 3 (marcador final) = 67
#define EAN8_MODULOS_TOTAIS 67 // 3 (início) + 28 (L) + 5 (centro) + 28 (R) + 3 (fim)

// Quantidade de módulos que codificam um único dígito
#define BITS_POR_DIGITO 7

// Representa uma imagem em preto e branco (formato PBM).
//   largura: quantidade de colunas (pixels na horizontal)
//   altura:  quantidade de linhas (pixels na vertical)
//   pixeis:  matriz alocada dinamicamente, acessada como pixeis[y][x],
//            onde 1 = pixel preto e 0 = pixel branco
typedef struct {
    int largura;
    int altura;
    int **pixeis; // Matriz dinâmica [altura][largura] com valores 0 ou 1
} ImagemPBM;

// Gestão de memória para imagens PBM

// Aloca uma imagem toda branca (0). Retorna NULL se as dimensões forem
// inválidas ou se faltar memória.
ImagemPBM *criar_imagem_pbm(int largura, int altura);

// Libera toda a memória de uma imagem criada por criar_imagem_pbm.
void destruir_imagem_pbm(ImagemPBM *img);

// Leitura e escrita de ficheiros PBM no formato ASCII (P1)

// Lê um arquivo PBM (P1). Em caso de sucesso, devolve a imagem em *img_out
// e retorna true. Retorna false se o arquivo não existir ou for inválido.
bool ler_imagem_pbm(const char *caminho, ImagemPBM **img_out);

// Grava a imagem em um arquivo PBM (P1). Retorna false se não conseguir.
bool escrever_imagem_pbm(const char *caminho, const ImagemPBM *img);

// Validação do identificador EAN-8

// Calcula o dígito verificador a partir dos 7 primeiros dígitos.
int calcular_digito_verificador(const char *sete_digitos);

// Verifica se o identificador tem 8 dígitos numéricos e se o último dígito
// confere com o dígito verificador calculado.
bool validar_identificador_ean8(const char *identificador);

// Codificação e descodificação EAN-8

// Converte o identificador em uma sequência de 67 caracteres '0' e '1'
// (um por módulo). O vetor de saída precisa ter pelo menos 68 posições
// (67 módulos + '\0').
bool construir_sequencia_ean8(const char *identificador, char *sequencia_out);

// Procura um código de barras EAN-8 na imagem e escreve o identificador
// encontrado em identificador_out (precisa de 9 posições). Retorna false se
// nenhum código válido for encontrado.
bool extrair_identificador_da_imagem(const ImagemPBM *img, char *identificador_out);

#endif // EAN8_H
