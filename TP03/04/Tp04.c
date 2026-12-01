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

// Nó para a lista simplesmente encadeada
typedef struct Celula {
    Veiculo elemento;
    struct Celula* prox;
} Celula;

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
            while (len > 0 && start[len-1] == ' ') {
                start[len-1] = '\0';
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
    
    sprintf(buffer, "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %s ## %s]",v.id, v.marca, v.modelo, v.ano, v.categoria, combStr, v.cilindros,v.cilindrada, v.transmissao, v.tracao, v.consumoCidade, v.consumoEstrada,v.co2, v.turbo ? "true" : "false", dataStr);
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
    
    f = fopen(caminhoArquivo, "r");
    if (f == NULL) {
        *n = 0;
        return veiculos;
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

// manipular a Lista flexivel simplesmente encadeada
Celula* criarCelula(Veiculo v) {
    Celula *nova = (Celula*) malloc(sizeof(Celula));
    nova->elemento = v;
    nova->prox = NULL;
    return nova;
}

void inserirFim(Celula **inicio, Veiculo v) {
    Celula *nova = criarCelula(v);
    if (*inicio == NULL) {
        *inicio = nova;
    } else {
        Celula *temp = *inicio;
        while (temp->prox != NULL) {
            temp = temp->prox;
        }
        temp->prox = nova;
    }
}

// função de comparação
int comparar(Veiculo a, Veiculo b) {
    if (a.id < b.id) return -1;
    if (a.id > b.id) return 1;
    return 0;
}

// ordenação por seleção com lista flexivel
void selecaoLista(Celula *inicio) {
    if (inicio == NULL) return;

    Celula *i, *j, *min;
    for (i = inicio; i->prox != NULL; i = i->prox) {
        min = i;
        for (j = i->prox; j != NULL; j = j->prox) {
            if (comparar(j->elemento, min->elemento) < 0) {
                min = j;
            }
        }
        if (min != i) {
            Veiculo temp = i->elemento;
            i->elemento = min->elemento;
            min->elemento = temp;
        }
    }
}

int main() {
    int n = 0;
    // carrega os dados do csv
    Veiculo *veiculosGeral = lerCsv("/tmp/veiculos.csv", &n);
    
    int idBusca;
    Celula *lista = NULL;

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
            inserirFim(&lista, veiculosGeral[encontrado]);
        }
    }
    
    // executa a ordenação por seleção na lista flexível
    selecaoLista(lista);

    // imprime o resultado formatado
    Celula *atual = lista;
    while (atual != NULL) {
        char buffer[1024];
        formatVeiculo(atual->elemento, buffer);
        printf("%s\n", buffer);
        
        Celula *prox = atual->prox;
        free(atual);
        atual = prox;
    }
    
    free(veiculosGeral);
    return 0;
}