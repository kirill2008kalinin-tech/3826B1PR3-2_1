#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main()
{
    printf("Enter amount of numbers:\n");
    srand((unsigned int)time(NULL));
    int n=0;
    int c;
    scanf_s("%d", &n);
    while (!(n >= 2 && n <= 5 && n == n / 1 && (c = getchar()) == '\n'))
    {
        printf("Wrong input try again\n");
        while ((c = getchar()) != '\n' && c != EOF);
        n = 0;
        scanf_s("%d", &n);
    }
    int Korova = 0;
    int Bik = 0;
    char str[5];
    int i = 0;
    char rstr[5];
    while (i < n)
    {
        int f = 1;
        int p = rand() % 10 + '0';
        for (int j = 0; j < n; j++)
        {
            if (p == rstr[j])
            {
                f = 0;
            }
        }
        if (f == 1)
        {
            rstr[i] = p;
            i = i + 1;
        }
    }
    i = 0;
    printf("Enter your numbers: ");
    while (Bik != n)
    {
        Bik = 0;
        Korova = 0;
        while (i < n && (c = getchar()) != EOF) {
            if (c >= '0' && c <= '9')
            {
                int f = 1;
                for (int j = 0; j < i; j++)
                {
                    if ((char)c == str[j])
                    {
                        f = 0;
                    }
                }
                str[i] = (char)c;
                i = i + 1;
                if (f==0 || i == n && (c = getchar()) != '\n' && c != EOF)
                {
                    printf("Wrong input try again\n");
                    i = 0;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            }
            else
            {
                printf("Wrong input try again\n");
                i = 0;
                while (c != '\n' && (c = getchar()) != '\n' && c != EOF);
            }
        }
        if (c == EOF) return 0;
        i = 0;
        for (int i = 0; i < n; i++)
        {
            if (str[i] == rstr[i])
            {
                Bik = Bik + 1;
            }
        }
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < i; j++)
            {
                if (str[i] == rstr[j] && j!=i)
                {
                    Korova = Korova + 1;
                }
            }
        }
        for (int i = 0; i < n; i++)
        {
            printf("%c", str[i]);
        }
        printf(" -> %d | %d\n", Korova, Bik);
        i = 0;
    }
    printf("You won!");
    return 0;
}