/*
 * 공학컴퓨터프로그래밍 코딩연습문제 Report #4 - 문제 2
 * 주제 : 항공기체구조 - 외팔보(cantilever)의 단면 형상별 최대 굽힘응력과 처짐 계산
 * 학번 2023010622 / 이름 홍현재
 *
 * 재료, 단면, 하중을 구조체(struct)로 묶고 단면 형상은 열거형(enum)으로 구분했다.
 * 같은 계산식을 형상별로 나눠 쓰기 때문에 형상을 모르는 채로는 계산할 수 없고,
 * 그래서 열거형으로 형상을 표시해 두고 switch 문에서 형상에 맞는 식을 고르게 했다.
 *
 * 컴파일 : gcc -Wall -Wextra prob2_solution.c -o prob2_solution -lm
 */
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846
#define DEFLECT_RATIO 300.0        /* 처짐 허용값 = L/300 (항공기 구조에서 흔히 쓰는 기준) */

/* ---------------- 재료 ---------------- */
typedef struct {
    const char *name;   /* 재료 이름 */
    double E;           /* 탄성계수 [GPa]  */
    double sigma_y;     /* 항복응력   [MPa] */
    double rho;         /* 밀도  [kg/m^3]  */
} Material;

/* ---------------- 단면 형상 ---------------- */
typedef enum {
    SEC_RECT = 0,   /* 사각형  : d1 = b, d2 = h              */
    SEC_CIRCLE,     /* 원형    : d1 = d                      */
    SEC_TUBE,       /* 원관    : d1 = 외경, d2 = 내경        */
    SEC_IBEAM       /* I형보   : d1 = 플랜지 폭, d2 = 높이,
                              d3 = 플랜지 두께, d4 = 웨브 두께 */
} SecType;

typedef struct {
    SecType type;          /* 어떤 형상인지 (열거형) */
    double d1, d2, d3, d4; /* 형상별 치수 [mm], 안 쓰는 값은 0 */
} Section;

/* ---------------- 보 ---------------- */
typedef struct {
    const char *id;  /* 보 이름 */
    Material mat;    /* 재료 */
    Section sec;     /* 단면 */
    double L;        /* 외팔보 길이 [mm] */
    double P;        /* 자유단 집중하중 [N] */
} Beam;

/* 형상 이름을 돌려주는 함수 */
static const char *sec_name(SecType t)
{
    switch (t) {
    case SEC_RECT:   return "RECT";
    case SEC_CIRCLE: return "CIRCLE";
    case SEC_TUBE:   return "TUBE";
    case SEC_IBEAM:  return "IBEAM";
    }
    return "?";
}

/* 단면 2차 모멘트 I [mm^4] - 중립축 기준 */
static double moment_of_inertia(const Section *s)
{
    double bf, h, tf, tw;

    switch (s->type) {
    case SEC_RECT:                    /* I = b*h^3 / 12 */
        return s->d1 * pow(s->d2, 3) / 12.0;

    case SEC_CIRCLE:                  /* I = pi*d^4 / 64 */
        return PI * pow(s->d1, 4) / 64.0;

    case SEC_TUBE:                    /* I = pi*(do^4 - di^4) / 64 */
        return PI * (pow(s->d1, 4) - pow(s->d2, 4)) / 64.0;

    case SEC_IBEAM:                   /* I = (bf*h^3 - (bf-tw)*(h-2tf)^3) / 12 */
        bf = s->d1;
        h  = s->d2;
        tf = s->d3;
        tw = s->d4;
        return (bf * pow(h, 3) - (bf - tw) * pow(h - 2.0 * tf, 3)) / 12.0;
    }
    return 0.0;
}

/* 중립축에서 최외곽 섬유까지의 거리 c [mm] */
static double outer_fiber(const Section *s)
{
    switch (s->type) {
    case SEC_RECT:
    case SEC_IBEAM:  return s->d2 / 2.0;   /* 높이의 절반 */
    case SEC_CIRCLE:
    case SEC_TUBE:   return s->d1 / 2.0;   /* 지름의 절반 */
    }
    return 0.0;
}

/* 단면적 A [mm^2] - 질량 계산에 쓴다 */
static double area(const Section *s)
{
    switch (s->type) {
    case SEC_RECT:   return s->d1 * s->d2;
    case SEC_CIRCLE: return PI * s->d1 * s->d1 / 4.0;
    case SEC_TUBE:   return PI * (s->d1 * s->d1 - s->d2 * s->d2) / 4.0;
    case SEC_IBEAM:  return 2.0 * s->d1 * s->d3 + (s->d2 - 2.0 * s->d3) * s->d4;
    }
    return 0.0;
}

int main(void)
{
    /* 재료 상수 (교재 부록의 일반적인 값) */
    const Material al2024 = { "Al 2024-T3",  73.1, 345.0, 2780.0 };
    const Material st4130 = { "Steel 4130", 205.0, 435.0, 7850.0 };

    /* 비교할 보 4개 : 단면 형상만 바꿔 보고, 마지막은 재료만 바꿔 봤다 */
    Beam beams[] = {
        { "B-1", al2024, { SEC_RECT,   40.0, 60.0, 0.0, 0.0 }, 800.0, 500.0 },
        { "B-2", al2024, { SEC_TUBE,   60.0, 52.0, 0.0, 0.0 }, 800.0, 500.0 },
        { "B-3", al2024, { SEC_IBEAM,  60.0, 80.0, 6.0, 5.0 }, 800.0, 500.0 },
        { "B-4", st4130, { SEC_IBEAM,  60.0, 80.0, 6.0, 5.0 }, 800.0, 500.0 }
    };
    const int n = (int)(sizeof(beams) / sizeof(beams[0]));
    int i;
    printf("========================================================================\n");
    printf(" 외팔보 단면 형상별 굽힘응력 / 처짐 계산\n");
    printf(" 하중 P = 500 N (자유단 집중하중), 길이 L = 800 mm\n");
    printf("========================================================================\n");
    printf("%-4s %-4s %-6s %9s %6s %8s %10s %6s %10s %9s\n",
           "ID", "MAT", "SEC", "I[mm^4]", "c[mm]", "M[Nmm]", "sigma[MPa]", "SF",
           "delta[mm]", "mass[kg]");
    printf("--------------------------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        const Beam *b = &beams[i];
        double I, c, M, sigma, delta, mass, n_safe;

        I     = moment_of_inertia(&b->sec);          /* 단면 2차 모멘트 */
        c     = outer_fiber(&b->sec);                /* 최외곽 거리     */
        M     = b->P * b->L;                         /* 고정단 굽힘모멘트 [N*mm] */
        sigma = M * c / I;                           /* 굽힘응력 [MPa]  */
        delta = b->P * pow(b->L, 3) / (3.0 * b->mat.E * 1000.0 * I); /* 처짐 [mm] */
        mass  = area(&b->sec) * b->L * b->mat.rho * 1.0e-9;          /* 질량 [kg] */
        n_safe = b->mat.sigma_y / sigma;             /* 항복 대비 안전율 */

        printf("%-4s %-4s %-6s %9.0f %6.1f %8.0f %10.2f %6.1f %10.2f %9.2f\n",
               b->id, (b->mat.name[0] == 'A') ? "AL" : "ST",
               sec_name(b->sec.type), I, c, M, sigma, n_safe, delta, mass);
    }

    printf("--------------------------------------------------------------------------------\n");
    printf("  MAT : AL = Al 2024-T3, ST = Steel 4130\n");
    printf("  SEC : RECT = 사각형, TUBE = 원관, IBEAM = I형\n");
    printf("  SF  : 안전율 = 항복응력 / 굽힘응력\n");

    /* 판정 : 응력이 항복응력보다 작은지, 처짐이 L/300 안에 드는지 */
    printf("\n[판정]  허용 처짐 L/300 = %.2f mm\n", beams[0].L / DEFLECT_RATIO);
    for (i = 0; i < n; i++) {
        const Beam *b = &beams[i];
        double I     = moment_of_inertia(&b->sec);
        double sigma = b->P * b->L * outer_fiber(&b->sec) / I;
        double delta = b->P * pow(b->L, 3) / (3.0 * b->mat.E * 1000.0 * I);
        double allow = b->L / DEFLECT_RATIO;

        printf("  %s : 응력 %s, 처짐 %s\n", b->id,
               (sigma < b->mat.sigma_y) ? "OK" : "NG",
               (delta < allow) ? "OK" : "NG (허용 초과)");
    }

    return 0;
}
