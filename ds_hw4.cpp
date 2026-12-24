#include <iostream>
using namespace std;

const int MAX_N = 500;
const int INF = 1000000000;

// 各點座標互異，因此 0 可以代表兩點之間沒有道路。
int graph[MAX_N][MAX_N] = {};

int select_min(const int cost[], const bool visited[], int N) {
    int min_index = -1;
    int min_cost = INF;
    for (int i = 0; i < N; i++) {
        if (!visited[i] && cost[i] < min_cost) {
            min_cost = cost[i];
            min_index = i;
        }
    }
    return min_index;
}

int prim_algorithm(int N, int s) {
    int total_cost = 0;
    int cost[MAX_N];
    bool visited[MAX_N] = {};
    for (int i = 0; i < N; i++) {
        cost[i] = INF;
    }
    cost[s] = 0;

    for (int i = 0; i < N; i++) {
        int u = select_min(cost, visited, N);
        if (u == -1) return -1;
        visited[u] = true;
        total_cost += cost[u];

        // Prim 只比較把下一個點接到樹上的單條邊長。
        for (int v = 0; v < N; v++) {
            int w = graph[u][v];
            if (!visited[v] && w > 0 && w < cost[v]) {
                cost[v] = w;
            }
        }
    }
    return total_cost;
}

int dijkstra_algorithm(int N, int s, int t) {
    int dist[MAX_N];
    bool visited[MAX_N] = {};
    for (int i = 0; i < N; i++) {
        dist[i] = INF;
    }
    dist[s] = 0;

    for (int i = 0; i < N; i++) {
        int u = select_min(dist, visited, N);
        if (u == -1) return -1;
        if (u == t) return dist[t];
        visited[u] = true;

        // Dijkstra 比較從起點經過 u 到 v 的累積距離。
        for (int v = 0; v < N; v++) {
            int w = graph[u][v];
            if (!visited[v] && w > 0 && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
    return dist[t];
}

int main() {
    int N, R;
    cin >> N >> R;
    int arr[MAX_N][2];
    for (int i = 0; i < N; i++) {
        cin >> arr[i][0] >> arr[i][1];
    }
    int s, t;
    cin >> s >> t;

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            int dx = arr[i][0] - arr[j][0];
            int dy = arr[i][1] - arr[j][1];
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;
            int d = dx + dy;
            if (d <= R) {
                graph[i][j] = graph[j][i] = d;
            }
        }
    }

    cout << dijkstra_algorithm(N, s, t) << '\n';
    cout << prim_algorithm(N, s) << '\n';
    return 0;
}
