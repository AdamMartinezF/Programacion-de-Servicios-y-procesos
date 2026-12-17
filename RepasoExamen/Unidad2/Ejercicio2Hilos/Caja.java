public class Caja {
    public int id;
    public boolean ocupado;

    public Caja(int id) {
        this.id = id;
        this.ocupado = false;
    }

    public synchronized boolean intentarOcupar() {
        if (!ocupado) {
            ocupado = true;
            return true;
        }
        return false;
    }

    public synchronized void liberar() {
        ocupado = false;
        notifyAll();
    }
}