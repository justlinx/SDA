#include <stdio.h>

int main()
{
    int a[10][10];
    int m, n, i, j, k, left, right, t;
    int comp = 0;
    int swaps = 0;
    printf("Введіть m (від 7 до 10): ");
    scanf("%d", &m);
    printf("Введіть n (від 7 до 10): ");
    scanf("%d", &n);

    printf("Введіть матрицю:\n");
    for (i = 0; i < m; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &a[i][j]);

    printf("\nПочаткова матриця:\n");
    for (i = 0; i < m; i++)
    {
        for (j = 0; j < n; j++)
            printf("%5d", a[i][j]);
        printf("\n");
    }

    for (i = 0; i < m; i++)
    {
        left = 1;
        right = n - 1;
        k = n - 1;
        do
        {
            for (j = right; j >= left; j--)
            {
                comp++;
                if (a[i][j - 1] > a[i][j])
                {
                    t = a[i][j - 1];
                    a[i][j - 1] = a[i][j];
                    a[i][j] = t;
                    swaps++;
                    k = j;
                }
            }
            left = k + 1;

            for (j = left; j <= right; j++)
            {
                comp++;
                if (a[i][j - 1] > a[i][j])
                {
                    t = a[i][j - 1];
                    a[i][j - 1] = a[i][j];
                    a[i][j] = t;
                    swaps++;
                    k = j;
                }
            }
            right = k - 1;
        } while (left <= right);
    }

    printf("\nВідсортована матриця:\n");
    for (i = 0; i < m; i++)
    {
        for (j = 0; j < n; j++)
            printf("%5d", a[i][j]);
        printf("\n");
    }

    printf("\nПорівнянь: %d\n", comp);
    printf("Обмінів: %d\n", swaps);

    return 0;
}
