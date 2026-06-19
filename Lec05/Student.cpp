#include "Student.h"

// 생성자 구현: set 함수를 호출하여 멤버 변수 초기화
Student::Student(int i, const char* n, const char* d) {
    set(i, n, d); //
}

// 멤버 변수 설정 함수 구현
void Student::set(int i, const char* n, const char* d) {
    id = i;            // 학번 저장
    strcpy(name, n);   // 이름 문자열 복사
    strcpy(dept, d);   // 학과 문자열 복사
}

// 학생 정보 출력 함수 구현
void Student::display() {
    printf(" 학번: %-15d 성명:%-10s 학과: %-20s\n", id, name, dept); //
}