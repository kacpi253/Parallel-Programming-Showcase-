import java.util.Arrays;
import java.util.Random;
import java.util.concurrent.ForkJoinPool;

public class ForkJoinTest {

    public static void main(String[] args) {
        int size = 20; // Możesz najpierw przetestować na 20 elementach i wypisać tablicę
        int[] tab = new int[size];
        Random random = new Random();

        for (int i = 0; i < size; i++) {
            tab[i] = random.nextInt(1_000_000);
        }

        // Kopia do weryfikacji sekwencyjnym Arrays.sort
        int[] expected = Arrays.copyOf(tab, tab.length);
        Arrays.sort(expected);

        // Uruchomienie sortowania w puli ForkJoinPool
        ForkJoinPool pool = new ForkJoinPool();
        DivideTask mainTask = new DivideTask(tab);

        long t1 = System.nanoTime();
        int[] sorted = pool.invoke(mainTask); // Startuje zadanie główne i czeka na wynik
        long t2 = System.nanoTime();

        pool.shutdown();

        System.out.println("Rozmiar tablicy: " + size);
        System.out.println("Czas ForkJoinPool: " + (t2 - t1) / 1e6 + " ms");
        System.out.println("Czy posortowano poprawnie? " + Arrays.equals(sorted, expected));

        // Jeśli tablica jest mała, wypisz dla podglądu
        if (size <= 30) {
            System.out.println("Przed: " + Arrays.toString(tab));
            System.out.println("Po:    " + Arrays.toString(sorted));
        }
    }
}