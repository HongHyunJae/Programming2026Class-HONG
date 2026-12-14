/*
 * 공학컴퓨터프로그래밍 코딩연습문제 Report #4 - 문제 1 (설명 문제 보조 코드)
 * "배열포인터(int (*pa)[4])"와 "포인터배열(int *pary[4])"의 차이 확인
 * 학번 2023010622 / 홍현재
 *
 * 컴파일 : gcc -Wall -Wextra prob1_demo.c -o prob1_demo
 */
#include <stdio.h>

int main(void)
{
    /* 2차원 배열 : 메모리에 3행 4열이 한 덩어리(48바이트)로 붙어 있다. */
    int arr[3][4] = {
        { 1,  2,  3,  4},
        { 5,  6,  7,  8},
        { 9, 10, 11, 12}
    };

    /* 포인터 배열 : int형 포인터 4개를 담는 배열. 가리키는 대상은 따로 있다. */
    int x1 = 10, x2 = 20, x3 = 30, x4 = 40;
    int *pary[4] = { &x1, &x2, &x3, &x4 };

    /* 배열 포인터 : "int 4개짜리 배열(int[4])" 하나를 가리키는 포인터 */
    int (*pa)[4] = arr;

    /* ---- 1) sizeof로 크기 비교 ---- */
    printf("[1] sizeof 로 본 크기\n");
    printf("sizeof(pa)      = %2zu byte  (포인터 자체)\n", sizeof(pa));
    printf("sizeof(*pa)     = %2zu byte  (int[4] 한 덩어리)\n", sizeof(*pa));
    printf("sizeof(pary)    = %2zu byte  (int* 4개)\n", sizeof(pary));
    printf("sizeof(pary[0]) = %2zu byte  (int* 하나)\n", sizeof(pary[0]));
    printf("sizeof(arr)     = %2zu byte  (3 x 4 x 4)\n\n", sizeof(arr));

    /* ---- 2) +1 했을 때 주소가 얼마나 움직이는지 ---- */
    printf("[2] pa 와 pary 를 1 증가시켰을 때\n");
    printf("pa   = %p\n", (void *)pa);
    printf("pa+1 = %p  -> %ld byte 이동\n",
           (void *)(pa + 1), (long)((char *)(pa + 1) - (char *)pa));
    printf("pary   = %p\n", (void *)pary);
    printf("pary+1 = %p  -> %ld byte 이동\n\n",
           (void *)(pary + 1), (long)((char *)(pary + 1) - (char *)pary));

    /* ---- 3) 원소에 접근하는 방법 ---- */
    printf("[3] 원소 접근\n");
    printf("(*pa)[2]      = %d   (arr[0][2])\n", (*pa)[2]);
    printf("*(*(pa+1)+2)  = %d   (arr[1][2])\n", *(*(pa + 1) + 2));
    printf("*pary[2]      = %d   (x3)\n", *pary[2]);

    return 0;
}
