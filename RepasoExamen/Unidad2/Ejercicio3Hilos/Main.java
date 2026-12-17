// Clase que actúa como monitor y controla el aforo de la sala
class SalaGimnasio {
    // Límite máximo de personas dentro a la vez
    private final int aforoMaximo = 5;
    // Contador actual de personas dentro de la sala
    private int personasDentro = 0;

    // Método sincronizado para entrar a la sala (sección crítica)
    public synchronized void entrarSala(int idCliente) {
        // Mientras la sala esté llena, el hilo espera y suelta el cerrojo con wait()
        while (personasDentro >= aforoMaximo) {
            System.out.println("Cliente " + idCliente + " esperando (sala llena: " + personasDentro + "/" + aforoMaximo + ")");
            try {
                wait();
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }

        // Cuando hay sitio, entra el cliente y sube el contador
        personasDentro++;
        System.out.println("Cliente " + idCliente + " ha entrado (" + personasDentro + "/" + aforoMaximo + ")");
    }

    // Método sincronizado para salir de la sala y avisar a los que esperan
    public synchronized void salirSala(int idCliente) {
        personasDentro--;
        System.out.println("Cliente " + idCliente + " ha salido (" + personasDentro + "/" + aforoMaximo + ")");

        // Despierta a los hilos que estaban bloqueados en wait()
        notifyAll();
    }
}

// Hilo que representa a un cliente (extiende de Thread, así que cada objeto ya es un hilo)
class ClienteGimnasio extends Thread {
    private SalaGimnasio sala;
    private int idCliente;

    public ClienteGimnasio(SalaGimnasio sala, int idCliente) {
        this.sala = sala;
        this.idCliente = idCliente;
    }

    @Override
    public void run() {
        // 1. Intenta entrar en la sala respetando el aforo
        sala.entrarSala(idCliente);

        // 2. Simula el tiempo entrenando dentro (pasa a No ejecutable con sleep)
        try {
            Thread.sleep(2000);
        } catch (InterruptedException e) {
            e.printStackTrace();
        }

        // 3. Sale de la sala y avisa a los hilos en espera
        sala.salirSala(idCliente);
    }
}

// Clase principal que crea y arranca los 20 hilos cliente
public class Main {
    public static void main(String[] args) {
        // Una única sala compartida por los 20 clientes
        SalaGimnasio sala = new SalaGimnasio();

        for (int i = 1; i <= 20; i++) {
            ClienteGimnasio cliente = new ClienteGimnasio(sala, i);
            cliente.start();
        }
    }
}