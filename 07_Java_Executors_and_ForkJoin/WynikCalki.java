public class WynikCalki {
    private double wynik = 0.0;

    // Synchronizowana metoda chroni przed wyścigiem (race condition) przy dodawaniu
    public synchronized void dodaj_calke_czastkowa(double calkaCzastkowa) {
        wynik += calkaCzastkowa;
    }

    public double zwroc_wynik_calkowania() {
        return wynik;
    }
}