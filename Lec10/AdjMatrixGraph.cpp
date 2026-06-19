#include "AdjMatrixGraph.h"
#include <iostream>

using namespace std;

AdjMatrixGraph::AdjMatrixGraph() {
    reset();
}

AdjMatrixGraph::~AdjMatrixGraph() {}

void AdjMatrixGraph::reset() {
    size = 0;
    // 인접 행렬의 모든 값을 0으로 초기화
    for (int i = 0; i < MAX_VTXS; i++) {
        for (int j = 0; j < MAX_VTXS; j++) {
            adj[i][j] = 0;
        }
    }
}

bool AdjMatrixGraph::isEmpty() { return size == 0; }
bool AdjMatrixGraph::isFull() { return size >= MAX_VTXS; }
char AdjMatrixGraph::getVertex(int i) { return vertices[i]; }
int AdjMatrixGraph::getEdge(int i, int j) { return adj[i][j]; }
void AdjMatrixGraph::setEdge(int i, int j, int val) { adj[i][j] = val; }

void AdjMatrixGraph::insertVertex(char name) {
    if (!isFull()) {
        vertices[size++] = name;
    }
    else {
        cout << "오류: 그래프 정점이 가득 찼습니다." << endl;
    }
}

void AdjMatrixGraph::insertEdge(int u, int v) {
    // 무방향 그래프이므로 (u, v)와 (v, u) 양방향 모두 1로 설정
    setEdge(u, v, 1);
    setEdge(v, u, 1);
}

void AdjMatrixGraph::display() {
    cout << "=== 인접 행렬 그래프 ===" << endl;
    cout << "   ";
    for (int i = 0; i < size; i++) cout << vertices[i] << " ";
    cout << endl;

    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "  ";
        for (int j = 0; j < size; j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }
}