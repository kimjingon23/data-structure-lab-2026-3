#include "Deque.h"
#include <iostream>

using namespace std;

// 생성자: 부모 클래스의 생성자를 자동 호출하여 front, rear를 -1로 초기화
Deque::Deque() : Queue() {}

void Deque::addRear(char val) {
    enqueue(val);
}

char Deque::deleteFront() {
    return dequeue();
}

void Deque::addFront(char val) {
    // 선형 덱에서 앞에 데이터를 추가하려면 front 포인터 위치(앞쪽)에 여유 공간이 있어야 합니다.
    if (front == -1) {
        cout << "Front is Full! (앞쪽에 더 이상 추가할 공간이 없습니다)" << endl;
        return;
    }
    data[front--] = val; // 현재 front 위치에 데이터를 넣고 front를 1 감소 (앞으로 이동)
}

char Deque::deleteRear() {
    if (isEmpty()) {
        cout << "Deque is Empty!" << endl;
        return '\0';
    }
    return data[rear--]; // 현재 rear 위치의 데이터를 반환하고 rear를 1 감소 (앞으로 이동)
}

void Deque::display() {
    cout << "현재 덱 상태: [ ";
    for (int i = front + 1; i <= rear; i++) {
        cout << data[i] << " ";
    }
    cout << "]" << endl;
}