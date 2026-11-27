class Watek extends Thread {

    private int id_watku;
    private int id_znaku;
    private Obraz obraz;

    public Watek(int id_watku, int id_znaku, Obraz obraz) {
        this.id_watku = id_watku;
        this.id_znaku = id_znaku;
        this.obraz = obraz;
    }

    @Override
    public void run() {
        obraz.calculate_hist_w1(id_znaku);
        obraz.print_hist_parallel(id_watku, id_znaku);
    }
}