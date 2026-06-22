#include <stdio.h>
#include <math.h>

#define PI 3.141592653589793

typedef struct
{
    double re;
    double im;
} complex;

complex divide(complex z1, complex z2)
{
    complex res;
    double den = z2.re * z2.re + z2.im * z2.im;

    res.re = (z1.re * z2.re + z1.im * z2.im) / den;
    res.im = (z1.im * z2.re - z1.re * z2.im) / den;

    return res;
}

void printComplex(complex z)
{
    printf("%.8lf + i * %.8lf", z.re, z.im);
}

int main()
{
    double R, L, C;
    double fmin, fmax, df;

    printf("Enter R(Ohm): ");
    scanf("%lf", &R);

    printf("Enter L(mH): ");
    scanf("%lf", &L);

    printf("Enter C(uF): ");
    scanf("%lf", &C);

    printf("Enter fmin: ");
    scanf("%lf", &fmin);

    printf("Enter fmax: ");
    scanf("%lf", &fmax);

    printf("Enter step df: ");
    scanf("%lf", &df);

    if (R <= 0 || L <= 0 || C <= 0 || fmin <= 0 || fmax <= 0 || df <= 0)
    {
        printf("Error: all values must be positive!\n");
        return 1;
    }

    if (fmin > fmax)
    {
        printf("Error: fmin must be <= fmax!\n");
        return 1;
    }

    double f0 = 1.0 / (2.0 * PI * sqrt(L * C));

    printf("\nResonance frequency f0 = %.8lf\n\n", f0);

    printf("f\t\tZ\n");

    for (double f = fmin; f <= fmax; f += df)
    {
        double w = 2.0 * PI * f;

        complex num, den;

        num.re = L / C;
        num.im = R / (w * C);

        den.re = R;
        den.im = w * L - 1.0 / (w * C);

        complex Z = divide(num, den);

        printf("%.2lf\t", f);
        printComplex(Z);
        printf("\n");
    }

    return 0;
}
