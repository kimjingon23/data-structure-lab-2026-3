#pragma once
#ifndef DEQUE_H
#define DEQUE_H

#include "Queue.h"

// Queue를 상속받아 양방향 입출력 기능을 추가한 Deque 클래스
class Deque : public Queue {
public:
    Deque();

    // 후단 삽입/전단 삭제는 부모 클래스인 큐의 기능을 그대로 사용
    void addRear(char val);
    char deleteFront();

    // 덱 전용 추가 기능: 전단 삽입, 후단 삭제
    void addFront(char val);
    char deleteRear();

    void display();
};

#endif // DEQUE_H