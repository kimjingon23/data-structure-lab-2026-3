#include <iostream>
#include <ctime>

using namespace std;

// ==========================================
// 1. 1부터 n까지의 합
// ==========================================
// 반복문 사용: 시간 복잡도 O(n)
long long sum_of_n(long long n) {
    long long the_sum = 0;
    for (long long i = 1; i <= n; i++) {
        the_sum += i;
    }
    return the_sum;
}

// 공식 사용: 시간 복잡도 O(1)
long long sum_of_n_3(long long n) {
    return (n * (n + 1)) / 2;
}

// ==========================================
// 2. 팩토리얼 (Factorial)
// ==========================================
// 순환문(재귀) 사용
long long factorial_recur(int n) {
    if (n == 1) return 1;
    else return n * factorial_recur(n - 1);
}

// 반복문 사용
long long factorial_iter(int n) {
    long long result = 1;
    for (int k = n; k > 0; k--) {
        result *= k;
    }
    return result;
}

// ==========================================
// 3. 거듭제곱 (Power)
// ==========================================
// 반복문 사용
double power_iter(double x, int n) {
    double result = 1.0;
    for (int i = 0; i < n; i++) {
        result *= x;
    }
    return result;
}

// 순환문(재귀) 사용: 시간 복잡도 O(log n)
double power_recur(double x, int n) {
    if (n == 0) return 1;
    else if (n % 2 == 0) return power_recur(x * x, n / 2);
    else return x * power_recur(x * x, (n - 1) / 2);
}

// ==========================================
// 4. 피보나치 수열 (Fibonacci)
// ==========================================
// 순환문(재귀) 사용: 시간 복잡도 O(2^n)
long long fib_recur(int n) {
    if (n == 0) return 0;
    else if (n == 1 || n == 2) return 1;
    else return fib_recur(n - 1) + fib_recur(n - 2);
}

// 반복문 사용: 시간 복잡도 O(n)
long long fib_iter(int n) {
    if (n < 2) return n;
    long long last = 0, current = 1, tmp;
    for (int i = 2; i <= n; i++) {
        tmp = current;
        current += last;
        last = tmp;
    }
    return current;
}


int main() {
    clock_t start, end;
    double duration;

    cout << "=== 3주차 알고리즘 분석 실습 ===" << endl << endl;

    // 1. 합계 알고리즘 시간 측정 비교
    long long n_sum = 10000000; 

    start = clock();
    long long sum1 = sum_of_n(n_sum);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    cout << "1. O(n) 합계 결과: " << sum1 << ", 실행시간: " << duration << " 초" << endl;

    start = clock();
    long long sum2 = sum_of_n_3(n_sum);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    cout << "2. O(1) 합계 결과: " << sum2 << ", 실행시간: " << duration << " 초" << endl << endl;


    // 2. 피보나치 수열 시간 측정 비교 (n=40 일 때)
    int n_fib = 40;
    cout << "피보나치 수열 (n=" << n_fib << ") 계산 중..." << endl;

    start = clock();
    long long fib1 = fib_iter(n_fib);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    cout << "3. 반복문 피보나치: " << fib1 << ", 실행시간: " << duration << " 초" << endl;

    start = clock();
    long long fib2 = fib_recur(n_fib);
    end = clock();
    duration = (double)(end - start) / CLOCKS_PER_SEC;
    cout << "4. 재귀함수 피보나치: " << fib2 << ", 실행시간: " << duration << " 초" << endl;

    return 0;
}