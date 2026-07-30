#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_CITIES 10 // Maksimum jumlah kota
#define INF INT_MAX

// Struktur untuk mewakili sebuah edge (jalur antara dua kota)
typedef struct {
    int u, v, weight; // u dan v adalah kota yang terhubung, weight adalah biaya jalur
} Edge;

// Struktur untuk merepresentasikan graf menggunakan adjacency list
typedef struct Node {
    int destination;
    int weight;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} Graph;

// Fungsi untuk membuat graf baru
Graph* createGraph(int n) {
    Graph* graph = (Graph*)malloc(n * sizeof(Graph));
    for (int i = 0; i < n; i++) {
        graph[i].head = NULL;
    }
    return graph;
}

// Fungsi untuk menambah jalur ke graf (graf tidak berarah)
void addEdge(Graph* graph, int u, int v, int weight) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->destination = v;
    newNode->weight = weight;
    newNode->next = graph[u].head;
    graph[u].head = newNode;

    newNode = (Node*)malloc(sizeof(Node));
    newNode->destination = u;
    newNode->weight = weight;
    newNode->next = graph[v].head;
    graph[v].head = newNode;
}

// Fungsi untuk memilih kota dengan jarak terpendek yang belum dikunjungi
int minDistance(int n, int dist[], int visited[]) {
    int min = INF, minIndex = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            minIndex = i;
        }
    }
    return minIndex;
}

// Fungsi Dijkstra untuk menemukan jarak terpendek
void dijkstra(Graph* graph, int n, int start) {
    int dist[n];  // Jarak terpendek dari start ke semua kota
    int visited[n];  // Menandai kota yang sudah dikunjungi
    int prev[n];  // Menyimpan jalur yang diambil

    // Inisialisasi jarak dan status kunjungan
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
        prev[i] = -1;  // Tidak ada jalur yang diambil
    }
    dist[start] = 0;  // Jarak ke kota asal adalah 0

    // Proses Dijkstra
    for (int count = 0; count < n - 1; count++) {
        int u = minDistance(n, dist, visited);  // Pilih kota dengan jarak terpendek
        visited[u] = 1;  // Tandai kota ini sudah dikunjungi

        Node* temp = graph[u].head;
        while (temp != NULL) {
            int v = temp->destination;
            int weight = temp->weight;

            // Jika jarak ke v lebih pendek melalui u, update jarak
            if (!visited[v] && dist[u] != INF && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
            }

            temp = temp->next;
        }
    }

    // Menampilkan hasil
    printf("Jarak terpendek dari kota %d:\n", start + 1);
    for (int i = 0; i < n; i++) {
        if (dist[i] == INF) {
            printf("Kota %d tidak dapat dijangkau\n", i + 1);
        } else {
            printf("Dari Kota %d ke Kota %d: Jarak = %d\n", start + 1, i + 1, dist[i]);
            printf("Jalur: ");
            int j = i;
            while (prev[j] != -1) {
                printf("%d <- ", j + 1);
                j = prev[j];
            }
            printf("%d\n", start + 1);  // Menampilkan kota asal
        }
    }
}

// Fungsi untuk membandingkan dua edge berdasarkan bobotnya (untuk sorting)
int compareEdges(const void *a, const void *b) {
    return ((Edge *)a)->weight - ((Edge *)b)->weight;
}

// Fungsi untuk menemukan root dari suatu simpul menggunakan teknik path compression
int find(int parent[], int i) {
    if (parent[i] == i)
        return i;
    return parent[i] = find(parent, parent[i]);
}

// Fungsi untuk menggabungkan dua set (union by rank)
void unionSets(int parent[], int rank[], int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);

    if (rootX != rootY) {
        // Gabungkan dua set berdasarkan rank
        if (rank[rootX] < rank[rootY])
            parent[rootX] = rootY;
        else if (rank[rootX] > rank[rootY])
            parent[rootY] = rootX;
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

// Fungsi utama untuk menerapkan algoritma Kruskal
void kruskal(Edge edges[], int numEdges, int numVertices) {
    int parent[numVertices];
    int rank[numVertices];
    int connectedComponents = numVertices;  // Hitung jumlah komponen terhubung

    // Inisialisasi parent dan rank
    for (int i = 0; i < numVertices; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    // Urutkan semua edges (jalur antar kota) berdasarkan bobot (biaya)
    qsort(edges, numEdges, sizeof(Edge), compareEdges);

    int mstWeight = 0;
    printf("\nRencana perjalanan antar kota dengan biaya minimal:\n");

    // Iterasi melalui semua edges, pilih yang tidak membentuk siklus
    for (int i = 0; i < numEdges && connectedComponents > 1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        // Jika u dan v belum terhubung, tambahkan edge ke MST
        if (find(parent, u) != find(parent, v)) {
            printf("Jalur yang dipilih: Kota %d - Kota %d dengan biaya %d\n", u + 1, v + 1, edges[i].weight);
            mstWeight += edges[i].weight;
            unionSets(parent, rank, u, v);  // Gabungkan kedua kota
            connectedComponents--;
        }
    }

    // Jika graf tidak sepenuhnya terhubung, berikan peringatan
    if (connectedComponents > 1) {
        printf("\nPeringatan: Graf tidak sepenuhnya terhubung. MST hanya mencakup sebagian graf.\n");
    }

    // Menampilkan total biaya perjalanan yang dipilih
    printf("\nTotal biaya perjalanan yang dipilih (MST): %d\n", mstWeight);
}

// Fungsi untuk melakukan DFS
void DFS(int city, int graph[MAX_CITIES][MAX_CITIES], bool visited[MAX_CITIES], int cityCount) {
    visited[city] = true;
    printf("Mengunjungi kota: %d\n", city + 1); // Tampilkan kota dengan indeks mulai dari 1

    // Kunjungi semua kota yang terhubung dan belum dikunjungi
    for (int i = 0; i < cityCount; i++) {
        if (graph[city][i] == 1 && !visited[i]) { // Jika ada jalur dan kota belum dikunjungi
            DFS(i, graph, visited, cityCount);
        }
    }
}

int main() {
    int cityCount, numEdges;

    // Input jumlah kota dengan validasi
    do {
        printf("Masukkan jumlah kota (1 hingga %d): ", MAX_CITIES);
        scanf("%d", &cityCount);
        if (cityCount < 1 || cityCount > MAX_CITIES) {
            printf("Jumlah kota tidak valid. Harus antara 1 dan %d.\n", MAX_CITIES);
        }
    } while (cityCount < 1 || cityCount > MAX_CITIES);

    // Input koneksi antar kota (jalur tanpa arah)
    int graph[MAX_CITIES][MAX_CITIES] = {0};
    bool visited[MAX_CITIES] = {false};
    printf("Masukkan koneksi antar kota (0 berarti tidak terhubung, 1 berarti terhubung):\n");
    for (int i = 0; i < cityCount; i++) {
        for (int j = i + 1; j < cityCount; j++) {
            int connection;
            do {
                printf("Apakah ada jalur antara kota %d dan kota %d? (0/1): ", i + 1, j + 1);
                scanf("%d", &connection);
                if (connection != 0 && connection != 1) {
                    printf("Input tidak valid. Masukkan 0 atau 1.\n");
                } else {
                    graph[i][j] = connection;
                    graph[j][i] = connection; // Karena graph ini tidak berarah
                    break;
                }
            } while (1);
        }
    }

    // Memilih kota awal untuk DFS
    int startCity;
    do {
        printf("Masukkan kota awal perjalanan DFS (1 hingga %d): ", cityCount);
        scanf("%d", &startCity);
        if (startCity < 1 || startCity > cityCount) {
            printf("Kota awal tidak valid. Harus antara 1 dan %d.\n", cityCount);
        }
    } while (startCity < 1 || startCity > cityCount);

    // Memulai perjalanan DFS dari kota yang dipilih
    printf("\nRencana perjalanan DFS mulai dari kota %d:\n", startCity);
    DFS(startCity - 1, graph, visited, cityCount);

    // Periksa apakah ada kota yang tidak terhubung
    bool allVisited = true;
    for (int i = 0; i < cityCount; i++) {
        if (!visited[i]) {
            allVisited = false;
            printf("Peringatan: Kota %d tidak dapat dikunjungi karena tidak terhubung.\n", i + 1);
        }
    }

    if (allVisited) {
        printf("\nSemua kota berhasil dikunjungi.\n");
    } else {
        printf("\nTidak semua kota dapat dikunjungi karena graf tidak sepenuhnya terhubung.\n");
    }

    // Input jumlah jalur antar kota dan validasi
    do {
        printf("Masukkan jumlah jalur antar kota (>= 1): ");
        scanf("%d", &numEdges);
        if (numEdges < 1) {
            printf("Jumlah jalur harus minimal 1!\n");
        }
    } while (numEdges < 1);

    // Alokasi dinamis untuk array edges
    Edge* edges = (Edge*)malloc(numEdges * sizeof(Edge));
    if (!edges) {
        printf("Gagal mengalokasikan memori untuk jalur antar kota.\n");
        return -1;
    }

    // Input data jalur antar kota
    printf("Masukkan jalur antar kota (a, b, biaya):\n");
    for (int i = 0; i < numEdges; i++) {
        int u, v, weight;

        do {
            printf("Jalur %d (Kota a, Kota b, biaya): ", i + 1);
            scanf("%d %d %d", &u, &v, &weight);

            // Validasi input
            if (u < 1 || u > cityCount || v < 1 || v > cityCount || weight <= 0) {
                printf("Input tidak valid! Kota harus antara 1 - %d, dan biaya harus positif.\n", cityCount);
            } else {
                edges[i].u = u - 1;  // Konversi ke indeks mulai dari 0
                edges[i].v = v - 1;  // Konversi ke indeks mulai dari 0
                edges[i].weight = weight;
                break;
            }
        } while (1);
    }

    // Terapkan algoritma Kruskal untuk mencari MST
    kruskal(edges, numEdges, cityCount);

    // Bebaskan memori yang dialokasikan
    free(edges);

    return 0;
}

