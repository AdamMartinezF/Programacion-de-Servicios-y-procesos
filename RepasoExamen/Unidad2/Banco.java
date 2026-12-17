// Clase que representa la cuenta compartida con su saldo y operaciones sincronizadas
class CuentaBancaria {
    // Saldo inicial de la cuenta
    int saldo = 1000;

    // Método sincronizado para sacar dinero
    synchronized void sacarDinero(String nombre, int importe) {
        if (saldo >= importe) {
            saldo = saldo - importe;
            System.out.println(nombre + " sacó de la cuenta " + importe + "€");
            System.out.println("Saldo actual cuenta= " + saldo + "€");
        } else {
            System.out.println(nombre + " no puede sacar " + importe + "€ -> NO HAY SALDO SUFICIENTE");
            System.out.println("Saldo actual cuenta= " + saldo + "€");
        }

        // Después de la operación, dormir el hilo (pasa a No ejecutable por sleep)
        try {
            Thread.sleep(1000);
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
    }

    // Método sincronizado para ingresar dinero
    synchronized void ingresarDinero(String nombre, int importe) {
        saldo = saldo + importe;
        System.out.println(nombre + " ingresó en la cuenta " + importe + "€");
        System.out.println("Saldo actual cuenta= " + saldo + "€");

        // Después de la operación, dormir el hilo
        try {
            Thread.sleep(1000);
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
    }
}

// Hilo que hereda de Thread para sacar dinero
class HiloSacarDinero extends Thread {
    private CuentaBancaria cuenta;
    private String nombre;
    private int cantidad;

    // Constructor de la clase
    HiloSacarDinero(CuentaBancaria micuenta, String nombre, int cantidad) {
        this.cuenta = micuenta;
        this.nombre = nombre;
        this.cantidad = cantidad;
    }

    @Override
    public void run() {
        cuenta.sacarDinero(nombre, cantidad);
    }
}

// Hilo que hereda de Thread para ingresar dinero
class HiloIngresarDinero extends Thread {
    private CuentaBancaria cuenta;
    private String nombre;
    private int cantidad;

    // Constructor de la clase
    HiloIngresarDinero(CuentaBancaria micuenta, String nombre, int cantidad) {
        this.cuenta = micuenta;
        this.nombre = nombre;
        this.cantidad = cantidad;
    }

    @Override
    public void run() {
        cuenta.ingresarDinero(nombre, cantidad);
    }
}

// Clase principal
public class Banco {
    public static void main(String[] args) {
        // Creamos una única cuenta compartida por todos los hilos
        CuentaBancaria cuenta = new CuentaBancaria();

        // Creamos los hilos según las operaciones indicadas
        HiloIngresarDinero padre = new HiloIngresarDinero(cuenta, "Padre", 200);
        HiloSacarDinero madre = new HiloSacarDinero(cuenta, "Madre", 800);
        HiloIngresarDinero hijo1 = new HiloIngresarDinero(cuenta, "Hijo1", 300);
        HiloSacarDinero hijo2 = new HiloSacarDinero(cuenta, "Hijo2", 800);
        HiloSacarDinero abuelo = new HiloSacarDinero(cuenta, "Abuelo", 600);

        // Iniciamos todos los hilos
        padre.start();
        madre.start();
        hijo1.start();
        hijo2.start();
        abuelo.start();
    }
}