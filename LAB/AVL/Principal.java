package AVL;
import java.util.Scanner;

class No {
    public int elemento;
    public No esq, dir; 
    public int nivel; 

    public No(int elemento) {
        this(elemento, null, null);
    }

    public No(int elemento, No esq, No dir) {
        this.elemento = elemento;
        this.esq = esq;
        this.dir = dir;
        this.nivel = 1;
    }

    private static int getNivel(No i) {
        return (i == null) ? 0 : i.nivel;
    }

    public void setNivel() {
        this.nivel = 1 + Math.max(getNivel(esq), getNivel(dir));
    }

    public int getFatorBalanceamento() {
        return getNivel(dir) - getNivel(esq);
    }
}

class ArvoreBinaria {
    private No raiz; 

    public ArvoreBinaria() {
        raiz = null;
    }

    public String caminharCentral() {
        StringBuilder sb = new StringBuilder();
        caminharCentral(raiz, sb);
        return sb.toString();
    }

    private void caminharCentral(No i, StringBuilder sb) {
        if (i != null) {
            caminharCentral(i.esq, sb);
            if (sb.length() > 0) {
                sb.append(' ');
            }
            sb.append(i.elemento).append('(').append(i.nivel).append(")(fb=")
              .append(i.getFatorBalanceamento()).append(')');
            caminharCentral(i.dir, sb);
        }
    }

    public void inserir(int x) throws Exception {
        raiz = inserir(x, raiz);
    }

    private No inserir(int x, No i) throws Exception {
        if (i == null) {
            i = new No(x);

        } else if (x < i.elemento) {
            i.esq = inserir(x, i.esq);

        } else if (x > i.elemento) {
            i.dir = inserir(x, i.dir);

        } else {
            throw new Exception("Erro ao inserir!");
        }

        return balancear(i);
    }

    /** rotacao simples a esquerda. */
    private No rotacionarEsq(No i) {
        No filhoDir = i.dir;
        i.dir = filhoDir.esq;
        filhoDir.esq = i;

        i.setNivel();
        filhoDir.setNivel();
        return filhoDir;
    }

    /** rotacao simples a direita. */
    private No rotacionarDir(No i) {
        No filhoEsq = i.esq;
        i.esq = filhoEsq.dir;
        filhoEsq.dir = i;

        i.setNivel();
        filhoEsq.setNivel();
        return filhoEsq;
    }

    /** rotacao dupla direita-esquerda. */
    private No rotacionarDirEsq(No i) {
        i.dir = rotacionarDir(i.dir);
        return rotacionarEsq(i);
    }

    /** rotacao dupla esquerda-direita. */
    private No rotacionarEsqDir(No i) {
        i.esq = rotacionarEsq(i.esq);
        return rotacionarDir(i);
    }

    /** regras de balanceamento da AVL */
    private No balancear(No i) {
        if (i != null) {
            int fb = i.getFatorBalanceamento();

            if (fb == 2) {
                if (i.dir.getFatorBalanceamento() == -1) {
                    i = rotacionarDirEsq(i);
                } else {
                    i = rotacionarEsq(i);
                }

            } else if (fb == -2) {
                if (i.esq.getFatorBalanceamento() == 1) {
                    i = rotacionarEsqDir(i);
                } else {
                    i = rotacionarDir(i);
                }

            } else {
                i.setNivel();
            }
        }
        return i;
    }
}

public class Principal {
    public static void main(String[] args) throws Exception {
			Scanner sc = new Scanner(System.in);

	while (sc.hasNextInt()) {
		int n = sc.nextInt();
		ArvoreBinaria avl = new ArvoreBinaria();

		for (int bts = 0; bts < n; bts++) {
			int x = sc.nextInt();
			try {
				avl.inserir(x);
			} catch (Exception e) {
				// elemento repetido: ignora
			}
		}

		System.out.println(avl.caminharCentral());
	}

	sc.close();
    }
}