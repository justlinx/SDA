#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif


#define MAX_SIZE 50


char stack_data[MAX_SIZE];
int stack_top = -1;

int stack_is_empty(void)
{
    if (stack_top == -1)
        return 1;
    return 0;
}

int stack_is_full(void)
{
    if (stack_top == MAX_SIZE - 1)
        return 1;
    return 0;
}


int stack_push(char c)
{
    if (stack_is_full())
        return 0;
    stack_top = stack_top + 1;
    stack_data[stack_top] = c;
    return 1;
}


char stack_pop(void)
{
    char c;
    if (stack_is_empty()) {
        printf("Помилка: стек порожній!\n");
        return 0;
    }
    c = stack_data[stack_top];
    stack_top = stack_top - 1;
    return c;
}


char stack_peek(void)
{
    if (stack_is_empty()) {
        printf("Помилка: стек порожній!\n");
        return 0;
    }
    return stack_data[stack_top];
}

void stack_clear(void)
{
    stack_top = -1;
}

char queue_data[MAX_SIZE];
int queue_head = 0;
int queue_tail = 0;
int queue_count = 0;

int queue_is_empty(void)
{
    if (queue_count == 0)
        return 1;
    return 0;
}

int queue_is_full(void)
{
    if (queue_count == MAX_SIZE)
        return 1;
    return 0;
}

int queue_enqueue(char c)
{
    if (queue_is_full())
        return 0;
    queue_data[queue_tail] = c;
    queue_tail = queue_tail + 1;
    if (queue_tail == MAX_SIZE)
        queue_tail = 0;
    queue_count = queue_count + 1;
    return 1;
}


char queue_dequeue(void)
{
    char c;
    if (queue_is_empty()) {
        printf("Помилка: черга порожня!\n");
        return 0;
    }
    c = queue_data[queue_head];
    queue_head = queue_head + 1;
    if (queue_head == MAX_SIZE)
        queue_head = 0;
    queue_count = queue_count - 1;
    return c;
}


char queue_peek_front(void)
{
    if (queue_is_empty()) {
        printf("Помилка: черга порожня!\n");
        return 0;
    }
    return queue_data[queue_head];
}

void queue_clear(void)
{
    queue_head = 0;
    queue_tail = 0;
    queue_count = 0;
}


void check_word(void)
{
    char word[100];
    int i, n;
    int found = 0;
    char a, b;

    printf("Введіть слово: ");
    scanf("%99s", word);
    n = strlen(word);

    for (i = 0; i < n; i++) {
        if (stack_push(word[i]) == 0 || queue_enqueue(word[i]) == 0) {
            printf("Слово задовге, структура заповнена!\n");
            stack_clear();
            queue_clear();
            return;
        }
    }

    for (i = 0; i < n; i++) {
        a = queue_dequeue();
        b = stack_pop();
        if (a != b) {
            printf("ні\n");
            printf("Перша невідповідність на позиції %d: '%c' != '%c'\n", i + 1, a, b);
            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("так\n");

    stack_clear();
    queue_clear();
}

void demo_empty(void)
{
    printf("--- Порожні структури ---\n");
    stack_pop();
    stack_peek();
    queue_dequeue();
    queue_peek_front();
}

void demo_full(void)
{
    int i;
    int ok_stack = 0, ok_queue = 0;
    int removed = 0, added = 0;

    printf("--- Додаємо 60 елементів ---\n");
    for (i = 1; i <= 60; i++) {
        if (stack_push('a') == 1)
            ok_stack++;
        else
            printf("Стек повний, елемент №%d не додано\n", i);

        if (queue_enqueue('a') == 1)
            ok_queue++;
        else
            printf("Черга повна, елемент №%d не додано\n", i);
    }
    printf("Додано у стек: %d, у чергу: %d\n", ok_stack, ok_queue);

    for (i = 0; i < 5; i++) {
        queue_dequeue();
        removed++;
    }
    for (i = 0; i < 5; i++) {
        if (queue_enqueue('b') == 1)
            added++;
    }
    printf("Забрали з черги: %d, знову додали: %d\n", removed, added);

    stack_clear();
    queue_clear();
}

int main(void)
{
    int choice = -1;

#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    while (choice != 0) {
        printf("\n=== Паліндром: стек + черга ===\n");
        printf("1 - перевірити слово\n");
        printf("2 - демо: порожня структура\n");
        printf("3 - демо: заповнена структура\n");
        printf("0 - вихід\n");
        printf("Ваш вибір: ");
        if (scanf("%d", &choice) != 1)
            break;

        if (choice == 1)
            check_word();
        else if (choice == 2)
            demo_empty();
        else if (choice == 3)
            demo_full();
    }
    return 0;
}
