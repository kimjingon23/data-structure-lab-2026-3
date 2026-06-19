#pragma once
#ifndef WGRAPH_H
#define WGRAPH_H

#define MAX_VTXS 256 // 최대 정점 개수
#define INF 9999     // 간선이 없을 때의 가중치 (무한대)

// 가중치 그래프 클래스 선언
class WGraph {
protected:
    int size;                       // 현재 정점의 개수
    char vertices[MAX_VTXS];        // 정점의 이름 배열
    int weight[MAX_VTXS][MAX_VTXS]; // 가중치를 저장하는 인접 행렬

public:
    WGraph();
    ~WGraph();

    void reset();
    bool isEmpty();
    bool isFull();
    char getVertex(int i);
    int getWeight(int i, int j);
    void setWeight(int i, int j, int val);

    void insertVertex(char name);
    void insertEdge(int u, int v, int w); // 가중치 w가 추가된 간선 삽입
    void display();

    // ==========================================
    // 핵심 가중치 그래프 알고리즘 3인방
    // ==========================================
    void Kruskal();        // 최소 비용 신장 트리 (MST) - 크루스칼 알고리즘
    void Prim(int s);      // 최소 비용 신장 트리 (MST) - 프림 알고리즘 (s는 시작 정점)
    void Dijkstra(int s);  // 최단 경로 찾기 - 데익스트라 알고리즘 (s는 시작 정점)
};

#endif // WGRAPH_H