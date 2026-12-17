public class HiloSumasRestas implements Runnable {
    private static int numero = 1000;
    private int numveces;
    private String operacion;

    public HiloSumasRestas(int numveces, String operacion) {
        this.numveces = numveces;
        this.operacion = operacion;
    }

    public static int incrementar(int numveces) {
        synchronized (HiloSumasRestas.class) {
            for (int i = 0; i < numveces; i++) {
                numero++;
            }
            return numero;
        }
    }

    public static int decrementar(int numveces) {
        synchronized (HiloSumasRestas.class) {
            for (int i = 0; i < numveces; i++) {
                numero--;
            }
            return numero;
        }
    }

    public static int getNumero() {
        return numero;
    }

    @Override
    public void run() {
        if ("+".equals(operacion)) {
            incrementar(numveces);
        } else if ("-".equals(operacion)) {
            decrementar(numveces);
        }
    }
}