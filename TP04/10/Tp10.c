#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TAM_TAB 83

typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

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

typedef struct {
    Veiculo elemento;
    bool ocupado;
} CelulaHash;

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

void formatData(Data d, char *buffer) {
    sprintf(buffer, "%02d/%02d/%d", d.dia, d.mes, d.ano);
}

Veiculo parseVeiculo(char *s) {
    Veiculo v;
    memset(&v, 0, sizeof(Veiculo));
    s[strcspn(s, "\r\n")] = 0;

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

Veiculo* lerCsv(const char *caminhoArquivo, int *n) {
    FILE *f = fopen(caminhoArquivo, "r");
    if (f == NULL) {
        *n = 0;
        return NULL;
    }

    char linha[4096];
    int total = 0;

    fgets(linha, sizeof(linha), f);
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

    fgets(linha, sizeof(linha), f);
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

int somaAscii(const char *modelo) {
    int soma = 0;
    for (int i = 0; modelo[i] != '\0'; i++) {
        soma += (unsigned char) modelo[i];
    }
    return soma;
}

int hash1(const char *modelo) {
    return somaAscii(modelo) % TAM_TAB;
}

int hash2(const char *modelo) {
    return (somaAscii(modelo) + 1) % TAM_TAB;
}

void inserirHash(CelulaHash tabela[], Veiculo v) {
    int pos1 = hash1(v.modelo);
    if (!tabela[pos1].ocupado) {
        tabela[pos1].elemento = v;
        tabela[pos1].ocupado = true;
    } else {
        int pos2 = hash2(v.modelo);
        if (!tabela[pos2].ocupado) {
            tabela[pos2].elemento = v;
            tabela[pos2].ocupado = true;
        } else {
            printf("%s\n", v.modelo);
        }
    }
}

void pesquisarHash(CelulaHash tabela[], const char *modelo) {
    int pos1 = hash1(modelo);
    if (tabela[pos1].ocupado && strcmp(tabela[pos1].elemento.modelo, modelo) == 0) {
        char buffer[1024];
        formatVeiculo(tabela[pos1].elemento, buffer);
        printf("%d %s\n", pos1, buffer);
        return;
    }

    int pos2 = hash2(modelo);
    if (tabela[pos2].ocupado && strcmp(tabela[pos2].elemento.modelo, modelo) == 0) {
        char buffer[1024];
        formatVeiculo(tabela[pos2].elemento, buffer);
        printf("%d %s\n", pos2, buffer);
        return;
    }

    printf("-1\n");
}

void trim(char *s) {
    s[strcspn(s, "\r\n")] = 0;
    char *inicio = s;
    while (*inicio == ' ' || *inicio == '\t') {
        inicio++;
    }
    if (inicio != s) {
        memmove(s, inicio, strlen(inicio) + 1);
    }
    int len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t')) {
        s[len - 1] = '\0';
        len--;
    }
}

int main() {
    int n = 0;
    Veiculo *todosVeiculos = lerCsv("/tmp/veiculos.csv", &n);
    if (todosVeiculos == NULL || n == 0) {
        todosVeiculos = lerCsv("veiculos.csv", &n);
    }

    CelulaHash tabela[TAM_TAB];
    memset(tabela, 0, sizeof(tabela));

    char linha[4096];

    // 1a parte: leitura dos IDs ate encontrar -1
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strlen(linha) == 0) continue;

        char *tok = strtok(linha, " \t\r\n");
        bool parou = false;
        while (tok != NULL) {
            int idBusca = atoi(tok);
            if (idBusca == -1) {
                parou = true;
                break;
            }
            for (int i = 0; i < n; i++) {
                if (todosVeiculos[i].id == idBusca) {
                    inserirHash(tabela, todosVeiculos[i]);
                    break;
                }
            }
            tok = strtok(NULL, " \t\r\n");
        }
        if (parou) break;
    }

    // 2a parte: leitura das chaves (modelo) ate encontrar FIM
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strlen(linha) == 0) continue;
        if (strcmp(linha, "FIM") == 0) break;

        pesquisarHash(tabela, linha);
    }

    free(todosVeiculos);
    return 0;
}