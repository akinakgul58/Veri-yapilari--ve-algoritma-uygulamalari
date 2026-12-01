#include <stdio.h>
#include <limits.h>

#define V 6

int enKucukMesafe(int mesafe[], int kesinlesen[]) {
    int min = INT_MAX, min_indis = -1;

    for (int i = 0; i < V; i++) {
        if (!kesinlesen[i] && mesafe[i] < min) {
            min = mesafe[i];
            min_indis = i;
        }
    }

    return min_indis;
}

void dijkstra(int graf[V][V], int baslangic) {
    int mesafe[V];
    int kesinlesen[V];

    for (int i = 0; i < V; i++) {
        mesafe[i] = INT_MAX;
        kesinlesen[i] = 0;
    }
    mesafe[baslangic] = 0;

    for (int sayac = 0; sayac < V - 1; sayac++) {
        int u = enKucukMesafe(mesafe, kesinlesen);
        if (u == -1) {
            break;
        }
        kesinlesen[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!kesinlesen[v] && graf[u][v] != 0 && mesafe[u] != INT_MAX
                && mesafe[u] + graf[u][v] < mesafe[v]) {
                mesafe[v] = mesafe[u] + graf[u][v];
            }
        }
    }

    printf("Dugum \t En Kisa Maliyet (A'dan)\n");
    char isimler[V] = {'A', 'B', 'C', 'D', 'E', 'Z'};
    for (int i = 0; i < V; i++) {
        printf("%c \t %d\n", isimler[i], mesafe[i]);
    }
}

int main() {
    int graf[V][V] = {
        {0, 4, 2, 0, 0, 0},
        {4, 0, 1, 5, 0, 0},
        {2, 1, 0, 8, 10, 0},
        {0, 5, 8, 0, 2, 6},
        {0, 0, 10, 2, 0, 3},
        {0, 0, 0, 6, 3, 0}
    };

    dijkstra(graf, 0);
    return 0;
}