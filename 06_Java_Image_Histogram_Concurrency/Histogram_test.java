import java.util.Scanner;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

class Histogram_test {

    public static void main(String[] args) {

        Scanner scanner = new Scanner(System.in);

        System.out.println("Set image size: n (#rows), m(#kolumns)");
        int n = scanner.nextInt();
        int m = scanner.nextInt();
        Obraz obraz_1 = new Obraz(n, m);

        // --- WERSJA SEKWENCYJNA ---
        System.out.println("=== WERSJA SEKWENCYJNA ===");
        obraz_1.calculate_histogram();
        obraz_1.print_histogram();

        // --- WARIANT 1: Dziedziczenie po Thread (1 wątek = 1 znak, czyli 94 wątki) ---
        System.out.println("\n=== WARIANT 1 (extends Thread - 94 wątki, po 1 na znak) ===");
        int liczba_znakow = 94;
        Watek[] NewThr = new Watek[liczba_znakow];

        for (int i = 0; i < liczba_znakow; i++) {
            (NewThr[i] = new Watek(i, i, obraz_1)).start();
        }

        for (int i = 0; i < liczba_znakow; i++) {
            try {
                NewThr[i].join();
            } catch (InterruptedException e) {}
        }

        // Sprawdzenie poprawności Wariantu 1
        obraz_1.compare_histograms();


        // --- WARIANT 2: Interfejs Runnable (Dekompozycja blokowa zbioru znaków) ---
        System.out.println("=== WARIANT 2 (implements Runnable - dekompozycja blokowa) ===");
        System.out.println("Set number of threads:");
        int num_threads = scanner.nextInt();

        // Czyszczenie tablicy hist_parallel przed drugim testem
        obraz_1.clear_hist_parallel();

        Thread[] runnableThreads = new Thread[num_threads];
        int znaki_na_watek = (int) Math.ceil((double) liczba_znakow / num_threads);

        for (int i = 0; i < num_threads; i++) {
            int start_znak = i * znaki_na_watek;
            int end_znak = (i + 1) * znaki_na_watek;
            if (end_znak > liczba_znakow) end_znak = liczba_znakow;

            // Tworzenie zadania Runnable i opakowanie go w obiekt Thread
            WatekRunnable zadanie = new WatekRunnable(i, start_znak, end_znak, obraz_1);
            runnableThreads[i] = new Thread(zadanie);
            runnableThreads[i].start();
        }

        for (int i = 0; i < num_threads; i++) {
            try {
                runnableThreads[i].join();
            } catch (InterruptedException e) {}
        }

        // Sprawdzenie poprawności Wariantu 2
        obraz_1.compare_histograms();



        // --- WARIANT 3: Dekompozycja obrazu (wierszowa cykliczna) ---
        System.out.println("\n=== WARIANT 3 (implements Runnable - dekompozycja obrazu wierszowa) ===");
        System.out.println("Set number of threads for image decomposition:");
        int num_threads_w3 = scanner.nextInt();

        // Czyścimy wspólną tablicę przed startem
        obraz_1.clear_hist_parallel();

        Thread[] threadsW3 = new Thread[num_threads_w3];

        // Tworzenie i startowanie wątków
        for (int i = 0; i < num_threads_w3; i++) {
            WatekRunnableWierszowy zadanie_w3 = new WatekRunnableWierszowy(i, num_threads_w3, obraz_1);
            threadsW3[i] = new Thread(zadanie_w3);
            threadsW3[i].start();
        }

        // Szef (wątek główny) czeka na zakończenie wszystkich wątków
        for (int i = 0; i < num_threads_w3; i++) {
            try {
                threadsW3[i].join();
            } catch (InterruptedException e) {}
        }

        // Drukowanie i sprawdzenie dokonuje Szef PO pracy wątków (zgodnie z instrukcją)
        obraz_1.print_hist_parallel_all();
        obraz_1.compare_histograms();


        // =========================================================================
        // --- ZADANIE 9: Dekompozycja obrazu 2D (Blokowa z dwuwymiarową numeracją)
        // =========================================================================
        System.out.println("\n=== ZADANIE 9 (Dekompozycja 2D Blokowa) ===");
        System.out.println("Set number of threads in X (rows division):");
        int num_th_x = scanner.nextInt();
        System.out.println("Set number of threads in Y (columns division):");
        int num_th_y = scanner.nextInt();

        obraz_1.clear_hist_parallel();
        Thread[] threads2D = new Thread[num_th_x * num_th_y];
        int thread_index = 0;

        // Podwójna pętla - nadawanie dwuwymiarowych numerów id_x oraz id_y
        for (int id_x = 0; id_x < num_th_x; id_x++) {
            for (int id_y = 0; id_y < num_th_y; id_y++) {

                // Wyliczanie kafelka dla danego wątku
                int start_w = id_x * (n / num_th_x);
                int end_w = (id_x == num_th_x - 1) ? n : (id_x + 1) * (n / num_th_x);

                int start_k = id_y * (m / num_th_y);
                int end_k = (id_y == num_th_y - 1) ? m : (id_y + 1) * (m / num_th_y);

                WatekRunnable2D zadanie_2D = new WatekRunnable2D(id_x, id_y, start_w, end_w, start_k, end_k, obraz_1);
                threads2D[thread_index] = new Thread(zadanie_2D);
                threads2D[thread_index].start();
                thread_index++;
            }
        }

        for (int i = 0; i < threads2D.length; i++) {
            try { threads2D[i].join(); } catch (InterruptedException e) {}
        }
        obraz_1.print_hist_parallel_all();
        obraz_1.compare_histograms();





        // =========================================================================
        // --- LAB 7 (5.0): Dekompozycja 2D obrazu na PULI WĄTKÓW (ExecutorService)
        // =========================================================================
        System.out.println("\n=== LAB 7: Dekompozycja 2D obrazu z użyciem puli wątków ===");
        System.out.println("Podaj liczbę wątków w puli (np. 4):");
        int poolThreads = scanner.nextInt();
        System.out.println("Podaj liczbę kafelków w pionie (podział wierszy X, np. 4):");
        int blocksX = scanner.nextInt();
        System.out.println("Podaj liczbę kafelków w poziomie (podział kolumn Y, np. 4):");
        int blocksY = scanner.nextInt();

        obraz_1.clear_hist_parallel();

        // Tworzymy stałą pulę wątków
        ExecutorService executor = Executors.newFixedThreadPool(poolThreads);

        // Tworzymy (blocksX * blocksY) zadań 2D i wrzucamy je do puli
        for (int id_x = 0; id_x < blocksX; id_x++) {
            for (int id_y = 0; id_y < blocksY; id_y++) {
                int start_w = id_x * (n / blocksX);
                int end_w = (id_x == blocksX - 1) ? n : (id_x + 1) * (n / blocksX);

                int start_k = id_y * (m / blocksY);
                int end_k = (id_y == blocksY - 1) ? m : (id_y + 1) * (m / blocksY);

                // Używamy gotowej klasy WatekRunnable2D z Lab 6 jako zadania Runnable!
                Runnable zadanie_2D = new WatekRunnable2D(id_x, id_y, start_w, end_w, start_k, end_k, obraz_1);
                executor.execute(zadanie_2D);
            }
        }

        // Zamykamy przyjmowanie nowych zadań i czekamy aż pula skończy wszystkie kafelki
        executor.shutdown();
        while (!executor.isTerminated()) {}

        obraz_1.print_hist_parallel_all();
        obraz_1.compare_histograms();


    }





}