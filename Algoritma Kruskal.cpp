#include <stdio.h>
#include <stdlib.h>

// Struktur untuk merepresentasikan edge
typedef struct {
    int u, v; // Dua simpul yang terhubung oleh edge
} Edge;

// Struktur untuk merepresentasikan Union-Find
typedef struct {
    int *parent;
    int *rank;
    int size;
} UnionFind;

// Fungsi untuk membuat Union-Find
UnionFind *createUnionFind(int n) {
    UnionFind *uf = (UnionFind *)malloc(sizeof(UnionFind));
    uf->parent = (int *)malloc(n * sizeof(int));
    uf->rank = (int *)malloc(n * sizeof(int));
    uf->size = n;

    for (int i = 0; i < n; i++) {
        uf->parent[i] = i;
        uf->rank[i] = 0;
    }
    return uf;
}

// Fungsi untuk menemukan akar dari simpul
int find(UnionFind *uf, int node) {
    if (uf->parent[node] != node) {
        uf->parent[node] = find(uf, uf->parent[node]); // Path compression
    }
    return uf->parent[node];
}

// Fungsi untuk menggabungkan dua komponen
int unionNodes(UnionFind *uf, int u, int v) {
    int rootU = find(uf, u);
    int rootV = find(uf, v);

    if (rootU != rootV) {
        // Union by rank
        if (uf->rank[rootU] > uf->rank[rootV]) {
            uf->parent[rootV] = rootU;
        } else if (uf->rank[rootU] < uf->rank[rootV]) {
            uf->parent[rootU] = rootV;
        } else {
            uf->parent[rootV] = rootU;
            uf->rank[rootU]++;
        }
        return 1; // Union successful
    }
    return 0; // Already in the same set
}

// Fungsi utama untuk algoritma Kruskal
void kruskal(int n, Edge edges[], int edgeCount) {
    UnionFind *uf = createUnionFind(n);
    Edge mst[n - 1]; // Hasil MST
    int mstIndex = 0;

    // Sort edges (tidak perlu sorting untuk graph tidak berbobot)
    // Jika perlu sorting berdasarkan bobot, gunakan qsort di sini.

    // Iterasi semua edge
    for (int i = 0; i < edgeCount; i++) {
        if (unionNodes(uf, edges[i].u, edges[i].v)) {
            mst[mstIndex++] = edges[i];
            if (mstIndex == n - 1) break; // Stop jika MST lengkap
        }
    }

    // Cetak hasil MST
    printf("Minimum Spanning Tree:\n");
    for (int i = 0; i < mstIndex; i++) {
        printf("Edge: %d - %d\n", mst[i].u, mst[i].v);
    }

    // Bersihkan memori
    free(uf->parent);
    free(uf->rank);
    free(uf);
}

int main() {
    // Contoh graph dengan 4 simpul dan 5 edge
    int n = 4; // Jumlah simpul
    Edge edges[] = {
        {0, 1}, {0, 3}, {1, 2}, {1, 3}, {2, 3}
    };
    int edgeCount = sizeof(edges) / sizeof(edges[0]);

    // Jalankan algoritma Kruskal
    kruskal(n, edges, edgeCount);

    return 0;
}

