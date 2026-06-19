#pragma once
#ifndef ADJ_LIST_GRAPH_H
#define ADJ_LIST_GRAPH_H

#define MAX_VTXS 256 // 최대 정점 개수 설정

// 인접 리스트의 노드 구조체 정의
struct Node {
    int id;         // 연결된 정점의 인덱스
    Node* link;     // 다음 노드를 가리키는 포인터
    Node(int i, Node* l) : id(i), link(l) {}
};

class AdjListGraph {
protected:
    int size;                   // 현재 정점의 개수
    char vertices[MAX_VTXS];    // 정점의 이름을 저장하는 배열
    Node* adj[MAX_VTXS];        // 각 정점의 인접 리스트 헤드(시작점) 포인터 배열

public:
    AdjListGraph();
    ~AdjListGraph();

    void reset();               // 그래프(연결 리스트) 메모리 해제 및 초기화
    bool isEmpty();
    bool isFull();
    char getVertex(int i);

    void insertVertex(char name);   // 정점 삽입
    void insertEdge(int u, int v);  // 간선 삽입
    void display();                 // 그래프 인접 리스트 출력
};

#endif // ADJ_LIST_GRAPH_H