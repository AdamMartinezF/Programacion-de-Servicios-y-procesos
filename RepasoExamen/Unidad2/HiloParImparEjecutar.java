class HiloParImpar implements Runnable {
    private int tipo;
    public HiloParImpar(int tipo) {
        this.tipo = tipo; // asigna tipo
    }
    @Override
    public void run() {
        if (tipo == 1) {
            for (int i = 2; i <= 100; i += 2) { // pares 2-100
                System.out.println("HILO xx generando número par " + i);
            }
        } else {
            for (int j = 101; j <= 199; j += 2) { // impares 101-199
                System.out.println("HILO yy generando número impar " + j);
            }
        }
    }
}
public class HiloParImparEjecutar {
    public static void main(String[] args) {
        Thread h1 = new Thread(new HiloParImpar(1));
        Thread h2 = new Thread(new HiloParImpar(2)); 
        h1.start(); 
        try{
            h1.join();
        }catch(Exception e){System.out.println("Ha ocurrido una excepcion");}
        h2.start();
    }
}
