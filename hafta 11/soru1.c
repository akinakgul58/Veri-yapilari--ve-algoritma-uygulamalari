#include <stdio.h>
#include <stdbool.h>

#define N 6

int main() {
    int adj[N][N] = {0};
    int edges[][2] = {
        {1, 2}, {1, 4}, {2, 3}, {3, 4}, {3, 6}, {4, 5}, {5, 6}
    };
    int num_edges = sizeof(edges) / sizeof(edges[0]);

    for (int i = 0; i < num_edges; i++) {
        int u = edges[i][0] - 1;
        int v = edges[i][1] - 1;
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    printf("Komsuluk Matrisi:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", adj[i][j]);
        }
        printf("\n");
    }

    int deg[N] = {0};
    int max_deg = 0;
    int sum_deg = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            deg[i] += adj[i][j];
        }
        sum_deg += deg[i];
        if (deg[i] > max_deg) {
            max_deg = deg[i];
        }
        printf("Dugum %d derecesi: %d\n", i + 1, deg[i]);
    }

    printf("Graf derecesi (maksimum derece): %d\n", max_deg);
    printf("Dereceler toplami: %d\n", sum_deg);

    int color[N];
    for (int i = 0; i < N; i++) {
        color[i] = -1;
    }

    int queue[N];
    int front = 0, rear = 0;
    bool is_bipartite = true;

    color[0] = 0;
    queue[rear++] = 0;

    while (front < rear && is_bipartite) {
        int u = queue[front++];
        for (int v = 0; v < N; v++) {
            if (adj[u][v]) {
                if (color[v] == -1) {
                    color[v] = 1 - color[u];
                    queue[rear++] = v;
                } else if (color[v] == color[u]) {
                    is_bipartite = false;
                    break;
                }
            }
        }
    }

    printf("Dugum renkleri (0: Mavi/Cift, 1: Diger/Tek):\n");
    for (int i = 0; i < N; i++) {
        printf("Dugum %d -> Renk %d\n", i + 1, color[i]);
    }

    if (is_bipartite) {
        printf("Graf Bipartite (Iki Parcali) dir.\n");
    } else {
        printf("Graf Bipartite (Iki Parcali) degildir.\n");
    }

    return 0;
}