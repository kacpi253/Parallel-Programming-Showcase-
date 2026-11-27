import java.util.Locale;
import java.util.Scanner;

public class Calka_runnable_test {

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        scanner.useLocale(Locale.US); // Pozwala wpisywać z kropką (np. 0.000001)

        double a = 0.0;
        double b = Math.PI;

        System.out.println("Podaj dokładność całkowania dx (np. 0.000001):");
        double dx = scanner.nextDouble();

        System.out.println("Podaj liczbę wątków (np. 4):");
        int numThreads = scanner.nextInt();

        WynikCalki wspolnyWynik = new WynikCalki();

        // Jawne tablice obiektów Runnable i Thread (zgodnie z instrukcją)
        Calka_runnable[] zadania = new Calka_runnable[numThreads];
        Thread[] watki = new Thread[numThreads];

        double szerokosc = (b - a) / numThreads;

        long t1 = System.nanoTime();

        // 1. Jawne tworzenie obiektów Calka_runnable i wątków Thread
        for (int i = 0; i < numThreads; i++) {
            double xp = a + i * szerokosc;
            double xk = (i == numThreads - 1) ? b : a + (i + 1) * szerokosc;

            zadania[i] = new Calka_runnable(xp, xk, dx, wspolnyWynik);
            watki[i] = new Thread(zadania[i]);
            watki[i].start();
        }

        // 2. Oczekiwanie na zakończenie wszystkich wątków
        for (int i = 0; i < numThreads; i++) {
            try {
                watki[i].join();
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }

        long t2 = System.nanoTime();

        System.out.println("\n=== WYNIK (Calka_runnable + jawne Thread) ===");
        System.out.println("Wynik dokładny: 2.0");
        System.out.println("Wynik obliczony: " + wspolnyWynik.zwroc_wynik_calkowania());
        System.out.println("Czas wykonania:  " + (t2 - t1) / 1e6 + " ms");
    }
}