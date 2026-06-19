#ifndef QUEUE_H
#define QUEUE_H

#define MAX_SIZE 100 // 큐의 최대 크기

// 선형 큐 클래스 선언
class Queue {
protected:
    int front; // 첫 번째 요소의 앞을 가리키는 변수
    int rear;  // 마지막 요소를 가리키는 변수
    char data[MAX_SIZE];

public:
    Queue();

    bool isEmpty();
    bool isFull();

    void enqueue(char val); // 큐의 맨 뒤에 요소 추가
    char dequeue();         // 큐의 맨 앞 요소를 삭제하고 반환

    void display();
};

#endif // QUEUE_H