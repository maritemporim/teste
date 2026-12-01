#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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

// cor: true = vermelho (branco), false = preto (negro)
typedef struct NoAN {
    Veiculo elemento;
    bool cor;
    struct NoAN *esq;
    struct NoAN *dir;
} NoAN;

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

NoAN* novoNoAN(Veiculo v, bool cor) {
    NoAN *no = (NoAN*) malloc(sizeof(NoAN));
    if (no != NULL) {
        no->elemento = v;
        no->cor = cor;
        no->esq = NULL;
        no->dir = NULL;
    }
    return no;
}

NoAN* rotacionarDir(NoAN *no) {
    NoAN *noEsq = no->esq;
    NoAN *noEsqDir = noEsq->dir;

    noEsq->dir = no;
    no->esq = noEsqDir;
    return noEsq;
}

NoAN* rotacionarEsq(NoAN *no) {
    NoAN *noDir = no->dir;
    NoAN *noDirEsq = noDir->esq;

    noDir->esq = no;
    no->dir = noDirEsq;
    return noDir;
}

NoAN* rotacionarDirEsq(NoAN *no) {
    no->dir = rotacionarDir(no->dir);
    return rotacionarEsq(no);
}

NoAN* rotacionarEsqDir(NoAN *no) {
    no->esq = rotacionarEsq(no->esq);
    return rotacionarDir(no);
}

void balancear(NoAN **raiz, NoAN *bisavo, NoAN *avo, NoAN *pai, NoAN *i) {
    // Se o pai tambem e vermelho (cor == true), reequilibrar o avo
    if (pai->cor == true) {
        if (strcmp(pai->elemento.modelo, avo->elemento.modelo) > 0) {
            // Pai a direita do avo
            if (strcmp(i->elemento.modelo, pai->elemento.modelo) > 0) {
                avo = rotacionarEsq(avo);
            } else {
                avo = rotacionarDirEsq(avo);
            }
        } else {
            // Pai a esquerda do avo
            if (strcmp(i->elemento.modelo, pai->elemento.modelo) < 0) {
                avo = rotacionarDir(avo);
            } else {
                avo = rotacionarEsqDir(avo);
            }
        }

        if (bisavo == NULL) {
            *raiz = avo;
        } else if (strcmp(avo->elemento.modelo, bisavo->elemento.modelo) < 0) {
            bisavo->esq = avo;
        } else {
            bisavo->dir = avo;
        }

        // Reestabelece as cores apos rotacao
        avo->cor = false;
        avo->esq->cor = true;
        avo->dir->cor = true;
    }
}

void inserirRec(NoAN **raiz, Veiculo v, NoAN *bisavo, NoAN *avo, NoAN *pai, NoAN *i) {
    if (i == NULL) {
        if (strcmp(v.modelo, pai->elemento.modelo) < 0) {
            i = pai->esq = novoNoAN(v, true);
        } else {
            i = pai->dir = novoNoAN(v, true);
        }
        if (pai->cor == true) {
            balancear(raiz, bisavo, avo, pai, i);
        }
    } else {
        // 4-no encontrado na descida: realiza split de cores
        if (i->esq != NULL && i->dir != NULL && i->esq->cor == true && i->dir->cor == true) {
            i->cor = true;
            i->esq->cor = false;
            i->dir->cor = false;
            if (i == *raiz) {
                i->cor = false;
            } else if (pai->cor == true) {
                balancear(raiz, bisavo, avo, pai, i);
            }
        }

        int cmp = strcmp(v.modelo, i->elemento.modelo);
        if (cmp < 0) {
            inserirRec(raiz, v, avo, pai, i, i->esq);
        } else if (cmp > 0) {
            inserirRec(raiz, v, avo, pai, i, i->dir);
        }
        // Se cmp == 0, chave ja existe: ignora
    }
}

void inserir(NoAN **raiz, Veiculo v) {
    if (*raiz == NULL) {
        *raiz = novoNoAN(v, false);
    } else if ((*raiz)->esq == NULL && (*raiz)->dir == NULL) {
        int cmp = strcmp(v.modelo, (*raiz)->elemento.modelo);
        if (cmp < 0) {
            (*raiz)->esq = novoNoAN(v, true);
        } else if (cmp > 0) {
            (*raiz)->dir = novoNoAN(v, true);
        }
    } else if ((*raiz)->esq == NULL) {
        int cmpRaiz = strcmp(v.modelo, (*raiz)->elemento.modelo);
        if (cmpRaiz == 0) return;

        if (cmpRaiz < 0) {
            (*raiz)->esq = novoNoAN(v, true);
        } else {
            int cmpDir = strcmp(v.modelo, (*raiz)->dir->elemento.modelo);
            if (cmpDir == 0) return;

            if (cmpDir < 0) {
                (*raiz)->esq = novoNoAN((*raiz)->elemento, true);
                (*raiz)->elemento = v;
            } else {
                (*raiz)->esq = novoNoAN((*raiz)->elemento, true);
                (*raiz)->elemento = (*raiz)->dir->elemento;
                (*raiz)->dir->elemento = v;
            }
            (*raiz)->esq->cor = false;
            (*raiz)->dir->cor = false;
        }
    } else if ((*raiz)->dir == NULL) {
        int cmpRaiz = strcmp(v.modelo, (*raiz)->elemento.modelo);
        if (cmpRaiz == 0) return;

        if (cmpRaiz > 0) {
            (*raiz)->dir = novoNoAN(v, true);
        } else {
            int cmpEsq = strcmp(v.modelo, (*raiz)->esq->elemento.modelo);
            if (cmpEsq == 0) return;

            if (cmpEsq > 0) {
                (*raiz)->dir = novoNoAN((*raiz)->elemento, true);
                (*raiz)->elemento = v;
            } else {
                (*raiz)->dir = novoNoAN((*raiz)->elemento, true);
                (*raiz)->elemento = (*raiz)->esq->elemento;
                (*raiz)->esq->elemento = v;
            }
            (*raiz)->esq->cor = false;
            (*raiz)->dir->cor = false;
        }
    } else {
        inserirRec(raiz, v, NULL, NULL, NULL, *raiz);
    }
    (*raiz)->cor = false;
}

bool pesquisarRec(NoAN *i, const char *modelo) {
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

void pesquisar(NoAN *raiz, const char *modelo) {
    printf("raiz");
    bool encontrado = pesquisarRec(raiz, modelo);
    printf("%s\n", encontrado ? " SIM" : " NAO");
}

void caminharCentral(NoAN *i) {
    if (i != NULL) {
        caminharCentral(i->esq);
        char buffer[1024];
        formatVeiculo(i->elemento, buffer);
        printf("%s\n", buffer);
        caminharCentral(i->dir);
    }
}

void liberarArvore(NoAN *i) {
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
    if (todosVeiculos == NULL || n == 0) {
        todosVeiculos = lerCsv("veiculos.csv", &n);
    }

    NoAN *raiz = NULL;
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
                    inserir(&raiz, todosVeiculos[i]);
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

        pesquisar(raiz, linha);
    }

    // 3a parte: caminhamento em ordem
    caminharCentral(raiz);

    liberarArvore(raiz);
    free(todosVeiculos);
    return 0;
}