import  java.util.Random;


class Obraz {

    private int size_n;
    private int size_m;
    private char[][] tab;
    private char[] tab_symb;
    private int[] histogram;

    private int[] hist_parallel;

    public Obraz(int n, int m) {

        this.size_n = n;
        this.size_m = m;
        tab = new char[n][m];
        tab_symb = new char[94];

        final Random random = new Random();

        // for general case where symbols could be not just integers
        for(int k=0;k<94;k++) {
            tab_symb[k] = (char)(k+33); // substitute symbols
        }

        for(int i=0;i<n;i++) {
            for(int j=0;j<m;j++) {
                tab[i][j] = tab_symb[random.nextInt(94)];  // ascii 33-127
                //tab[i][j] = (char)(random.nextInt(94)+33);  // ascii 33-127
                System.out.print(tab[i][j]+" ");
            }
            System.out.print("\n");
        }
        System.out.print("\n\n");

        histogram = new int[94];
        clear_histogram();

        hist_parallel = new int[94];
        clear_hist_parallel();

    }

    public void clear_histogram(){

        for(int i=0;i<94;i++) histogram[i]=0;

    }

    public void calculate_histogram(){

        for(int i=0;i<size_n;i++) {
            for(int j=0;j<size_m;j++) {

                // optymalna wersja obliczania histogramu, wykorzystujÄca fakt, Ĺźe symbole w tablicy
                // moĹźna przeksztaĹciÄ w indeksy tablicy histogramu
                // histogram[(int)tab[i][j]-33]++;

                // wersja bardziej ogĂłlna dla tablicy symboli nie utoĹźsamianych z indeksami
                // tylko dla tej wersji sensowne jest zrĂłwnoleglenie w dziedzinie zbioru znakĂłw ASCII
                for(int k=0;k<94;k++) {
                    if(tab[i][j] == tab_symb[k]) histogram[k]++;
                    //if(tab[i][j] == (char)(k+33)) histogram[k]++;
                }

            }
        }

    }

// uniwersalny wzorzec dla rĂłĹźnych wariantĂłw zrĂłwnoleglenia - moĹźna go modyfikowaÄ dla
// rĂłĹźnych wersji dekompozycji albo stosowaÄ tak jak jest zapisane poniĹźej zmieniajÄc tylko
// parametry wywoĹania w wÄtkach
//
//calculate_histogram_wzorzec(start_wiersz, end_wiersz, skok_wiersz,
//                            start_kol, end_kol, skok_kol,
//                            start_znak, end_znak, skok_znak){
//
//  for(int i=start_wiersz;i<end_wiersz;i+=skok_wiersz) {
//     for(int j=start_kol;j<end_kol;j+=skok_kol) {
//        for(int k=start_znak;k<end_znak;k+=skok_znak) {
//           if(tab[i][j] == tab_symb[k]) histogram[k]++;
//


    public void print_histogram(){

        for(int i=0;i<94;i++) {
            System.out.print(tab_symb[i]+" "+histogram[i]+"\n");
            //System.out.print((char)(i+33)+" "+histogram[i]+"\n");
        }

    }

    // Czyszczenie tablicy równoległej (potrzebne przed startem kolejnego wariantu)
    public void clear_hist_parallel() {
        for (int i = 0; i < 94; i++) hist_parallel[i] = 0;
    }

    // WARIANT 1: Obliczanie histogramu dla jednego konkretnego znaku (o indeksie id_znaku)
    // Nie wymaga synchronized, bo każdy wątek pisze do innej komórki hist_parallel[id_znaku]
    public void calculate_hist_w1(int id_znaku) {
        for (int i = 0; i < size_n; i++) {
            for (int j = 0; j < size_m; j++) {
                if (tab[i][j] == tab_symb[id_znaku]) {
                    hist_parallel[id_znaku]++;
                }
            }
        }
    }

    // WARIANT 2: Obliczanie histogramu dla przedziału znaków [start_znak, end_znak)
    // Również nie wymaga synchronized - przedziały znaków dla wątków są rozłączne
    public void calculate_hist_w2(int start_znak, int end_znak) {
        for (int i = 0; i < size_n; i++) {
            for (int j = 0; j < size_m; j++) {
                for (int k = start_znak; k < end_znak; k++) {
                    if (tab[i][j] == tab_symb[k]) {
                        hist_parallel[k]++;
                    }
                }
            }
        }
    }

    // Drukowanie linii histogramu dla pojedynczego znaku (wspólne dla Wariantu 1 i 2)
    // MUSI być synchronized, żeby wątki nie przerywały sobie w trakcie rysowania znaków '='
    public synchronized void print_hist_parallel(int id_watku, int id_znaku) {
        System.out.print("Wątek " + id_watku + ": " + tab_symb[id_znaku] + " ");
        for (int i = 0; i < hist_parallel[id_znaku]; i++) {
            System.out.print("=");
        }
        System.out.print("\n");
    }

    // Porównanie wyniku sekwencyjnego (histogram) z równoległym (hist_parallel)
    public void compare_histograms() {
        boolean zgodne = true;
        for (int i = 0; i < 94; i++) {
            if (histogram[i] != hist_parallel[i]) {
                zgodne = false;
                System.out.println("BŁĄD dla znaku " + tab_symb[i] + ": sekw=" + histogram[i] + ", rown=" + hist_parallel[i]);
            }
        }
        if (zgodne) {
            System.out.println(">>> WERYFIKACJA: Histogramy (sekwencyjny i równoległy) są IDENTYCZNE! <<<\n");
        }
    }


    // --- METODY DLA WARIANTU 3 (Dekompozycja obrazu - wierszowa cykliczna) ---

    // 1. Obliczanie lokalnego histogramu tylko dla przydzielonych wierszy
    public int[] calculate_hist_w3_local(int start_wiersz, int skok) {
        int[] local_hist = new int[94]; // Prywatna tablica wątku



        // Przeskakujemy co "skok" (np. przy 4 wątkach, Wątek 0 bierze wiersze 0, 4, 8...)
        for (int i = start_wiersz; i < size_n; i += skok) {
            for (int j = 0; j < size_m; j++) {
                // Szybkie (optymalne) liczenie z rzutowaniem znaku na int (zgodnie z instrukcją)
                local_hist[(int)tab[i][j] - 33]++;
            }
        }
        return local_hist; // Wątek zwraca swój wyliczony fragment
    }

    // 2. Dodanie wyników lokalnych do tablicy głównej (wymaga synchronized!)
    public synchronized void merge_histogram(int[] local_hist) {
        for (int i = 0; i < 94; i++) {
            hist_parallel[i] += local_hist[i];
        }
    }

    // 3. Wypisanie całego histogramu równoległego przez wątek główny
    public void print_hist_parallel_all() {
        for (int i = 0; i < 94; i++) {
            System.out.print(tab_symb[i] + " " + hist_parallel[i] + "\n");
        }
    }


    // --- ZADANIE 9: Obliczanie dla dekompozycji 2D (blokowej obrazu) ---
    public int[] calculate_hist_2D(int start_wiersz, int end_wiersz, int start_kol, int end_kol) {
        int[] local_hist = new int[94];

        for (int i = start_wiersz; i < end_wiersz; i++) {
            for (int j = start_kol; j < end_kol; j++) {
                local_hist[(int)tab[i][j] - 33]++;
            }
        }
        return local_hist;
    }


}