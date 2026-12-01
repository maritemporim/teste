#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STR 100

// PARTE 1: Tabela Hash com Área de Reserva
typedef struct {
    char **tabela;
    int m;
    int r;
    int nr;
} TabelaHashComReserva;

TabelaHashComReserva* criarHashReserva(int m, int r) {
    TabelaHashComReserva *h = (TabelaHashComReserva*) malloc(sizeof(TabelaHashComReserva));
    if (h != NULL) {
        h->m = m;
        h->r = r;
        h->nr = 0;
        h->tabela = (char**) calloc(m + r, sizeof(char*));
    }
    return h;
}

int hashReserva(TabelaHashComReserva *h, const char *chave) {
    int soma = 0;
    for (int i = 0; chave[i] != '\0'; i++) {
        soma += (unsigned char) chave[i];
    }
    return ((soma % h->m) + h->m) % h->m;
}

bool isPosicaoLivreReserva(TabelaHashComReserva *h, int pos) {
    return h->tabela[pos] == NULL;
}

char* pesquisarReserva(TabelaHashComReserva *h, const char *chave) {
    if (chave == NULL) return NULL;

    int pos = hashReserva(h, chave);
    if (h->tabela[pos] != NULL && strcmp(h->tabela[pos], chave) == 0) {
        return h->tabela[pos];
    }
    for (int i = 0; i < h->nr; i++) {
        int idx = h->m + i;
        if (h->tabela[idx] != NULL && strcmp(h->tabela[idx], chave) == 0) {
            return h->tabela[idx];
        }
    }
    return NULL;
}

bool inserirReserva(TabelaHashComReserva *h, const char *chave) {
    if (chave == NULL || pesquisarReserva(h, chave) != NULL) {
        return false;
    }

    int pos = hashReserva(h, chave);
    char *copia = (char*) malloc((strlen(chave) + 1) * sizeof(char));
    if (copia == NULL) return false;
    strcpy(copia, chave);

    if (isPosicaoLivreReserva(h, pos)) {
        h->tabela[pos] = copia;
        return true;
    } else if (h->nr < h->r) {
        h->tabela[h->m + h->nr] = copia;
        h->nr++;
        return true;
    } else {
        free(copia);
        return false; // Overflow
    }
}

bool removerReserva(TabelaHashComReserva *h, const char *chave) {
    if (chave == NULL) return false;

    int pos = hashReserva(h, chave);
    if (h->tabela[pos] != NULL && strcmp(h->tabela[pos], chave) == 0) {
        free(h->tabela[pos]);
        h->tabela[pos] = NULL;

        // Promove o primeiro item da reserva que pertence a esse hash
        for (int i = 0; i < h->nr; i++) {
            int idxReserva = h->m + i;
            if (h->tabela[idxReserva] != NULL && hashReserva(h, h->tabela[idxReserva]) == pos) {
                h->tabela[pos] = h->tabela[idxReserva];
                for (int j = i; j < h->nr - 1; j++) {
                    h->tabela[h->m + j] = h->tabela[h->m + j + 1];
                }
                h->tabela[h->m + h->nr - 1] = NULL;
                h->nr--;
                break;
            }
        }
        return true;
    }

    for (int i = 0; i < h->nr; i++) {
        int idxReserva = h->m + i;
        if (h->tabela[idxReserva] != NULL && strcmp(h->tabela[idxReserva], chave) == 0) {
            free(h->tabela[idxReserva]);
            for (int j = i; j < h->nr - 1; j++) {
                h->tabela[h->m + j] = h->tabela[h->m + j + 1];
            }
            h->tabela[h->m + h->nr - 1] = NULL;
            h->nr--;
            return true;
        }
    }

    return false;
}

void mostrarReserva(TabelaHashComReserva *h) {
    for (int i = 0; i < h->m + h->r; i++) {
        const char *area = (i < h->m) ? "Principal" : "Reserva";
        const char *conteudo = (h->tabela[i] != NULL) ? h->tabela[i] : "";
        printf("%d | %s | %s\n", i, area, conteudo);
    }
}

void liberarHashReserva(TabelaHashComReserva *h) {
    if (h != NULL) {
        for (int i = 0; i < h->m + h->r; i++) {
            free(h->tabela[i]);
        }
        free(h->tabela);
        free(h);
    }
}

// PARTE 2: Tabela Hash com Rehash
typedef struct {
    char **tabela;
    int m;
    int qtde;
} TabelaHashComRehash;

TabelaHashComRehash* criarHashRehash(int m) {
    TabelaHashComRehash *h = (TabelaHashComRehash*) malloc(sizeof(TabelaHashComRehash));
    if (h != NULL) {
        h->m = m;
        h->qtde = 0;
        h->tabela = (char**) calloc(m, sizeof(char*));
    }
    return h;
}

int somaAscii(const char *chave) {
    int soma = 0;
    for (int i = 0; chave[i] != '\0'; i++) {
        soma += (unsigned char) chave[i];
    }
    return soma;
}

int hash1Rehash(TabelaHashComRehash *h, const char *chave) {
    int soma = somaAscii(chave);
    return ((soma % h->m) + h->m) % h->m;
}

int hash2Rehash(TabelaHashComRehash *h, const char *chave) {
    int soma = somaAscii(chave) + 1;
    return ((soma % h->m) + h->m) % h->m;
}

char* pesquisarRehash(TabelaHashComRehash *h, const char *chave) {
    if (chave == NULL) return NULL;

    int pos1 = hash1Rehash(h, chave);
    if (h->tabela[pos1] != NULL && strcmp(h->tabela[pos1], chave) == 0) {
        return h->tabela[pos1];
    }
    int pos2 = hash2Rehash(h, chave);
    if (h->tabela[pos2] != NULL && strcmp(h->tabela[pos2], chave) == 0) {
        return h->tabela[pos2];
    }
    return NULL;
}

bool inserirRehash(TabelaHashComRehash *h, const char *chave) {
    if (chave == NULL || pesquisarRehash(h, chave) != NULL || h->qtde >= h->m) {
        return false;
    }

    int pos1 = hash1Rehash(h, chave);
    if (h->tabela[pos1] == NULL) {
        char *copia = (char*) malloc((strlen(chave) + 1) * sizeof(char));
        if (copia == NULL) return false;
        strcpy(copia, chave);
        h->tabela[pos1] = copia;
        h->qtde++;
        return true;
    }

    int pos2 = hash2Rehash(h, chave);
    if (h->tabela[pos2] == NULL) {
        char *copia = (char*) malloc((strlen(chave) + 1) * sizeof(char));
        if (copia == NULL) return false;
        strcpy(copia, chave);
        h->tabela[pos2] = copia;
        h->qtde++;
        return true;
    }

    return false;
}

bool removerRehash(TabelaHashComRehash *h, const char *chave) {
    if (chave == NULL) return false;

    int pos1 = hash1Rehash(h, chave);
    if (h->tabela[pos1] != NULL && strcmp(h->tabela[pos1], chave) == 0) {
        free(h->tabela[pos1]);
        h->tabela[pos1] = NULL;
        h->qtde--;
        return true;
    }

    int pos2 = hash2Rehash(h, chave);
    if (h->tabela[pos2] != NULL && strcmp(h->tabela[pos2], chave) == 0) {
        free(h->tabela[pos2]);
        h->tabela[pos2] = NULL;
        h->qtde--;
        return true;
    }

    return false;
}

void mostrarRehash(TabelaHashComRehash *h) {
    for (int i = 0; i < h->m; i++) {
        const char *conteudo = (h->tabela[i] != NULL) ? h->tabela[i] : "";
        printf("%d | Principal | %s\n", i, conteudo);
    }
}

void liberarHashRehash(TabelaHashComRehash *h) {
    if (h != NULL) {
        for (int i = 0; i < h->m; i++) {
            free(h->tabela[i]);
        }
        free(h->tabela);
        free(h);
    }
}

// PARTE 3: Tabela Hash com Lista Encadeada
typedef struct CelulaPais {
    char *elemento;
    struct CelulaPais *prox;
} CelulaPais;

typedef struct {
    CelulaPais **tabela;
    int m;
} TabelaHashComLista;

TabelaHashComLista* criarHashLista(int m) {
    TabelaHashComLista *h = (TabelaHashComLista*) malloc(sizeof(TabelaHashComLista));
    if (h != NULL) {
        h->m = m;
        h->tabela = (CelulaPais**) calloc(m, sizeof(CelulaPais*));
    }
    return h;
}

int hashLista(TabelaHashComLista *h, const char *chave) {
    int soma = 0;
    for (int i = 0; chave[i] != '\0'; i++) {
        soma += (unsigned char) chave[i];
    }
    return ((soma % h->m) + h->m) % h->m;
}

char* pesquisarLista(TabelaHashComLista *h, const char *chave) {
    if (chave == NULL) return NULL;
    int pos = hashLista(h, chave);
    for (CelulaPais *i = h->tabela[pos]; i != NULL; i = i->prox) {
        if (strcmp(i->elemento, chave) == 0) {
            return i->elemento;
        }
    }
    return NULL;
}

bool inserirLista(TabelaHashComLista *h, const char *chave) {
    if (chave == NULL || pesquisarLista(h, chave) != NULL) {
        return false;
    }

    int pos = hashLista(h, chave);
    CelulaPais *novo = (CelulaPais*) malloc(sizeof(CelulaPais));
    if (novo == NULL) return false;

    novo->elemento = (char*) malloc((strlen(chave) + 1) * sizeof(char));
    if (novo->elemento == NULL) {
        free(novo);
        return false;
    }
    strcpy(novo->elemento, chave);
    novo->prox = NULL;

    if (h->tabela[pos] == NULL) {
        h->tabela[pos] = novo;
    } else {
        CelulaPais *atual = h->tabela[pos];
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = novo;
    }
    return true;
}

bool removerLista(TabelaHashComLista *h, const char *chave) {
    if (chave == NULL) return false;

    int pos = hashLista(h, chave);
    CelulaPais *anterior = NULL;
    CelulaPais *atual = h->tabela[pos];

    while (atual != NULL) {
        if (strcmp(atual->elemento, chave) == 0) {
            if (anterior == NULL) {
                h->tabela[pos] = atual->prox;
            } else {
                anterior->prox = atual->prox;
            }
            free(atual->elemento);
            free(atual);
            return true;
        }
        anterior = atual;
        atual = atual->prox;
    }
    return false;
}

void mostrarLista(TabelaHashComLista *h) {
    for (int i = 0; i < h->m; i++) {
        printf("%d | Principal | ", i);
        CelulaPais *atual = h->tabela[i];
        while (atual != NULL) {
            printf("%s", atual->elemento);
            if (atual->prox != NULL) {
                printf(" -> ");
            }
            atual = atual->prox;
        }
        printf("\n");
    }
}

void liberarHashLista(TabelaHashComLista *h) {
    if (h != NULL) {
        for (int i = 0; i < h->m; i++) {
            CelulaPais *atual = h->tabela[i];
            while (atual != NULL) {
                CelulaPais *prox = atual->prox;
                free(atual->elemento);
                free(atual);
                atual = prox;
            }
        }
        free(h->tabela);
        free(h);
    }
}

// Funções Auxiliares e Main (Comandos I, P, R, M)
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
    TabelaHashComReserva *hash = criarHashReserva(11, 3);
    char linha[256];

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strlen(linha) == 0) continue;
        if (strcmp(linha, "FIM") == 0) break;

        char comando = linha[0];
        char *argumento = linha + 1;
        while (*argumento == ' ' || *argumento == '\t') {
            argumento++;
        }

        switch (comando) {
            case 'I':
                if (!inserirReserva(hash, argumento)) {
                    printf("Erro\n");
                }
                break;
            case 'P':
                printf("%s\n", (pesquisarReserva(hash, argumento) != NULL) ? "Sim" : "Nao");
                break;
            case 'R':
                if (!removerReserva(hash, argumento)) {
                    printf("Erro\n");
                }
                break;
            case 'M':
                mostrarReserva(hash);
                break;
            default:
                break;
        }
    }

    liberarHashReserva(hash);
    return 0;
}