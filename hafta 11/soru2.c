#include <stdio.h>
#include <limits.h>

#define N 6
#define INF 1000000000

void dijkstra(int graph[N][N], int src, int dist[N], int path[N]) {
    int known[N] = {0};

    for (int i = 0; i < N; i++) {
        dist[i] = INF;
        path[i] = -1;
    }
    dist[src] = 0;

    printf("\n--- Kok Dugum: %c ---\n", 'A' + src);
    for (int step = 0; step < N; step++) {
        int u = -1;
        int min_dist = INF;
        for (int i = 0; i < N; i++) {
            if (!known[i] && dist[i] < min_dist) {
                min_dist = dist[i];
                u = i;
            }
        }
        if (u == -1) {
            break;
        }
        known[u] = 1;

        for (int v = 0; v < N; v++) {
            if (!known[v] && graph[u][v] != INF) {
                if (dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                    path[v] = u;
                }
            }
        }

        printf("Adim %d (Secilen: %c):\n", step + 1, 'A' + u);
        printf("Dugum | Known | Distance | Path\n");
        for (int i = 0; i < N; i++) {
            char p = (path[i] != -1) ? ('A' + path[i]) : '-';
            if (dist[i] == INF) {
                printf("  %c   |   %d   |   INF    |  %c\n", 'A' + i, known[i], p);
            } else {
                printf("  %c   |   %d   |    %2d    |  %c\n", 'A' + i, known[i], dist[i], p);
            }
        }
    }
}

void print_reverse_and_forward_path(int path[N], int src, int dest) {
    int rev[N];
    int cnt = 0;
    int curr = dest;
    while (curr != -1) {
        rev[cnt++] = curr;
        if (curr == src) {
            break;
        }
        curr = path[curr];
    }

    printf("Tersten okuma: ");
    for (int i = 0; i < cnt; i++) {
        printf("%c", 'A' + rev[i]);
        if (i < cnt - 1) {
            printf(" -> ");
        }
    }

    printf(" | Duz rota: ");
    for (int i = cnt - 1; i >= 0; i--) {
        printf("%c", 'A' + rev[i]);
        if (i > 0) {
            printf(" -> ");
        }
    }
    printf("\n");
}

int main() {
    int graph[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            graph[i][j] = (i == j) ? 0 : INF;
        }
    }

    int edges[][3] = {
        {0, 1, 7},
        {0, 2, 5},
        {0, 5, 1},
        {1, 2, 1},
        {1, 3, 1},
        {1, 4, 3},
        {2, 3, 2},
        {2, 4, 1},
        {3, 5, 7},
        {4, 5, 2}
    };
    int num_edges = sizeof(edges) / sizeof(edges[0]);

    for (int i = 0; i < num_edges; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        int w = edges[i][2];
        graph[u][v] = w;
        graph[v][u] = w;
    }

    int dist[N], path[N];
    int user_src;
    printf("Kok dugum secin (0=A, 1=B, 2=C, 3=D, 4=E, 5=F): ");
    if (scanf("%d", &user_src) == 1 && user_src >= 0 && user_src < N) {
        dijkstra(graph, user_src, dist, path);
    }

    dijkstra(graph, 0, dist, path);
    printf("\nA -> B En Dusuk Maliyet: %d\n", dist[1]);
    print_reverse_and_forward_path(path, 0, 1);

    printf("A -> D En Dusuk Maliyet: %d\n", dist[3]);
    print_reverse_and_forward_path(path, 0, 3);

    int best_node = -1;
    int best_total = INF;

    printf("\n--- Merkezi Dugum Analizi ---\n");
    for (int s = 0; s < N; s++) {
        int d[N], p[N];
        dijkstra(graph, s, d, p);
        int total = 0;
        for (int i = 0; i < N; i++) {
            total += d[i];
        }
        printf("Kok %c -> En kisa yol agaci toplam maliyeti: %d\n", 'A' + s, total);
        if (total < best_total) {
            best_total = total;
            best_node = s;
        }
    }

    printf("\nEn merkezi dugum: %c (Toplam maliyet: %d)\n", 'A' + best_node, best_total);

    return 0;
}