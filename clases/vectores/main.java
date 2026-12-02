import java.util.*;

public class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int[] lista = new int[n];
        for (int i = 0; i < n; i++) {
            lista[i] = sc.nextInt();
        }

        System.out.println("n: " + n + " -> Lista: " + Arrays.toString(lista));
    }
}