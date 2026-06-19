#include "AdjListGraph.h"
#include <iostream>

using namespace std;

AdjListGraph::AdjListGraph() {
    size = 0;
    for (int i = 0; i < MAX_VTXS; i++) {
        adj[i] = nullptr; // 포인터 배열 초기화
    }
}

AdjListGraph::~AdjListGraph() {
    reset(); // 소멸 시 동적 할당된 메모리 모두 해제
}

void AdjListGraph::reset() {
    for (int i = 0; i < size; i++) {
        Node* n = adj[i];
        while (n != nullptr) {
            Node* temp = n;
            n = n->link;
            delete temp; // 연결 리스트 노드 메모리 반환
        }
        adj[i] = nullptr;
    }
    size = 0;
}

bool AdjListGraph::isEmpty() { return size == 0; }
bool AdjListGraph::isFull() { return size >= MAX_VTXS; }
char AdjListGraph::getVertex(int i) { return vertices[i]; }

void AdjListGraph::insertVertex(char name) {
    if (!isFull()) {
        vertices[size] = name;
        adj[size] = nullptr; // 새로운 정점의 인접 리스트 헤드를 null로 초기화
        size++;
    }
    else {
        cout << "오류: 그래프 정점이 가득 찼습니다." << endl;
    }
}

void AdjListGraph::insertEdge(int u, int v) {
    // 무방향 그래프이므로 양쪽 리스트 모두에 새로운 노드를 삽입
    // 맨 앞에 삽입하는 방식 (시간 복잡도 O(1))
    adj[u] = new Node(v, adj[u]);
    adj[v] = new Node(u, adj[v]);
}

void AdjListGraph::display() {
    cout << "=== 인접 리스트 그래프 ===" << endl;
    for (int i = 0; i < size; i++) {
        cout << vertices[i] << " 정점과 연결된 정점들: ";
        Node* n = adj[i];
        while (n != nullptr) {
            cout << vertices[n->id] << " ";
            n = n->link;
        }
        cout << endl;
    }
}