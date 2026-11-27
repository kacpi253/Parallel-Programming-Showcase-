public class Calka_runnable implements Runnable {

    private double dx;
    private double xp;
    private double xk;
    private int N;
    private WynikCalki wynikCalki;

    public Calka_runnable(double xp, double xk, double dx, WynikCalki wynikCalki) {
        this.xp = xp;
        this.xk = xk;
        this.N = (int) Math.ceil((xk - xp) / dx);
        this.dx = (xk - xp) / N;
        this.wynikCalki = wynikCalki;
    }

    private double getFunction(double x) {
        return Math.sin(x);
    }

    public double compute_integral() {
        double calka = 0;
        for (int i = 0; i < N; i++) {
            double x1 = xp + i * dx;
            double x2 = x1 + dx;
            calka += ((getFunction(x1) + getFunction(x2)) / 2.) * dx;
        }
        return calka;
    }

    @Override
    public void run() {
        // Wątek liczy lokalnie swoją część (bez blokowania innych wątków)
        double calkaCzastkowa = compute_integral();
        // Na sam koniec bezpiecznie dopisuje wynik do wspólnego obiektu
        wynikCalki.dodaj_calke_czastkowa(calkaCzastkowa);
    }
}