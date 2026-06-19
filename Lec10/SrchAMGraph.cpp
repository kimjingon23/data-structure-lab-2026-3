#include "SrchAMGraph.h"
#include <iostream>
#include <queue> // BFS 큐 연산을 위한 C++ 표준 라이브러리

using namespace std;

// 생성자: 그래프 생성 시 방문 배열도 함께 초기화
SrchAMGraph::SrchAMGraph() : AdjMatrixGraph() {
    resetVisited();
}

// 방문 배열(visited)을 모두 false(방문 안 함)로 초기화
void SrchAMGraph::resetVisited() {
    for (int i = 0; i < MAX_VTXS; i++) {
        visited[i] = false;
    }
}

// ==========================================
// 1. DFS (깊이 우선 탐색) - 재귀 함수 이용
// ==========================================
void SrchAMGraph::DFS(int v) {
    visited[v] = true;                       // 현재 정점을 방문했다고 표시
    cout << getVertex(v) << " ";             // 방문한 정점의 이름 출력

    // 현재 정점과 연결된 모든 정점들을 하나씩 검사
    for (int w = 0; w < size; w++) {
        // 간선이 존재하고(getEdge != 0), 아직 방문하지 않은 정점(visited == false)이라면
        if (getEdge(v, w) != 0 && visited[w] == false) {
            DFS(w); // 해당 정점으로 깊이 파고들며 재귀 호출
        }
    }
}

// ==========================================
// 2. BFS (너비 우선 탐색) - 큐(Queue) 이용
// ==========================================
void SrchAMGraph::BFS(int v) {
    queue<int> q; // 정점의 인덱스를 저장할 큐 생성

    visited[v] = true; // 시작 정점 방문 표시
    q.push(v);         // 시작 정점을 큐에 삽입

    while (!q.empty()) {
        int current = q.front(); // 큐의 맨 앞 정점을 꺼냄
        q.pop();

        cout << getVertex(current) << " "; // 꺼낸 정점의 이름 출력

        // 꺼낸 정점과 인접한 모든 정점들을 검사
        for (int w = 0; w < size; w++) {
            // 간선이 존재하고, 아직 큐에 들어간 적(방문)이 없는 정점이라면
            if (getEdge(current, w) != 0 && visited[w] == false) {
                visited[w] = true; // 큐에 중복으로 들어가는 것을 막기 위해 미리 방문 표시
                q.push(w);         // 큐에 삽입
            }
        }
    }
}