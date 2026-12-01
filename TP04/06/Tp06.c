#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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

// no da arvore binaria
typedef struct No {
    Veiculo elemento;
    struct No *esq;
    struct No *dir;
} No;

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

// formata o veiculo no padrao exigido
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

No* novoNo(Veiculo v) {
    No *no = (No*) malloc(sizeof(No));
    if (no != NULL) {
        no->elemento = v;
        no->esq = NULL;
        no->dir = NULL;
    }
    return no;
}

// insere pela chave modelo; ignora se a chave ja existir na arvore
No* inserir(No *i, Veiculo v) {
    if (i == NULL) {
        return novoNo(v);
    }
    int cmp = strcmp(v.modelo, i->elemento.modelo);
    if (cmp < 0) {
        i->esq = inserir(i->esq, v);
    } else if (cmp > 0) {
        i->dir = inserir(i->dir, v);
    }
    return i;
}

// pesquisa pelo modelo imprimindo o caminho percorrido
bool pesquisarRec(No *i, const char *modelo) {
    if (i == NULL) {
        return false;
    }
    int cmp = strcmp(modelo, i->elemento.modelo);
    if (cmp == 0) {
        return true;
    } else if (cmp < 0) {
        printf(" esq");
        return pesquisarRec(i->esq, modelo);
    } else {
        printf(" dir");
        return pesquisarRec(i->dir, modelo);
    }
}

void pesquisar(No *raiz, const char *modelo) {
    printf("raiz");
    bool encontrado = pesquisarRec(raiz, modelo);
    printf("%s\n", encontrado ? " SIM" : " NAO");
}

// caminhamento central (em ordem)
void caminharCentral(No *i) {
    if (i != NULL) {
        caminharCentral(i->esq);
        char buffer[1024];
        formatVeiculo(i->elemento, buffer);
        printf("%s\n", buffer);
        caminharCentral(i->dir);
    }
}

void liberarArvore(No *i) {
    if (i != NULL) {
        liberarArvore(i->esq);
        liberarArvore(i->dir);
        free(i);
    }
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
    No *raiz = NULL;

    char linha[4096];

    // 1a parte: leitura dos IDs para insercao ate encontrar -1
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strlen(linha) == 0) continue;
        if (strcmp(linha, "-1") == 0) break;

        int idBusca = atoi(linha);
        for (int i = 0; i < n; i++) {
            if (todosVeiculos[i].id == idBusca) {
                raiz = inserir(raiz, todosVeiculos[i]);
                break;
            }
        }
    }

    // 2a parte: leitura das chaves (modelo) para pesquisa ate encontrar FIM
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strlen(linha) == 0) continue;
        if (strcmp(linha, "FIM") == 0) break;

        pesquisar(raiz, linha);
    }

    // 3a parte: caminhamento em ordem dos registros presentes na arvore
    caminharCentral(raiz);

    liberarArvore(raiz);
    free(todosVeiculos);
    return 0;
}