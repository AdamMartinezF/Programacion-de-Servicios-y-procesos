public class Main {

    public static void main(String[] args) {
        Caja[] cajas = {
            new Caja(1),
            new Caja(2),
            new Caja(3)
        };

        Object cerrojoCajas = new Object();
        Thread[] hilosClientes = new Thread[15];

        for (int i = 0; i < hilosClientes.length; i++) {
            Cliente cliente = new Cliente(i + 1, cajas, cerrojoCajas);
            hilosClientes[i] = new Thread(cliente);
            hilosClientes[i].start();
        }

        for (Thread hilo : hilosClientes) {
            try {
                hilo.join();
            } catch (InterruptedException e) {
                System.out.println(e);
            }
        }

        System.out.println("Supermercado cerrado.");
    }
}