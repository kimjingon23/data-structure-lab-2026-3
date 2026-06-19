#include "Queue.h"
#include <iostream>

using namespace std;

// 선형 큐는 front와 rear를 -1로 초기화합니다.
Queue::Queue() {
    front = -1;
    rear = -1;
}

bool Queue::isEmpty() {
    return front == rear;
}

bool Queue::isFull() {
    return rear == MAX_SIZE - 1; // rear가 배열의 끝에 도달하면 포화 상태
}

void Queue::enqueue(char val) {
    if (isFull()) {
        cout << "Queue is Full!" << endl;
        return;
    }
    data[++rear] = val; // rear를 1 증가시킨 후 데이터 삽입
}

char Queue::dequeue() {
    if (isEmpty()) {
        cout << "Queue is Empty!" << endl;
        return '\0';
    }
    return data[++front]; // front를 1 증가시킨 후 해당 데이터 반환
}

void Queue::display() {
    cout << "현재 큐 상태: [ ";
    for (int i = front + 1; i <= rear; i++) {
        cout << data[i] << " ";
    }
    cout << "]" << endl;
}