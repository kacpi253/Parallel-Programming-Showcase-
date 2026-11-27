class WatekRunnable2D implements Runnable {

    private int id_x; // Współrzędna X (wierszowa) wątku w siatce
    private int id_y; // Współrzędna Y (kolumnowa) wątku w siatce
    private int start_w, end_w;
    private int start_k, end_k;
    private Obraz obraz;

    public WatekRunnable2D(int id_x, int id_y, int start_w, int end_w, int start_k, int end_k, Obraz obraz) {
        this.id_x = id_x;
        this.id_y = id_y;
        this.start_w = start_w;
        this.end_w = end_w;
        this.start_k = start_k;
        this.end_k = end_k;
        this.obraz = obraz;
    }

    @Override
    public void run() {
        int[] local_hist = obraz.calculate_hist_2D(start_w, end_w, start_k, end_k);
        obraz.merge_histogram(local_hist);
    }
}