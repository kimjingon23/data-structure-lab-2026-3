#pragma once
#ifndef SRCH_AM_GRAPH_H
#define SRCH_AM_GRAPH_H

#include "AdjMatrixGraph.h" // 이전에 작성한 인접 행렬 그래프 상속

// 그래프 탐색(DFS, BFS) 기능을 추가한 클래스
class SrchAMGraph : public AdjMatrixGraph {
protected:
    bool visited[MAX_VTXS]; // 각 정점의 방문 여부를 기록하는 배열

public:
    SrchAMGraph();

    void resetVisited();    // 탐색을 시작하기 전 방문 배열을 초기화하는 함수

    void DFS(int v);        // 깊이 우선 탐색 (Depth First Search)
    void BFS(int v);        // 너비 우선 탐색 (Breadth First Search)
};

#endif // SRCH_AM_GRAPH_H