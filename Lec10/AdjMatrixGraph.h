#pragma once
#ifndef ADJ_MATRIX_GRAPH_H
#define ADJ_MATRIX_GRAPH_H

#define MAX_VTXS 256 // 최대 정점 개수 설정

class AdjMatrixGraph {
protected:
    int size;                       // 현재 그래프의 정점 개수
    char vertices[MAX_VTXS];        // 정점의 이름(문자)을 저장하는 배열
    int adj[MAX_VTXS][MAX_VTXS];    // 인접 행렬을 위한 2차원 배열

public:
    AdjMatrixGraph();
    ~AdjMatrixGraph();

    void reset();                   // 그래프 초기화
    bool isEmpty();
    bool isFull();
    char getVertex(int i);          // 인덱스에 해당하는 정점의 이름 반환
    int getEdge(int i, int j);      // 간선 정보 반환
    void setEdge(int i, int j, int val);

    void insertVertex(char name);   // 정점 삽입
    void insertEdge(int u, int v);  // 간선 삽입
    void display();                 // 그래프 인접 행렬 출력
};

#endif // ADJ_MATRIX_GRAPH_H