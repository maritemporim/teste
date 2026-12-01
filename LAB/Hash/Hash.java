import java.util.Scanner;

// PARTE 1: Tabela Hash com Área de Reserva
class TabelaHashComReserva {
    private String[] tabela;
    private int m;
    private int r;
    private int nr;

    public TabelaHashComReserva(int m, int r) {
        this.m = m;
        this.r = r;
        this.nr = 0;
        this.tabela = new String[m + r];
    }

    private int hash(String chave) {
        int soma = 0;
        for (int i = 0; i < chave.length(); i++) {
            soma += chave.charAt(i);
        }
        return ((soma % m) + m) % m;
    }

    private boolean isPosicaoLivre(int pos) {
        return tabela[pos] == null;
    }

    public void inserir(String chave) throws Exception {
        if (chave == null) {
            throw new Exception("Chave nula.");
        }
        if (pesquisar(chave) != null) {
            throw new Exception("Insercao duplicada: " + chave);
        }

        int pos = hash(chave);
        if (isPosicaoLivre(pos)) {
            tabela[pos] = chave;
        } else if (nr < r) {
            tabela[m + nr] = chave;
            nr++;
        } else {
            throw new Exception("Overflow da area de reserva ao inserir: " + chave);
        }
    }

    public String pesquisar(String chave) {
        if (chave == null) {
            return null;
        }
        int pos = hash(chave);
        if (chave.equals(tabela[pos])) {
            return tabela[pos];
        }
        for (int i = 0; i < nr; i++) {
            if (chave.equals(tabela[m + i])) {
                return tabela[m + i];
            }
        }
        return null;
    }

    public String remover(String chave) {
        if (chave == null) {
            return null;
        }

        int pos = hash(chave);
        if (chave.equals(tabela[pos])) {
            String removido = tabela[pos];
            tabela[pos] = null;

            for (int i = 0; i < nr; i++) {
                int idxReserva = m + i;
                if (tabela[idxReserva] != null && hash(tabela[idxReserva]) == pos) {
                    tabela[pos] = tabela[idxReserva];
                    for (int j = i; j < nr - 1; j++) {
                        tabela[m + j] = tabela[m + j + 1];
                    }
                    tabela[m + nr - 1] = null;
                    nr--;
                    break;
                }
            }
            return removido;
        }

        for (int i = 0; i < nr; i++) {
            int idxReserva = m + i;
            if (chave.equals(tabela[idxReserva])) {
                String removido = tabela[idxReserva];
                for (int j = i; j < nr - 1; j++) {
                    tabela[m + j] = tabela[m + j + 1];
                }
                tabela[m + nr - 1] = null;
                nr--;
                return removido;
            }
        }

        return null;
    }

    public void mostrar() {
        for (int i = 0; i < m + r; i++) {
            String area = (i < m) ? "Principal" : "Reserva";
            String conteudo = (tabela[i] != null) ? tabela[i] : "";
            System.out.println(i + " | " + area + " | " + conteudo);
        }
    }
}
// PARTE 2: Tabela Hash com Rehash
class TabelaHashComRehash {
    private String[] tabela;
    private int m;
    private int qtde;

    public TabelaHashComRehash(int m) {
        this.m = m;
        this.qtde = 0;
        this.tabela = new String[m];
    }

    private int somaAscii(String chave) {
        int soma = 0;
        for (int i = 0; i < chave.length(); i++) {
            soma += chave.charAt(i);
        }
        return soma;
    }

    private int hash(String chave) {
        int soma = somaAscii(chave);
        return ((soma % m) + m) % m;
    }

    private int rehash(String chave) {
        int soma = somaAscii(chave) + 1;
        return ((soma % m) + m) % m;
    }

    private boolean isPosicaoLivre(int pos) {
        return tabela[pos] == null;
    }

    public void inserir(String chave) throws Exception {
        if (chave == null) {
            throw new Exception("Chave nula.");
        }
        if (pesquisar(chave) != null) {
            throw new Exception("Insercao duplicada: " + chave);
        }
        if (qtde >= m) {
            throw new Exception("Tabela cheia ao inserir: " + chave);
        }

        int pos1 = hash(chave);
        if (isPosicaoLivre(pos1)) {
            tabela[pos1] = chave;
            qtde++;
            return;
        }

        int pos2 = rehash(chave);
        if (isPosicaoLivre(pos2)) {
            tabela[pos2] = chave;
            qtde++;
            return;
        }

        throw new Exception("Colisao sem espaco no rehash para: " + chave);
    }

    public String pesquisar(String chave) {
        if (chave == null) {
            return null;
        }
        int pos1 = hash(chave);
        if (chave.equals(tabela[pos1])) {
            return tabela[pos1];
        }
        int pos2 = rehash(chave);
        if (chave.equals(tabela[pos2])) {
            return tabela[pos2];
        }
        return null;
    }

    public String remover(String chave) {
        if (chave == null) {
            return null;
        }
        int pos1 = hash(chave);
        if (chave.equals(tabela[pos1])) {
            String removido = tabela[pos1];
            tabela[pos1] = null;
            qtde--;
            return removido;
        }
        int pos2 = rehash(chave);
        if (chave.equals(tabela[pos2])) {
            String removido = tabela[pos2];
            tabela[pos2] = null;
            qtde--;
            return removido;
        }
        return null;
    }

    public void mostrar() {
        for (int i = 0; i < m; i++) {
            String conteudo = (tabela[i] != null) ? tabela[i] : "";
            System.out.println(i + " | Principal | " + conteudo);
        }
    }
}

// PARTE 3: Tabela Hash com Lista Encadeada
class CelulaPais {
    public String elemento;
    public CelulaPais prox;

    public CelulaPais(String elemento) {
        this.elemento = elemento;
        this.prox = null;
    }
}

class TabelaHashComLista {
    private CelulaPais[] tabela;
    private int m;

    public TabelaHashComLista(int m) {
        this.m = m;
        this.tabela = new CelulaPais[m];
    }

    private int hash(String chave) {
        int soma = 0;
        for (int i = 0; i < chave.length(); i++) {
            soma += chave.charAt(i);
        }
        return ((soma % m) + m) % m;
    }

    public void inserir(String chave) throws Exception {
        if (chave == null) {
            throw new Exception("Chave nula.");
        }
        if (pesquisar(chave) != null) {
            throw new Exception("Insercao duplicada: " + chave);
        }

        int pos = hash(chave);
        CelulaPais novo = new CelulaPais(chave);
        if (tabela[pos] == null) {
            tabela[pos] = novo;
        } else {
            CelulaPais atual = tabela[pos];
            while (atual.prox != null) {
                atual = atual.prox;
            }
            atual.prox = novo;
        }
    }

    public String pesquisar(String chave) {
        if (chave == null) {
            return null;
        }
        int pos = hash(chave);
        for (CelulaPais i = tabela[pos]; i != null; i = i.prox) {
            if (chave.equals(i.elemento)) {
                return i.elemento;
            }
        }
        return null;
    }

    public String remover(String chave) {
        if (chave == null) {
            return null;
        }
        int pos = hash(chave);
        CelulaPais anterior = null;
        CelulaPais atual = tabela[pos];

        while (atual != null) {
            if (chave.equals(atual.elemento)) {
                if (anterior == null) {
                    tabela[pos] = atual.prox;
                } else {
                    anterior.prox = atual.prox;
                }
                return atual.elemento;
            }
            anterior = atual;
            atual = atual.prox;
        }
        return null;
    }

    public void mostrar() {
        for (int i = 0; i < m; i++) {
            StringBuilder sb = new StringBuilder();
            for (CelulaPais j = tabela[i]; j != null; j = j.prox) {
                if (sb.length() > 0) {
                    sb.append(" -> ");
                }
                sb.append(j.elemento);
            }
            System.out.println(i + " | Principal | " + sb.toString());
        }
    }
}

// Programa Principal 
public class Hash {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        TabelaHashComReserva hashReserva = new TabelaHashComReserva(11, 3);

        while (scanner.hasNextLine()) {
            String linha = scanner.nextLine().trim();
            if (linha.isEmpty()) {
                continue;
            }
            if (linha.equals("FIM")) {
                break;
            }

            char comando = linha.charAt(0);
            String argumento = (linha.length() > 1) ? linha.substring(1).trim() : "";

            switch (comando) {
                case 'I':
                    try {
                        hashReserva.inserir(argumento);
                    } catch (Exception e) {
                        System.out.println("Erro");
                    }
                    break;
                case 'P':
                    System.out.println(hashReserva.pesquisar(argumento) != null ? "Sim" : "Nao");
                    break;
                case 'R':
                    if (hashReserva.remover(argumento) == null) {
                        System.out.println("Erro");
                    }
                    break;
                case 'M':
                    hashReserva.mostrar();
                    break;
                default:
                    break;
            }
        }

        scanner.close();
    }
}