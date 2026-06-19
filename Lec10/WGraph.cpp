#include "WGraph.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

// 기본 그래프 기능 구현
WGraph::WGraph() { reset(); }
WGraph::~WGraph() {}

void WGraph::reset() {
    size = 0;
    for (int i = 0; i < MAX_VTXS; i++) {
        for (int j = 0; j < MAX_VTXS; j++) {
            if (i == j) weight[i][j] = 0;   // 자기 자신으로의 가중치는 0
            else weight[i][j] = INF;        // 연결되지 않은 간선은 INF(9999)로 초기화
        }
    }
}

bool WGraph::isEmpty() { return size == 0; }
bool WGraph::isFull() { return size >= MAX_VTXS; }
char WGraph::getVertex(int i) { return vertices[i]; }
int WGraph::getWeight(int i, int j) { return weight[i][j]; }
void WGraph::setWeight(int i, int j, int val) { weight[i][j] = val; }

void WGraph::insertVertex(char name) {
    if (!isFull()) vertices[size++] = name;
}

void WGraph::insertEdge(int u, int v, int w) {
    setWeight(u, v, w);
    setWeight(v, u, w); // 무방향 그래프 기준
}

void WGraph::display() {
    cout << "=== 가중치 그래프 인접 행렬 ===\n   ";
    for (int i = 0; i < size; i++) cout << getVertex(i) << "   ";
    cout << "\n";
    for (int i = 0; i < size; i++) {
        cout << getVertex(i) << " ";
        for (int j = 0; j < size; j++) {
            if (weight[i][j] == INF) cout << "INF ";
            else cout << weight[i][j] << "   ";
        }
        cout << "\n";
    }
    cout << "\n";
}


// ==========================================
// 1. Kruskal (크루스칼 알고리즘) 구현
// ==========================================
struct Edge {
    int u, v, weight;
};

// 간선을 가중치 오름차순으로 정렬하기 위한 비교 함수
bool compareEdges(const Edge& a, const Edge& b) {
    return a.weight < b.weight;
}

// Union-Find (서로소 집합) 자료구조용 전역 배열 및 함수
int parent_node[MAX_VTXS];
void set_init(int n) { for (int i = 0; i < n; i++) parent_node[i] = -1; }
int set_find(int curr) {
    if (parent_node[curr] == -1) return curr;
    while (parent_node[curr] != -1) curr = parent_node[curr];
    return curr;
}
void set_union(int a, int b) {
    int root1 = set_find(a);
    int root2 = set_find(b);
    if (root1 != root2) parent_node[root1] = root2;
}

void WGraph::Kruskal() {
    cout << "--- [Kruskal's Algorithm (최소 신장 트리)] ---\n";
    vector<Edge> edges;
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            if (weight[i][j] != INF) {
                edges.push_back({ i, j, weight[i][j] });
            }
        }
    }

    // 가중치를 기준으로 간선 정렬
    sort(edges.begin(), edges.end(), compareEdges);
    set_init(size);

    int edge_accepted = 0;
    for (size_t i = 0; i < edges.size() && edge_accepted < size - 1; i++) {
        int uset = set_find(edges[i].u);
        int vset = set_find(edges[i].v);

        // 사이클이 발생하지 않는 경우에만 간선 선택
        if (uset != vset) {
            cout << "간선 선택: (" << getVertex(edges[i].u) << ", " << getVertex(edges[i].v)
                << ") - 가중치: " << edges[i].weight << "\n";
            set_union(uset, vset);
            edge_accepted++;
        }
    }
    cout << "\n";
}


// ==========================================
// 2. Prim (프림 알고리즘) 구현
// ==========================================
void WGraph::Prim(int s) {
    cout << "--- [Prim's Algorithm (최소 신장 트리, 시작: " << getVertex(s) << ")] ---\n";
    bool selected[MAX_VTXS] = { false };
    int dist[MAX_VTXS];

    for (int i = 0; i < size; i++) dist[i] = INF;
    dist[s] = 0;

    for (int i = 0; i < size; i++) {
        int min_dist = INF;
        int u = -1;

        // 아직 선택되지 않은 정점 중 가장 거리가 가까운 정점 탐색
        for (int v = 0; v < size; v++) {
            if (!selected[v] && dist[v] < min_dist) {
                min_dist = dist[v];
                u = v;
            }
        }

        if (u == -1) break; // 더 이상 연결된 정점이 없음

        selected[u] = true;
        if (min_dist != 0) {
            cout << "정점 추가: " << getVertex(u) << " (가중치: " << min_dist << ")\n";
        }

        // 새롭게 편입된 정점 u를 기준으로 인접한 정점들의 거리 갱신
        for (int v = 0; v < size; v++) {
            if (weight[u][v] != INF) {
                if (!selected[v] && weight[u][v] < dist[v]) {
                    dist[v] = weight[u][v];
                }
            }
        }
    }
    cout << "\n";
}


// ==========================================
// 3. Dijkstra (데익스트라 알고리즘) 구현
// ==========================================
void WGraph::Dijkstra(int s) {
    cout << "--- [Dijkstra's Algorithm (최단 경로, 시작: " << getVertex(s) << ")] ---\n";
    bool found[MAX_VTXS] = { false };
    int dist[MAX_VTXS];

    // 시작 정점 s를 기준으로 초기 거리 설정
    for (int i = 0; i < size; i++) dist[i] = weight[s][i];
    dist[s] = 0;
    found[s] = true;

    for (int i = 0; i < size - 1; i++) {
        int min_dist = INF;
        int u = -1;

        // 아직 방문하지 않은 정점 중 가장 거리가 짧은 정점 선택
        for (int v = 0; v < size; v++) {
            if (!found[v] && dist[v] < min_dist) {
                min_dist = dist[v];
                u = v;
            }
        }

        if (u == -1) break;
        found[u] = true;

        // 선택된 정점 u를 거쳐서 가는 것이 더 빠를 경우 거리 갱신
        for (int v = 0; v < size; v++) {
            if (!found[v] && weight[u][v] != INF) {
                if (dist[u] + weight[u][v] < dist[v]) {
                    dist[v] = dist[u] + weight[u][v];
                }
            }
        }
    }

    // 결과 출력
    for (int i = 0; i < size; i++) {
        cout << getVertex(s) << " -> " << getVertex(i) << " 최단 거리: ";
        if (dist[i] == INF) cout << "도달 불가(INF)\n";
        else cout << dist[i] << "\n";
    }
    cout << "\n";
}