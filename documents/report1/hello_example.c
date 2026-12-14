/* hello_example.c
 * 공학컴퓨터프로그래밍 Report #1 - 예시 코드
 * Visual Studio 2026에서 빌드하고 GitHub Desktop으로 업로드하는 실습용
 */
#include <stdio.h>              // printf 선언이 들어 있는 헤더

double average(int a, int b, int c)     // 세 점수의 평균을 구하는 함수
{
    return (a + b + c) / 3.0;           // 3.0으로 나눠야 실수 나눗셈이 된다
}

int main(void)                          // 프로그램의 시작점
{
    int kor = 88, eng = 92, math = 79;  // 정수형 변수 3개 선언과 초기화
    double avg;                         // 평균을 담을 실수형 변수

    avg = average(kor, eng, math);      // 함수 호출, 반환값을 avg에 저장
    printf("평균: %.2f\n", avg);        // 소수 둘째 자리까지 출력

    if (avg >= 90.0)                    // 90 이상이면
        printf("학점: A\n");
    else if (avg >= 80.0)               // 80 이상 90 미만이면
        printf("학점: B\n");
    else                                // 그 아래는
        printf("학점: C 이하\n");

    return 0;                           // 정상 종료를 운영체제에 알린다
}
