#include <stdio.h>

int main()
{
    double a[10][10];
    int m, n, i, j;
    int left, right, mid;
    int found = 0;
    int steps = 0;

    printf("Введіть m (від 7 до 10): ");
    scanf("%d", &m);
    printf("Введіть n (від 7 до 10): ");
    scanf("%d", &n);

    printf("Введіть матрицю (кожен стовпчик за незменшенням):\n");
    for (i = 0; i < m; i++)
        for (j = 0; j < n; j++)
            scanf("%lf", &a[i][j]);

    printf("\nМатриця:\n");
    for (i = 0; i < m; i++)
    {
        for (j = 0; j < n; j++)
            printf("%7.2f ", a[i][j]);
        printf("\n");
    }

    for (j = 0; j < n && found == 0; j++)
    {
        left = 0;
        right = m - 1;
        while (left <= right && found == 0)
        {
            mid = (left + right) / 2;
            steps++;
            if (a[mid][j] >= 0 && a[mid][j] <= 5)
            {
                found = 1;
                printf("\nЕлемент %.2f знайдено: рядок %d, стовпчик %d\n", a[mid][j], mid + 1, j + 1);
            }
            else if (a[mid][j] < 0)
                left = mid + 1;
            else
                right = mid - 1;
        }
    }

    if (found == 0)
        printf("\nЕлементів з діапазону [0,5] немає\n");

    printf("Кількість кроків: %d\n", steps);

    return 0;
}
