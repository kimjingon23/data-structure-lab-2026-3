#pragma once
#ifndef STUDENT_H
#define STUDENT_H

#include <cstdio>
#include <cstring>

#define MAX_STRING 40 // 문자열의 최대 크기 정의

// 학생 정보를 관리하는 클래스
class Student {
private:
    int id;                 // 학번
    char name[MAX_STRING];  // 이름
    char dept[MAX_STRING];  // 소속 학과

public:
    // 디폴트 매개변수가 지정된 생성자 원형 선언
    Student(int i = 0, const char* n = "", const char* d = "");

    // 멤버 변수 설정 함수 원형 선언
    void set(int i, const char* n, const char* d);

    // 학생 정보를 화면에 포맷팅하여 출력하는 함수 원형 선언
    void display();
};

#endif // STUDENT_H