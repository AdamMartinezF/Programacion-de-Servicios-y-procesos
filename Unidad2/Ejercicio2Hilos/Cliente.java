public class Cliente implements Runnable {
    private int id;
    private Caja[] cajas;
    private Object cerrojoCajas;

    public Cliente(int id, Caja[] cajas, Object cerrojoCajas) {
        this.id = id;
        this.cajas = cajas;
        this.cerrojoCajas = cerrojoCajas;
    }

    @Override
    public void run() {
        Caja cajaAsignada = null;

        while (cajaAsignada == null) {
            for (Caja caja : cajas) {
                if (caja.intentarOcupar()) {
                    cajaAsignada = caja;
                    break;
                }
            }

            if (cajaAsignada == null) {
                synchronized (cerrojoCajas) {
                    System.out.println("Cliente " + id + " en cola de espera");
                    try {
                        cerrojoCajas.wait();
                    } catch (InterruptedException e) {
                        System.out.println(e);
                    }
                }
            }
        }

        System.out.println("Caja " + cajaAsignada.id + " atendiendo al cliente " + id);

        try {
            Thread.sleep(5000); // Simula el tiempo que el cliente tarda en usar la caja
        } catch (InterruptedException e) {
            System.out.println(e);
        }

        cajaAsignada.liberar();
        System.out.println("Caja " + cajaAsignada.id + " terminó con el cliente " + id);

        synchronized (cerrojoCajas) {
            cerrojoCajas.notifyAll();
        }
    }
}