#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 6
#define MAX_NUM 45

int main(void) {
    int lotto[SIZE], user[SIZE], bonus, * p, match = 0, bonus_hit = 0;
    srand((unsigned)time(NULL));

    // 1. 중복 없는 당첨 번호 6개 생성
    for (int i = 0; i < SIZE; i++) {
        lotto[i] = rand() % MAX_NUM + 1;
        for (int j = 0; j < i; j++)
            if (lotto[i] == lotto[j]) { i--; break; }
    }

    // 2. 중복 없는 보너스 번호 생성
    for (int i = 0; i < SIZE; i++) {
        if (i == 0) bonus = rand() % MAX_NUM + 1;
        if (lotto[i] == bonus) i = -1; // 겹치면 처음부터 다시 뽑기
    }

    // 3. 포인터를 이용한 버블 정렬
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - 1 - i; j++) {
            int* pa = &lotto[j], * pb = &lotto[j + 1];
            if (*pa > *pb) { int t = *pa; *pa = *pb; *pb = t; }
        }
    }

    // 4. 사용자 번호 6개 입력 (범위 및 중복 검사)
    printf("1~45 사이의 서로 다른 번호 6개를 입력하세요.\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d번째 번호: ", i + 1);
        scanf("%d", &user[i]);
        if (user[i] < 1 || user[i] > MAX_NUM) {
            printf("범위를 벗어났습니다. 다시 입력하세요.\n");
            i--; continue;
        }
        for (int j = 0; j < i; j++) {
            if (user[i] == user[j]) {
                printf("이미 입력한 번호입니다. 다시 입력하세요.\n");
                i--; break;
            }
        }
    }

    // 5. 포인터로 당첨 번호 출력
    printf("당첨 번호: ");
    for (p = lotto; p < lotto + SIZE; p++) printf("%2d ", *p);
    printf(" + 보너스 %d\n", bonus);

    // 6. 일치 개수 및 등수 판정
    for (int i = 0; i < SIZE; i++) {
        if (user[i] == bonus) bonus_hit = 1;
        for (int j = 0; j < SIZE; j++)
            if (user[i] == lotto[j]) match++;
    }

    printf("일치 개수: %d개\n결과: ", match);
    if (match == 6) printf("1등\n");
    else if (match == 5 && bonus_hit) printf("2등\n");
    else if (match == 5) printf("3등\n");
    else if (match == 4) printf("4등\n");
    else if (match == 3) printf("5등\n");
    else printf("낙첨\n");

    return 0;
}

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 6
#define MAX_NUM 45

// 당첨 판정 및 출력을 수행하는 테스트 함수
void test_lotto(const char* case_name, int lotto[], int bonus, int user[]) {
    int* p, match = 0, bonus_hit = 0;

    // 1. 포인터를 이용한 버블 정렬
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - 1 - i; j++) {
            int* pa = &lotto[j], * pb = &lotto[j + 1];
            if (*pa > *pb) { int t = *pa; *pa = *pb; *pb = t; }
        }
    }

    printf("==================================================\n");
    printf("[%s]\n", case_name);

    // 사용자 번호 출력
    printf("사용자 번호: ");
    for (int i = 0; i < SIZE; i++) printf("%2d ", user[i]);
    printf("\n");

    // 2. 포인터 변수 p를 이용해 당첨 번호 출력
    printf("당첨 번호  : ");
    for (p = lotto; p < lotto + SIZE; p++) printf("%2d ", *p);
    printf(" + 보너스 %d\n", bonus);

    // 3. 일치 개수 및 보너스 일치 여부 확인
    for (int i = 0; i < SIZE; i++) {
        if (user[i] == bonus) bonus_hit = 1;
        for (int j = 0; j < SIZE; j++)
            if (user[i] == lotto[j]) match++;
    }

    // 4. 등수 출력
    printf("일치 개수  : %d개 -> 결과: ", match);
    if (match == 6) printf("1등\n");
    else if (match == 5 && bonus_hit) printf("2등\n");
    else if (match == 5) printf("3등\n");
    else if (match == 4) printf("4등\n");
    else if (match == 3) printf("5등\n");
    else printf("낙첨\n");
}

int main(void) 
    // 정렬 전 원본 당첨 번호 (버블 정렬 정상 작동 여부도 함께 검증)
    int base_lotto[SIZE] = { 33, 9, 45, 1, 29, 12 };
    int bonus = 20;

    // Case 1 ~ Case 6: 모든 등수(1등~낙첨) 테스트 케이스 배열
    int user_1st[SIZE] = { 1, 9, 12, 29, 33, 45 };  // 6개 일치 (1등)
    int user_2nd[SIZE] = { 1, 9, 12, 29, 33, 20 };  // 5개 + 보너스 일치 (2등)
    int user_3rd[SIZE] = { 1, 9, 12, 29, 33, 40 };  // 5개 일치 (3등)
    int user_4th[SIZE] = { 1, 9, 12, 29, 30, 40 };  // 4개 일치 (4등)
    int user_5th[SIZE] = { 1, 9, 12, 25, 30, 40 };  // 3개 일치 (5등)
    int user_fail[SIZE] = { 1, 9, 15, 25, 30, 40 };  // 2개 일치 (낙첨)

    // 각 케이스별 실행
    int l1[SIZE] = { 33, 9, 45, 1, 29, 12 }; test_lotto("Case 1: 1등 검증 (6개 일치)", l1, bonus, user_1st);
    int l2[SIZE] = { 33, 9, 45, 1, 29, 12 }; test_lotto("Case 2: 2등 검증 (5개+보너스)", l2, bonus, user_2nd);
    int l3[SIZE] = { 33, 9, 45, 1, 29, 12 }; test_lotto("Case 3: 3등 검증 (5개 일치)", l3, bonus, user_3rd);
    int l4[SIZE] = { 33, 9, 45, 1, 29, 12 }; test_lotto("Case 4: 4등 검증 (4개 일치)", l4, bonus, user_4th);
    int l5[SIZE] = { 33, 9, 45, 1, 29, 12 }; test_lotto("Case 5: 5등 검증 (3개 일치)", l5, bonus, user_5th);
    int l6[SIZE] = { 33, 9, 45, 1, 2 }
