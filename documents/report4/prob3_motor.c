/*
 * 공학컴퓨터프로그래밍 코딩연습문제 Report #4 - 문제 3
 * 모터의 전압/전류 데이터를 파일에서 읽어 평균, 분산, 표준편차와 전력 통계를 계산하고
 * 그 결과를 다시 파일로 저장하는 프로그램
 * 학번 2023010622 / 이름 홍현재
 *
 * 입력 파일 motor_data.txt 는 첫 줄이 머리글(time_s,voltage_V,current_A)이고
 * 그 아래에 "시간,전압,전류" 가 쉼표로 구분되어 한 줄에 하나씩 들어 있다.
 *
 * 컴파일 : gcc -Wall -Wextra prob3_motor.c -o prob3_motor -lm
 */
#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX_DATA    100
#define DATA_FILE   "motor_data.txt"
#define RESULT_FILE "motor_result.txt"

/* 한 시점의 측정값을 묶어 두는 구조체 */
typedef struct {
    double time;     /* 측정 시각 [s] */
    double voltage;  /* 전압 [V]      */
    double current;  /* 전류 [A]      */
    double power;    /* 전력 [W] = 전압 x 전류 */
} MotorSample;

/* 평균/분산/표준편차를 한 묶음으로 돌려주기 위한 구조체 */
typedef struct {
    double mean;       /* 평균 */
    double var_pop;    /* 모분산   : n 으로 나눈 값 */
    double var_samp;   /* 표본분산 : n-1 로 나눈 값 */
    double sd;         /* 표본표준편차 : sqrt(표본분산) */
} Stat;

/* ---------- 통계 계산 ---------- */
static Stat calc_stat(const double *x, int n)
{
    Stat st;
    double sum = 0.0, sq = 0.0;
    int k;

    for (k = 0; k < n; k++)
        sum += x[k];
    st.mean = sum / n;

    for (k = 0; k < n; k++)
        sq += (x[k] - st.mean) * (x[k] - st.mean);

    st.var_pop  = sq / n;              /* 모분산   : 편차 제곱합 / n   */
    st.var_samp = (n > 1) ? sq / (n - 1) : 0.0;   /* 표본분산 : / (n-1) */
    st.sd       = sqrt(st.var_samp);   /* 표준편차 : 표본분산의 제곱근 */

    return st;
}

/* ---------- 결과를 지정한 스트림(fp)에 출력 ---------- */
static void print_report(FILE *fp, const MotorSample *s, int n,
                         Stat sv, Stat si, Stat sp)
{
    int k;

    fprintf(fp, "====================================================================\n");
    fprintf(fp, " 공학컴퓨터프로그래밍 코딩연습문제 Report #4 (문제 3) 실행 결과\n");
    fprintf(fp, " 입력 파일 : %s        학번 2023010622 / 홍현재\n", DATA_FILE);
    fprintf(fp, "====================================================================\n\n");

    /* (1) 읽어들인 데이터 출력 */
    fprintf(fp, "[1] 읽어들인 데이터 (%d개)\n", n);
    fprintf(fp, " %3s %8s %8s %8s %9s\n", "No", "time[s]", "V[V]", "I[A]", "P[W]");
    for (k = 0; k < n; k++) {
        fprintf(fp, " %3d %8.1f %8.2f %8.3f %9.3f\n",
                k + 1, s[k].time, s[k].voltage, s[k].current, s[k].power);
    }

    /* (2) 전압, 전류의 평균/분산/표준편차 */
    fprintf(fp, "\n[2] 전압 / 전류 통계\n");
    fprintf(fp, " %-8s %10s %10s %11s %11s\n",
            "item", "mean", "var(n)", "var(n-1)", "SD(n-1)");
    fprintf(fp, " %-8s %10.4f %10.4f %11.4f %11.4f\n",
            "V[volt]", sv.mean, sv.var_pop, sv.var_samp, sv.sd);
    fprintf(fp, " %-8s %10.4f %10.4f %11.4f %11.4f\n",
            "I[amp]", si.mean, si.var_pop, si.var_samp, si.sd);

    /* (3) 전력의 평균/분산/표준편차 */
    fprintf(fp, "\n[3] 전력 P = V x I 통계\n");
    fprintf(fp, " %-8s %10s %10s %11s %11s\n",
            "item", "mean", "var(n)", "var(n-1)", "SD(n-1)");
    fprintf(fp, " %-8s %10.4f %10.4f %11.4f %11.4f\n",
            "P[watt]", sp.mean, sp.var_pop, sp.var_samp, sp.sd);

    /* 참고용 요약 */
    fprintf(fp, "\n  var(n)   = 모분산   (편차 제곱합 / n)\n");
    fprintf(fp, "  var(n-1) = 표본분산 (편차 제곱합 / (n-1))\n");
    fprintf(fp, "  SD(n-1)  = 표본표준편차 = sqrt(var(n-1))\n");

    fprintf(fp, "\n[4] 요약\n");
    fprintf(fp, "  - 평균 전압 %.2f V, 평균 전류 %.3f A, 평균 전력 %.3f W\n",
            sv.mean, si.mean, sp.mean);
    fprintf(fp, "  - 전력의 표준편차는 평균의 %.1f %% 수준이다.\n",
            sp.sd / sp.mean * 100.0);
    fprintf(fp, "====================================================================\n");
}

int main(void)
{
    MotorSample data[MAX_DATA];
    double volt[MAX_DATA], curr[MAX_DATA], powr[MAX_DATA];
    FILE *in, *out;
    char line[256];
    int n = 0;
    Stat sv, si, sp;

    /* ---------- (1) 파일 읽기 ---------- */
    in = fopen(DATA_FILE, "r");
    if (in == NULL) {
        printf("오류 : %s 파일을 열 수 없습니다.\n", DATA_FILE);
        printf("       프로그램과 같은 폴더에 파일이 있는지 확인하세요.\n");
        return 1;
    }

    while (n < MAX_DATA && fgets(line, sizeof(line), in) != NULL) {
        double t, v, i;

        /* 한 줄에서 숫자 3개를 읽는다. 머리글 줄처럼 실패하면 건너뛴다. */
        if (sscanf(line, "%lf,%lf,%lf", &t, &v, &i) != 3)
            continue;

        data[n].time    = t;
        data[n].voltage = v;
        data[n].current = i;
        data[n].power   = v * i;        /* 전력 P = V * I */

        volt[n] = v;
        curr[n] = i;
        powr[n] = data[n].power;
        n++;
    }
    fclose(in);

    if (n == 0) {
        printf("오류 : 읽어들인 데이터가 없습니다. 파일 형식을 확인하세요.\n");
        return 1;
    }

    /* ---------- (2),(3) 통계 계산 ---------- */
    sv = calc_stat(volt, n);
    si = calc_stat(curr, n);
    sp = calc_stat(powr, n);

    /* 화면으로 출력 */
    print_report(stdout, data, n, sv, si, sp);

    /* ---------- (4) 결과를 txt 파일로 저장 ---------- */
    out = fopen(RESULT_FILE, "w");
    if (out == NULL) {
        printf("오류 : %s 파일을 만들 수 없습니다.\n", RESULT_FILE);
        return 1;
    }
    print_report(out, data, n, sv, si, sp);
    fclose(out);

    printf("\n결과를 %s 파일로 저장했습니다.\n", RESULT_FILE);

    /* 저장한 파일을 다시 읽어서 첫 줄만 확인 (제대로 쓰였는지 점검) */
    out = fopen(RESULT_FILE, "r");
    if (out != NULL) {
        if (fgets(line, sizeof(line), out) != NULL)
            printf("저장 확인 : %s", line);
        fclose(out);
    }
    return 0;
}
