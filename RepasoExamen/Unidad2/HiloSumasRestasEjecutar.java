public class HiloSumasRestasEjecutar{
    public static void main (String[] args){
        HiloSumasRestas h1 = new HiloSumasRestas(100, "+");
        HiloSumasRestas h2 = new HiloSumasRestas(200, "-");
        HiloSumasRestas h3 = new HiloSumasRestas(1, "+");
        HiloSumasRestas h4 = new HiloSumasRestas(1, "-");

        Thread hilo1 = new Thread(h1, "HiloSuma1");
        Thread hilo2 = new Thread(h2, "HiloResta1");
        Thread hilo3 = new Thread(h3, "HiloSuma2");
        Thread hilo4 = new Thread(h4, "HiloResta2");

        hilo1.start();
        hilo2.start();
        hilo3.start();
        hilo4.start();
        try{
            hilo1.join();
            hilo2.join();
            hilo3.join();
            hilo4.join();
        }catch(Exception e){
            System.out.println(e);
        }

        System.out.println("Resultado final: " + HiloSumasRestas.getNumero());
    }
}