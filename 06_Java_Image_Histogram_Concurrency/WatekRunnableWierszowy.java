class WatekRunnableWierszowy implements Runnable {

    private int id_watku;
    private int num_threads;
    private Obraz obraz;

    public WatekRunnableWierszowy(int id_watku, int num_threads, Obraz obraz) {
        this.id_watku = id_watku;
        this.num_threads = num_threads;
        this.obraz = obraz;
    }

    @Override
    public void run() {
        // 1. Wątek w samotności liczy znaki w swoich wierszach i wpisuje do własnej, lokalnej tablicy.
        // Skokiem jest liczba wszystkich wątków (dekompozycja cykliczna).
        int[] local_hist = obraz.calculate_hist_w3_local(id_watku, num_threads);

        // 2. Kiedy skończy, puka do szefa i bezpiecznie (dzięki synchronized) dorzuca
        // swoje lokalne wyniki do ogólnego wiadra (hist_parallel).
        obraz.merge_histogram(local_hist);
    }
}