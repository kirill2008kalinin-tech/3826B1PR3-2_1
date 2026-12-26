#include <stdio.h>
#include <stdlib.h>
#include <math.h>
double tsin(double x, double eps, int n, int* step)
{
    double term = x;
    double sum = term;
    int k = 1;
    while (k < n && fabs(term) >= eps)
    {
        term = term * (-x * x) / ((2.0 * k) * (2.0 * k + 1.0));
        sum = sum + term;
        k++;
    }
    *step = k;
    return sum;
}
double tcos(double x, double eps, int n, int* step)
{
    double term = 1.0;
    double sum = term;
    int k = 1;
    while (k < n && fabs(term) >= eps)
    {
        term = term * (-x * x) / ((2.0 * k - 1.0) * (2.0 * k));
        sum = sum + term;
        k++;
    }
    *step = k;
    return sum;
}

double texp(double x, double eps, int n, int* step)
{
    double term = 1.0;
    double sum = term;
    int k = 1;
    while (k < n && fabs(term) >= eps)
    {
        term = term * x / (1.0 * k);
        sum = sum + term;
        k++;
    }
    *step = k;
    return sum;
}
void MD1(double (*f)(double), double (*tf)(double, double, int, int*))
{
    double x = 0, eps = 0;
    int n = 0;
    int f1 = 1;

    printf("Enter x\n");
    while (f1 != 0)
    {
        if (scanf_s("%lf", &x) == 1)
        {
            f1 = 0;
        }
        else
        {
            while (getchar() != '\n');
            printf("You typed something wrong try again\n");
        }
    }

    f1 = 1;
    printf("Enter accuracy (>= 0.000001)\n");
    while (f1 != 0)
    {
        if (scanf_s("%lf", &eps) == 1 && eps >= 0.000001)
        {
            f1 = 0;
        }
        else
        {
            while (getchar() != '\n');
            printf("You typed something wrong try again\n");
        }
    }

    f1 = 1;
    printf("Enter max experiments (1-1000)\n");
    while (f1 != 0)
    {
        if (scanf_s("%d", &n) == 1 && n >= 1 && n <= 1000)
        {
            f1 = 0;
        }
        else
        {
            while (getchar() != '\n');
            printf("You typed something wrong try again\n");
        }
    }

    int step = 0;
    double orig = f(x);
    double tlr = tf(x, eps, n, &step);
    double diff = fabs(orig - tlr);

    printf("Function result - %lf\n", orig);
    printf("Taylor row result - %lf\n", tlr);
    printf("Difference - %lf\n", diff);
    printf("Terms computed - %d\n", step);
}

void MD2(double (*f)(double), double (*tf)(double, double, int, int*))
{
    double x = 0;
    int nmax = 0;
    int f1 = 1;

    printf("Enter x\n");
    while (f1 != 0)
    {
        if (scanf_s("%lf", &x) == 1)
        {
            f1 = 0;
        }
        else
        {
            while (getchar() != '\n');
            printf("You typed something wrong try again\n");
        }
    }

    f1 = 1;
    printf("Enter how many steps you want (1-25)\n");
    while (f1 != 0)
    {
        if (scanf_s("%d", &nmax) == 1 && nmax >= 1 && nmax <= 25)
        {
            f1 = 0;
        }
        else
        {
            while (getchar() != '\n');
            printf("You typed something wrong try again\n");
        }
    }

    double orig = f(x);
    printf("Function result - %lf\n", orig);
    printf("N Calculated Difference\n");

    for (int i = 1; i <= nmax; i++)
    {
        int step = 0;
        double tlr = tf(x, -1.0, i, &step);
        double diff = fabs(orig - tlr);
        printf("%d %lf %lf\n", i, tlr, diff);
    }
}
int main()
{
    int f = 1;
    while (f != 0)
    {
        int s = 0;
        int f1 = 1;
        printf("Choose your mode\n1 - single calculation\n2 - multiple experiments\n0 - exit\n");
        while (f1 != 0)
        {
            if (scanf_s("%d", &s) == 1 && (s == 0 || s == 1 || s == 2))
            {
                f1 = 0;
            }
            else
            {
                while (getchar() != '\n');
                printf("You typed something wrong try again\n");
            }
        }

        if (s == 0)
        {
            f = 0;
        }
        else
        {
            int ch = 0;
            int f2 = 1;
            printf("Choose function\n1 - sin\n2 - cos\n3 - exp\n");
            while (f2 != 0)
            {
                if (scanf_s("%d", &ch) == 1 && (ch == 1 || ch == 2 || ch == 3))
                {
                    f2 = 0;
                }
                else
                {
                    while (getchar() != '\n');
                    printf("You typed something wrong try again\n");
                }
            }

            if (s == 1)
            {
                if (ch == 1)
                {
                    MD1(sin, tsin);
                }
                else if (ch == 2)
                {
                    MD1(cos, tcos);
                }
                else if (ch == 3)
                {
                    MD1(exp, texp);
                }
            }
            else if (s == 2)
            {
                if (ch == 1)
                {
                    MD2(sin, tsin);
                }
                else if (ch == 2)
                {
                    MD2(cos, tcos);
                }
                else if (ch == 3)
                {
                    MD2(exp, texp);
                }
            }
        }
    }

    return 0;
}
