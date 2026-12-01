import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.util.Scanner;
import java.util.Locale;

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
        int totalLinhas = 0;

        try (BufferedReader br = new BufferedReader(new FileReader(caminhoArquivo))) {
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

        try (BufferedReader br = new BufferedReader(new FileReader(caminhoArquivo))) {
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

public class Tp04 {
    private static final int K_PARCIAL = 10;

    public static boolean maior(Veiculo v1, Veiculo v2) {
        if (v1.getCo2() != v2.getCo2()) {
            return v1.getCo2() > v2.getCo2();
        }
        int compTransmissao = v1.getTransmissao().compareTo(v2.getTransmissao());
        if (compTransmissao != 0) {
            return compTransmissao > 0;
        }
        return v1.getId() > v2.getId();
    }

    // implementação do Heapsort parcial para os k menores elementos
    public static void heapsortParcial(Veiculo[] array, int n, int k) {
        if (n <= 0 || k <= 0) {
            return;
        }

        int limite = Math.min(n, k);

        // 1. Constrói max-heap apenas com os primeiros `limite` elementos
        for (int i = limite / 2 - 1; i >= 0; i--) {
            constroiHeap(array, limite, i);
        }

        // 2. Para cada elemento restante, se for menor que o maior do heap (raiz), substitui
        for (int i = limite; i < n; i++) {
            if (maior(array[0], array[i])) {
                Veiculo temp = array[0];
                array[0] = array[i];
                array[i] = temp;

                constroiHeap(array, limite, 0);
            }
        }

        // 3. Ordena apenas os `limite` elementos selecionados no heap
        for (int i = limite - 1; i > 0; i--) {
            Veiculo temp = array[0];
            array[0] = array[i];
            array[i] = temp;

            constroiHeap(array, i, 0);
        }
    }

    public static void constroiHeap(Veiculo[] array, int n, int i) {
        int maiorIndice = i;
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;

        if (esq < n && maior(array[esq], array[maiorIndice])) {
            maiorIndice = esq;
        }

        if (dir < n && maior(array[dir], array[maiorIndice])) {
            maiorIndice = dir;
        }

        if (maiorIndice != i) {
            Veiculo swap = array[i];
            array[i] = array[maiorIndice];
            array[maiorIndice] = swap;

            constroiHeap(array, n, maiorIndice);
        }
    }

    public static void main(String[] args) {
        Veiculo[] todosVeiculos = LeitorCsv.ler("/tmp/veiculos.csv");

        Scanner scanner = new Scanner(System.in);
        int capacidadeInicial = 100;
        Veiculo[] subVeiculosTemp = new Veiculo[capacidadeInicial];
        int nSub = 0;

        while (scanner.hasNextInt()) {
            int idBusca = scanner.nextInt();
            if (idBusca == -1) {
                break;
            }

            for (int i = 0; i < todosVeiculos.length; i++) {
                if (todosVeiculos[i].getId() == idBusca) {
                    if (nSub >= subVeiculosTemp.length) {
                        Veiculo[] novo = new Veiculo[subVeiculosTemp.length * 2];
                        System.arraycopy(subVeiculosTemp, 0, novo, 0, subVeiculosTemp.length);
                        subVeiculosTemp = novo;
                    }
                    subVeiculosTemp[nSub++] = todosVeiculos[i];
                    break;
                }
            }
        }

        Veiculo[] veiculosParaOrdenar = new Veiculo[nSub];
        for (int i = 0; i < nSub; i++) {
            veiculosParaOrdenar[i] = subVeiculosTemp[i];
        }

        // executa o Heapsort parcial
        if (veiculosParaOrdenar.length > 0) {
            heapsortParcial(veiculosParaOrdenar, veiculosParaOrdenar.length, K_PARCIAL);
        }

        int qtdSaida = Math.min(veiculosParaOrdenar.length, K_PARCIAL);
        for (int i = 0; i < qtdSaida; i++) {
            System.out.println(veiculosParaOrdenar[i].format());
        }

        scanner.close();
    }
}