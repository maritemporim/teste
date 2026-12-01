#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define K_PARCIAL 10

// struct para data
typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

// struct para veiculo
typedef struct {
    int id;
    char marca[50];
    char modelo[100];
    int ano;
    char categoria[50];
    char combustivel[5][30];
    int numCombustiveis;
    int cilindros;
    double cilindrada;
    char transmissao[30];
    char tracao[30];
    double consumoCidade;
    double consumoEstrada;
    double co2;
    bool turbo;
    Data dataRegistro;
} Veiculo;

// faz o parse da data no formato aaaa-mm-dd
Data parseData(char *s) {
    Data d = {0, 0, 0};
    if (s == NULL) return d;
    int ano, mes, dia;
    if (sscanf(s, "%d-%d-%d", &ano, &mes, &dia) == 3) {
        d.ano = ano;
        d.mes = mes;
        d.dia = dia;
    }
    return d;
}

// formata a data para dd/mm/yyyy
void formatData(Data d, char *buffer) {
    sprintf(buffer, "%02d/%02d/%d", d.dia, d.mes, d.ano);
}

// faz o parse de uma linha do csv para a struct veiculo
Veiculo parseVeiculo(char *s) {
    Veiculo v;
    memset(&v, 0, sizeof(Veiculo));
    s[strcspn(s, "\r\n")] = 0; // remove quebra de linha

    char *token = strtok(s, ",");
    if (token != NULL) v.id = atoi(token);

    token = strtok(NULL, ",");
    if (token != NULL) strcpy(v.marca, token);

    token = strtok(NULL, ",");
    if (token != NULL) strcpy(v.modelo, token);

    token = strtok(NULL, ",");
    if (token != NULL) v.ano = atoi(token);

    token = strtok(NULL, ",");
    if (token != NULL) strcpy(v.categoria, token);

    // trata o combustivel sem estragar o strtok
    token = strtok(NULL, ",");
    if (token != NULL) {
        char tempComb[100];
        strcpy(tempComb, token);
        v.numCombustiveis = 0;
        char *p = tempComb;
        char *start = p;
        while (*p != '\0' && v.numCombustiveis < 5) {
            if (*p == ';') {
                *p = '\0';
                while (*start == ' ') start++;
                strcpy(v.combustivel[v.numCombustiveis++], start);
                start = p + 1;
            }
            p++;
        }
        if (*start != '\0' && v.numCombustiveis < 5) {
            while (*start == ' ') start++;
            int len = strlen(start);
            while (len > 0 && start[len - 1] == ' ') {
                start[len - 1] = '\0';
                len--;
            }
            strcpy(v.combustivel[v.numCombustiveis++], start);
        }
    }

    token = strtok(NULL, ",");
    if (token != NULL) v.cilindros = atoi(token);

    token = strtok(NULL, ",");
    if (token != NULL) v.cilindrada = atof(token);

    token = strtok(NULL, ",");
    if (token != NULL) strcpy(v.transmissao, token);

    token = strtok(NULL, ",");
    if (token != NULL) strcpy(v.tracao, token);

    token = strtok(NULL, ",");
    if (token != NULL) v.consumoCidade = atof(token);

    token = strtok(NULL, ",");
    if (token != NULL) v.consumoEstrada = atof(token);

    token = strtok(NULL, ",");
    if (token != NULL) v.co2 = atof(token);

    token = strtok(NULL, ",");
    if (token != NULL) {
        while (*token == ' ') token++;
        v.turbo = (strcmp(token, "true") == 0);
    }

    token = strtok(NULL, ",");
    if (token != NULL) {
        while (*token == ' ') token++;
        v.dataRegistro = parseData(token);
    }

    return v;
}

void formatVeiculo(Veiculo v, char *buffer) {
    char dataStr[20];
    formatData(v.dataRegistro, dataStr);

    char combStr[100] = "";
    for (int i = 0; i < v.numCombustiveis; i++) {
        strcat(combStr, v.combustivel[i]);
        if (i < v.numCombustiveis - 1) {
            strcat(combStr, ",");
        }
    }

    sprintf(buffer, "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %s ## %s]",
            v.id, v.marca, v.modelo, v.ano, v.categoria, combStr, v.cilindros,
            v.cilindrada, v.transmissao, v.tracao, v.consumoCidade, v.consumoEstrada,
            v.co2, v.turbo ? "true" : "false", dataStr);
}

// le o csv e retorna o vetor alocado dinamicamente
Veiculo* lerCsv(char *caminhoArquivo, int *n) {
    FILE *f = fopen(caminhoArquivo, "r");
    if (f == NULL) {
        *n = 0;
        return NULL;
    }

    char linha[1024];
    int total = 0;

    fgets(linha, sizeof(linha), f); // pula cabecalho
    while (fgets(linha, sizeof(linha), f) != NULL) {
        if (strlen(linha) > 5) {
            total++;
        }
    }
    fclose(f);

    Veiculo *veiculos = (Veiculo*) malloc(total * sizeof(Veiculo));
    if (veiculos == NULL) {
        *n = 0;
        return NULL;
    }

    f = fopen(caminhoArquivo, "r");
    if (f == NULL) {
        free(veiculos);
        *n = 0;
        return NULL;
    }

    fgets(linha, sizeof(linha), f); // pula cabecalho
    int idx = 0;
    while (fgets(linha, sizeof(linha), f) != NULL && idx < total) {
        if (strlen(linha) > 5) {
            veiculos[idx] = parseVeiculo(linha);
            idx++;
        }
    }
    fclose(f);

    *n = idx;
    return veiculos;
}

int comparar(Veiculo a, Veiculo b) {
    // 1. consumoEstrada crescente
    if (a.consumoEstrada != b.consumoEstrada) {
        return (a.consumoEstrada < b.consumoEstrada) ? -1 : 1;
    }
    // 2. marca crescente
    int cmpMarca = strcmp(a.marca, b.marca);
    if (cmpMarca != 0) {
        return cmpMarca;
    }
    // 3. modelo crescente
    int cmpModelo = strcmp(a.modelo, b.modelo);
    if (cmpModelo != 0) {
        return cmpModelo;
    }
    // 4. id crescente (desempate final)
    if (a.id < b.id) return -1;
    if (a.id > b.id) return 1;
    return 0;
}

// implementacao do quicksort parcial (ordenando apenas os primeiros k elementos)
void quicksortParcial(Veiculo *array, int esq, int dir, int k) {
    int i = esq, j = dir;
    Veiculo pivo = array[(esq + dir) / 2];
    while (i <= j) {
        while (comparar(array[i], pivo) < 0) i++;
        while (comparar(array[j], pivo) > 0) j--;
        if (i <= j) {
            Veiculo temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
            j--;
        }
    }
    if (esq < j) quicksortParcial(array, esq, j, k);
    if (i < dir && i < k) quicksortParcial(array, i, dir, k);
}

int main() {
    int n = 0;
    // carrega os dados do csv
    Veiculo *veiculosGeral = lerCsv("/tmp/veiculos.csv", &n);

    int idBusca;
    int capSub = 100;
    int nSub = 0;
    Veiculo *subVeiculos = (Veiculo*) malloc(capSub * sizeof(Veiculo));
    if (subVeiculos == NULL) {
        free(veiculosGeral);
        return 1;
    }

    // le os ids da entrada padrao ate encontrar -1
    while (scanf("%d", &idBusca) == 1 && idBusca != -1) {
        int encontrado = -1;

        // pesquisa sequencial pelo id
        for (int i = 0; i < n; i++) {
            if (veiculosGeral[i].id == idBusca) {
                encontrado = i;
                break;
            }
        }

        if (encontrado != -1) {
            if (nSub >= capSub) {
                capSub *= 2;
                Veiculo *novo = (Veiculo*) realloc(subVeiculos, capSub * sizeof(Veiculo));
                if (novo == NULL) {
                    free(subVeiculos);
                    free(veiculosGeral);
                    return 1;
                }
                subVeiculos = novo;
            }
            subVeiculos[nSub++] = veiculosGeral[encontrado];
        }
    }

    // executa o quicksort parcial nos veiculos encontrados
    if (nSub > 0 && K_PARCIAL > 0) {
        quicksortParcial(subVeiculos, 0, nSub - 1, K_PARCIAL);
    }

    // imprime apenas os k primeiros (ou todos se nSub < k)
    int limite = (K_PARCIAL < nSub) ? K_PARCIAL : nSub;
    for (int i = 0; i < limite; i++) {
        char buffer[1024];
        formatVeiculo(subVeiculos[i], buffer);
        printf("%s\n", buffer);
    }

    free(veiculosGeral);
    free(subVeiculos);
    return 0;
}