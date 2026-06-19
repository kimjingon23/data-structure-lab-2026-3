#include <cstdio>

int findArrayMax(int score[], int n)
{
    int tmp = score[0]; // 배열의 첫 번째 요소를 임시 최댓값으로 설정

    for (int i = 1; i < n; i++) {
        if (score[i] > tmp) {
            tmp = score[i]; // 더 큰 값을 찾으면 tmp 갱신
        }
    }

    return tmp;
}

// 주 함수
int main()
{
    int score[5] = { 1, 10, 2, 4, 5 };
    int out;

    out = findArrayMax(score, 5);
    printf("result = %d\n", out);

    return 0;
}