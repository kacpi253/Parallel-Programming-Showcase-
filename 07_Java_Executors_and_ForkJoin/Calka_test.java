import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;
import java.util.concurrent.ExecutionException;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.Future;

public class Calka_test {

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);

        double a = 0.0;
        double b = Math.PI;

        System.out.println("Podaj dokładność całkowania dx (np. 0.00001):");
        double dx = scanner.nextDouble();

        System.out.println("Podaj liczbę wątków w puli (np. 4):");
        int numThreads = scanner.nextInt();

        System.out.println("Podaj liczbę zadań / podprzedziałów (np. 20):");
        int numTasks = scanner.nextInt();


        // 1. WERSJA SEKWENCYJNA

        System.out.println("\n=== WERSJA SEKWENCYJNA ===");
        long t1 = System.nanoTime();
        Calka_callable calkaSekw = new Calka_callable(a, b, dx);
        double wynikSekw = calkaSekw.compute_integral();
        long t2 = System.nanoTime();

        System.out.println("Wynik sekwencyjny: " + wynikSekw);
        System.out.println("Czas sekwencyjny: " + (t2 - t1) / 1e6 + " ms\n");

        // 2. WERSJA RÓWNOLEGŁA - PULA WĄTKÓW

        System.out.println("=== WERSJA Z PULĄ WĄTKÓW (ExecutorService) ===");
        long t3 = System.nanoTime();

        // Tworzenie puli o stałej liczbie wątków
        ExecutorService executor = Executors.newFixedThreadPool(numThreads);

        // Lista "obietnic" wyników, które zwrócą wątki
        List<Future<Double>> futures = new ArrayList<>();

        // Szerokość jednego podprzedziału (niezależna od dx!)
        double szerokosc = (b - a) / numTasks;

        // PĘTLA 1: Tworzenie zadań i wysyłanie ich do puli (BEZ czekania na wynik)
        for (int i = 0; i < numTasks; i++) {
            double xp = a + i * szerokosc;
            double xk = (i == numTasks - 1) ? b : a + (i + 1) * szerokosc;

            Calka_callable task = new Calka_callable(xp, xk, dx);
            Future<Double> future = executor.submit(task);
            futures.add(future);
        }

        // PĘTLA 2: Odbieranie wyników z obiektów Future i sumowanie
        double wynikParallel = 0.0;
        for (Future<Double> future : futures) {
            try {
                wynikParallel += future.get(); // Blokuje się tylko, jeśli to konkretne zadanie jeszcze trwa
            } catch (InterruptedException | ExecutionException e) {
                e.printStackTrace();
            }
        }

        // zamknięcie puli wątków (inaczej program nigdy się nie zakończy)
        executor.shutdown();

        long t4 = System.nanoTime();

        // 3. PODSUMOWANIE I WERYFIKACJA

        System.out.println("\n=== PODSUMOWANIE ===");
        System.out.println("Wynik dokładny:    2.0");
        System.out.println("Wynik sekwencyjny: " + wynikSekw);
        System.out.println("Wynik równoległy:  " + wynikParallel);
        System.out.println("Różnica (sekw vs równ): " + Math.abs(wynikSekw - wynikParallel));
        System.out.println("Czas równoległy:   " + (t4 - t3) / 1e6 + " ms");
    }
}