class WatekRunnable implements Runnable {

    private int id_watku;
    private int start_znak;
    private int end_znak;
    private Obraz obraz;

    public WatekRunnable(int id_watku, int start_znak, int end_znak, Obraz obraz) {
        this.id_watku = id_watku;
        this.start_znak = start_znak;
        this.end_znak = end_znak;
        this.obraz = obraz;
    }

    @Override
    public void run() {
        // 1. Zliczenie wystąpień dla całego przydzielonego bloku znaków
        obraz.calculate_hist_w2(start_znak, end_znak);

        // 2. Wypisanie wyników znak po znaku (dzięki temu wątki mogą przeplatać swoje linie,
        // ale żadna pojedyncza linia nie zostanie przerwana w połowie)
        for (int k = start_znak; k < end_znak; k++) {
            obraz.print_hist_parallel(id_watku, k);
        }
    }
}