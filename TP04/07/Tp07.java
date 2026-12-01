import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.Locale;
import java.util.Scanner;

class Data {
    private int ano;
    private int mes;
    private int dia;

    public Data(int ano, int mes, int dia) {
        this.ano = ano;
        this.mes = mes;
        this.dia = dia;
    }

    public int getAno() { return ano; }
    public int getMes() { return mes; }
    public int getDia() { return dia; }

    public static Data parseData(String s) {
        Data data = null;
        if (s != null && !s.isEmpty()) {
            String[] partes = s.split("-");
            if (partes.length == 3) {
                int ano = Integer.parseInt(partes[0].trim());
                int mes = Integer.parseInt(partes[1].trim());
                int dia = Integer.parseInt(partes[2].trim());
                data = new Data(ano, mes, dia);
            }
        }
        return data;
    }

    public String format() {
        return String.format("%02d/%02d/%d", dia, mes, ano);
    }
}

class Veiculo {
    private int id;
    private String marca;
    private String modelo;
    private int ano;
    private String categoria;
    private String[] combustivel;
    private int cilindros;
    private double cilindrada;
    private String transmissao;
    private String tracao;
    private double consumoCidade;
    private double consumoEstrada;
    private double co2;
    private boolean turbo;
    private Data dataRegistro;

    public Veiculo(int id, String marca, String modelo, int ano, String categoria, String[] combustivel,
                   int cilindros, double cilindrada, String transmissao, String tracao,
                   double consumoCidade, double consumoEstrada, double co2, boolean turbo, Data dataRegistro) {
        this.id = id;
        this.marca = marca;
        this.modelo = modelo;
        this.ano = ano;
        this.categoria = categoria;
        this.combustivel = combustivel;
        this.cilindros = cilindros;
        this.cilindrada = cilindrada;
        this.transmissao = transmissao;
        this.tracao = tracao;
        this.consumoCidade = consumoCidade;
        this.consumoEstrada = consumoEstrada;
        this.co2 = co2;
        this.turbo = turbo;
        this.dataRegistro = dataRegistro;
    }

    public int getId() { return id; }
    public String getMarca() { return marca; }
    public String getModelo() { return modelo; }
    public int getAno() { return ano; }
    public String getCategoria() { return categoria; }
    public String[] getCombustivel() { return combustivel; }
    public int getCilindros() { return cilindros; }
    public double getCilindrada() { return cilindrada; }
    public String getTransmissao() { return transmissao; }
    public String getTracao() { return tracao; }
    public double getConsumoCidade() { return consumoCidade; }
    public double getConsumoEstrada() { return consumoEstrada; }
    public double getCo2() { return co2; }
    public boolean isTurbo() { return turbo; }
    public Data getDataRegistro() { return dataRegistro; }

    public static Veiculo parseVeiculo(String s) {
        if (s == null || s.isEmpty()) return null;
        String[] campos = s.split(",");

        int id = Integer.parseInt(campos[0].trim());
        String marca = campos[1].trim();
        String modelo = campos[2].trim();
        int ano = Integer.parseInt(campos[3].trim());
        String categoria = campos[4].trim();

        String[] combustivel = campos[5].trim().split(";");
        for (int i = 0; i < combustivel.length; i++) {
            combustivel[i] = combustivel[i].trim();
        }

        int cilindros = Integer.parseInt(campos[6].trim());
        double cilindrada = Double.parseDouble(campos[7].trim());
        String transmissao = campos[8].trim();
        String tracao = campos[9].trim();
        double consumoCidade = Double.parseDouble(campos[10].trim());
        double consumoEstrada = Double.parseDouble(campos[11].trim());
        double co2 = Double.parseDouble(campos[12].trim());
        boolean turbo = Boolean.parseBoolean(campos[13].trim());
        Data dataRegistro = Data.parseData(campos[14].trim());

        return new Veiculo(id, marca, modelo, ano, categoria, combustivel, cilindros,
                           cilindrada, transmissao, tracao, consumoCidade, consumoEstrada,
                           co2, turbo, dataRegistro);
    }

    public String format() {
        StringBuilder sbComb = new StringBuilder();
        for (int i = 0; i < combustivel.length; i++) {
            sbComb.append(combustivel[i]);
            if (i < combustivel.length - 1) {
                sbComb.append(",");
            }
        }

        String dataStr = (dataRegistro != null) ? dataRegistro.format() : "";

        return String.format(Locale.US, "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %b ## %s]",
                id, marca, modelo, ano, categoria, sbComb.toString(), cilindros,
                cilindrada, transmissao, tracao, consumoCidade, consumoEstrada,
                co2, turbo, dataStr);
    }
}

class LeitorCsv {
    public static Veiculo[] ler(String caminhoArquivo) {
        File arquivo = new File(caminhoArquivo);
        if (!arquivo.exists()) {
            arquivo = new File("veiculos.csv");
        }

        int totalLinhas = 0;
        try (BufferedReader br = new BufferedReader(new FileReader(arquivo))) {
            String linha = br.readLine();
            while ((linha = br.readLine()) != null) {
                if (!linha.trim().isEmpty()) {
                    totalLinhas++;
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        }

        Veiculo[] veiculos = new Veiculo[totalLinhas];
        int idx = 0;

        try (BufferedReader br = new BufferedReader(new FileReader(arquivo))) {
            String linha = br.readLine();
            while ((linha = br.readLine()) != null) {
                if (!linha.trim().isEmpty()) {
                    Veiculo v = Veiculo.parseVeiculo(linha);
                    if (v != null) {
                        veiculos[idx++] = v;
                    }
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        }

        return veiculos;
    }
}

class NoAVL {
    public Veiculo elemento;
    public NoAVL esq;
    public NoAVL dir;
    public int nivel;

    public NoAVL(Veiculo elemento) {
        this.elemento = elemento;
        this.esq = null;
        this.dir = null;
        this.nivel = 1;
    }

    public static int getNivel(NoAVL no) {
        return (no == null) ? 0 : no.nivel;
    }

    public void setNivel() {
        this.nivel = 1 + Math.max(getNivel(esq), getNivel(dir));
    }
}

class ArvoreAVL {
    private NoAVL raiz;

    public ArvoreAVL() {
        this.raiz = null;
    }

    public void inserir(Veiculo v) {
        if (v != null) {
            raiz = inserir(v, raiz);
        }
    }

    private NoAVL inserir(Veiculo v, NoAVL i) {
        if (i == null) {
            i = new NoAVL(v);
        } else {
            int cmp = v.getModelo().compareTo(i.elemento.getModelo());
            if (cmp < 0) {
                i.esq = inserir(v, i.esq);
            } else if (cmp > 0) {
                i.dir = inserir(v, i.dir);
            }
            // Se cmp == 0, ignora (chave ja existe na arvore)
        }
        return balancear(i);
    }

    private NoAVL balancear(NoAVL no) {
        if (no != null) {
            int fator = NoAVL.getNivel(no.dir) - NoAVL.getNivel(no.esq);

            // Se balanceada, apenas atualiza o nivel
            if (Math.abs(fator) <= 1) {
                no.setNivel();
            } else if (fator == 2) {
                int fatorFilhoDir = NoAVL.getNivel(no.dir.dir) - NoAVL.getNivel(no.dir.esq);
                // Se o filho a direita tambem estiver desbalanceado para a esquerda, rotacao dupla
                if (fatorFilhoDir == -1) {
                    no.dir = rotacionarDir(no.dir);
                }
                no = rotacionarEsq(no);
            } else if (fator == -2) {
                int fatorFilhoEsq = NoAVL.getNivel(no.esq.dir) - NoAVL.getNivel(no.esq.esq);
                // Se o filho a esquerda tambem estiver desbalanceado para a direita, rotacao dupla
                if (fatorFilhoEsq == 1) {
                    no.esq = rotacionarEsq(no.esq);
                }
                no = rotacionarDir(no);
            }
        }
        return no;
    }

    private NoAVL rotacionarDir(NoAVL no) {
        NoAVL noEsq = no.esq;
        NoAVL noEsqDir = noEsq.dir;

        noEsq.dir = no;
        no.esq = noEsqDir;

        no.setNivel();
        noEsq.setNivel();

        return noEsq;
    }

    private NoAVL rotacionarEsq(NoAVL no) {
        NoAVL noDir = no.dir;
        NoAVL noDirEsq = noDir.esq;

        noDir.esq = no;
        no.dir = noDirEsq;

        no.setNivel();
        noDir.setNivel();

        return noDir;
    }

    public void pesquisar(String modelo) {
        StringBuilder caminho = new StringBuilder("raiz");
        boolean encontrado = pesquisar(modelo, raiz, caminho);
        caminho.append(encontrado ? " SIM" : " NAO");
        System.out.println(caminho.toString());
    }

    private boolean pesquisar(String modelo, NoAVL i, StringBuilder caminho) {
        if (i == null) {
            return false;
        }
        int cmp = modelo.compareTo(i.elemento.getModelo());
        if (cmp == 0) {
            return true;
        } else if (cmp < 0) {
            caminho.append(" esq");
            return pesquisar(modelo, i.esq, caminho);
        } else {
            caminho.append(" dir");
            return pesquisar(modelo, i.dir, caminho);
        }
    }

    public void caminharCentral() {
        caminharCentral(raiz);
    }

    private void caminharCentral(NoAVL i) {
        if (i != null) {
            caminharCentral(i.esq);
            System.out.println(i.elemento.format());
            caminharCentral(i.dir);
        }
    }
}

public class Tp07 {
    private static Veiculo buscarPorId(Veiculo[] todos, int id) {
        for (int i = 0; i < todos.length; i++) {
            if (todos[i] != null && todos[i].getId() == id) {
                return todos[i];
            }
        }
        return null;
    }

    public static void main(String[] args) {
        Veiculo[] todosVeiculos = LeitorCsv.ler("/tmp/veiculos.csv");
        ArvoreAVL arvore = new ArvoreAVL();

        Scanner scanner = new Scanner(System.in);

        // 1a parte: leitura dos IDs para insercao ate encontrar -1
        while (scanner.hasNextLine()) {
            String linha = scanner.nextLine().trim();
            if (linha.isEmpty()) {
                continue;
            }
            if (linha.equals("-1")) {
                break;
            }
            int idBusca = Integer.parseInt(linha);
            Veiculo v = buscarPorId(todosVeiculos, idBusca);
            if (v != null) {
                arvore.inserir(v);
            }
        }

        // 2a parte: leitura das chaves (modelo) para pesquisa ate encontrar FIM
        while (scanner.hasNextLine()) {
            String linha = scanner.nextLine();
            String chave = linha.trim();
            if (chave.isEmpty()) {
                continue;
            }
            if (chave.equals("FIM")) {
                break;
            }
            arvore.pesquisar(chave);
        }

        // 3a parte: caminhamento em ordem dos registros presentes na arvore
        arvore.caminharCentral();

        scanner.close();
    }
}