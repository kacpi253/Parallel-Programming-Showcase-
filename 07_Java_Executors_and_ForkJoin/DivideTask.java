import java.util.Arrays;
import java.util.concurrent.RecursiveTask;

public class DivideTask extends RecursiveTask<int[]> {

  int[] arrayToDivide;

  public DivideTask(int[] arrayToDivide) {
    this.arrayToDivide = arrayToDivide;
  }

  @Override
  protected int[] compute() {
    // 1. WARUNEK STOPU REKURENCJI (bez tego będzie StackOverflowError!)
    if (arrayToDivide.length <= 1) {
      return arrayToDivide;
    }

    // 2. Podział tablicy na dwie połowy
    int mid = arrayToDivide.length / 2;
    int[] leftPart = Arrays.copyOfRange(arrayToDivide, 0, mid);
    int[] rightPart = Arrays.copyOfRange(arrayToDivide, mid, arrayToDivide.length);

    DivideTask task1 = new DivideTask(leftPart);
    DivideTask task2 = new DivideTask(rightPart);

    // 3. Zlecenie podzadań do wykonania w puli ForkJoinPool
    task1.fork();
    task2.fork();

    // 4. Oczekiwanie na posortowane połówki
    int[] tab1 = task1.join();
    int[] tab2 = task2.join();

    // 5. Scalenie obu posortowanych połówek w jedną tablicę wynikową
    int[] wynik = new int[arrayToDivide.length];
    scal_tab(tab1, tab2, wynik);

    return wynik;
  }

  private void scal_tab(int[] tab1, int[] tab2, int[] scal_tab) {
    int i = 0, j = 0, k = 0;

    while ((i < tab1.length) && (j < tab2.length)) {
      if (tab1[i] < tab2[j]) {
        scal_tab[k] = tab1[i++];
      } else {
        scal_tab[k] = tab2[j++];
      }
      k++;
    }

    if (i == tab1.length) {
      for (int a = j; a < tab2.length; a++) {
        scal_tab[k++] = tab2[a];
      }
    } else {
      for (int a = i; a < tab1.length; a++) {
        scal_tab[k++] = tab1[a];
      }
    }
  }
}