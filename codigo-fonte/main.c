#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int indice;
    int linha;
} dados;

int carrega_dados(dados *vetor, int tamanho_maximo) {
    FILE *arq = fopen("ibge.csv", "r");
    if (arq == NULL) {
        printf("\n=> Ops! Arquivo 'ibge.csv' nao encontrado na pasta.\n");
        return 0;
    }
    char linha_texto[1024];
    if(fgets(linha_texto, sizeof(linha_texto), arq) == NULL) {
        fclose(arq);
        return 0;
    }
    int i = 0;
    int contador_linha = 2;
    while (i < tamanho_maximo && fgets(linha_texto, sizeof(linha_texto), arq) != NULL) {
        char lixo_coluna_A[256];
        int codigo_ibge;
        if (sscanf(linha_texto, "%[^;];%d", lixo_coluna_A, &codigo_ibge) == 2) {
            vetor[i].indice = codigo_ibge;
            vetor[i].linha = contador_linha;
            i++;
        }
        contador_linha++;
    }
    fclose(arq);
    return i;
}

int busca_sequencial(dados *vetor, int tamanho, int codigo_alvo) {
    for (int i = 0; i < tamanho; i++) {
        if (vetor[i].indice == codigo_alvo) {
            return vetor[i].linha;
        }
    }
    return -1;
}

int busca_binaria(dados *vetor, int tamanho, int codigo_alvo) {
    int inicio = 0;
    int fim = tamanho - 1;
    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;

        if (vetor[meio].indice == codigo_alvo) {
            return vetor[meio].linha;
        }

        if (vetor[meio].indice < codigo_alvo) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    return -1;
}

void exibir_dados_municipio(int linha_alvo) {
    FILE *arq = fopen("ibge.csv", "r");
    if (arq == NULL) return;
    char linha_texto[1024];
    for (int k = 1; k <= linha_alvo; k++) {
        if (fgets(linha_texto, sizeof(linha_texto), arq) == NULL) {
            break;
        }
    }
    fclose(arq);
    char *pedaco;
    char uf[5], municipio[150], regiao[50], populacao[30], porte[50];
    pedaco = strtok(linha_texto, ";");
    pedaco = strtok(NULL, ";");
    pedaco = strtok(NULL, ";");
    pedaco = strtok(NULL, ";");
    if(pedaco) strcpy(uf, pedaco);

    pedaco = strtok(NULL, ";");
    if(pedaco) strcpy(municipio, pedaco);

    pedaco = strtok(NULL, ";");
    if(pedaco) strcpy(regiao, pedaco);

    pedaco = strtok(NULL, ";");
    if(pedaco) strcpy(populacao, pedaco);

    pedaco = strtok(NULL, ";");
    if (pedaco) {
        strcpy(porte, pedaco);
        porte[strcspn(porte, "\n")] = 0;
        porte[strcspn(porte, "\r")] = 0;
    } else {
        strcpy(porte, "Nao informado\n");
    }
    printf("Municipio: %s\nUF: %s\nRegiao: %s\nPopulacao em 2010: %s\nPorte: %s\n", municipio, uf, regiao, populacao, porte);
}

int main() {
    int opcao = 0;
    int dados_carregados = 0;
    int total_lido = 0;
    int tamanho_maximo = 5600;
    dados *vetor = (dados*) malloc(tamanho_maximo * sizeof(dados));

    if (vetor == NULL) {
        printf("Nao ha memoria disponivel");
        return 1;
    }

    while (opcao != 3) {
        printf("Escolha uma opcao:\n1 - Carregar Dados\n2 - Consultar municipio\n3 - Sair\n");
        scanf("%d", &opcao);
        switch (opcao) {
            case 1:
                total_lido = carrega_dados(vetor, tamanho_maximo);
                if (total_lido > 0) {
                    dados_carregados = 1;
                    printf("%d municipios carregados\n", total_lido);
                }
                break;

            case 2:
                if (!dados_carregados) {
                    printf("Dados nao carregados\n");
                    break;
                }
                int codigo_digitado;
                printf("Favor digitar o codigo IBGE do municipio:\n");
                scanf("%d", &codigo_digitado);
                clock_t inicio, fim;
                double tempo_seq, tempo_bin;
                int linha_encontrada = -1;
                int repeticoes = 100000;
                inicio = clock();
                for (int j = 0; j < repeticoes; j++) {
                    linha_encontrada = busca_sequencial(vetor, total_lido, codigo_digitado);
                }
                fim = clock();
                tempo_seq = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
                inicio = clock();
                for (int j = 0; j < repeticoes; j++) {
                    busca_binaria(vetor, total_lido, codigo_digitado);
                }
                fim = clock();
                tempo_bin = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

                if (linha_encontrada != -1) {
                    exibir_dados_municipio(linha_encontrada);
                    printf("Busca Sequencial = %f segundos\n", tempo_seq);
                    printf("Busca Binaria    = %f segundos\n", tempo_bin);
                } else {
                    printf("\nOps! Municipio com codigo %d nao encontrado.\n", codigo_digitado);
                }
                break;

            case 3:
                printf("Programa encerrado e memoria liberada\n");
                break;

            default:
                printf("Opcao invalida...\n");
        }
    }
    free(vetor);
    return 0;
}
