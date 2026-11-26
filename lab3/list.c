#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

struct Node {
    char value;
    struct Node *next;
};

struct Node *stack_top = NULL;

int stack_is_empty(void)
{
    if (stack_top == NULL)
        return 1;
    return 0;
}

int stack_is_full(void)
{
    return 0;
}


int stack_push(char c)
{
    struct Node *n;
    n = (struct Node *)malloc(sizeof(struct Node));
    if (n == NULL)
        return 0;
    n->value = c;
    n->next = stack_top;
    stack_top = n;
    return 1;
}

char stack_pop(void)
{
    struct Node *n;
    char c;
    if (stack_is_empty()) {
        printf("Помилка: стек порожній!\n");
        return 0;
    }
    n = stack_top;
    c = n->value;
    stack_top = n->next;
    free(n);
    return c;
}

char stack_peek(void)
{
    if (stack_is_empty()) {
        printf("Помилка: стек порожній!\n");
        return 0;
    }
    return stack_top->value;
}

void stack_clear(void)
{
    while (stack_is_empty() == 0)
        stack_pop();
}

struct Node *queue_head = NULL;
struct Node *queue_tail = NULL;

int queue_is_empty(void)
{
    if (queue_head == NULL)
        return 1;
    return 0;
}

int queue_is_full(void)
{
    return 0;
}

int queue_enqueue(char c)
{
    struct Node *n;
    n = (struct Node *)malloc(sizeof(struct Node));
    if (n == NULL)
        return 0;
    n->value = c;
    n->next = NULL;
    if (queue_tail == NULL) {
        queue_head = n;
        queue_tail = n;
    } else {
        queue_tail->next = n;
        queue_tail = n;
    }
    return 1;
}

char queue_dequeue(void)
{
    struct Node *n;
    char c;
    if (queue_is_empty()) {
        printf("Помилка: черга порожня!\n");
        return 0;
    }
    n = queue_head;
    c = n->value;
    queue_head = n->next;
    if (queue_head == NULL)
        queue_tail = NULL;
    free(n);
    return c;
}

char queue_peek_front(void)
{
    if (queue_is_empty()) {
        printf("Помилка: черга порожня!\n");
        return 0;
    }
    return queue_head->value;
}

void queue_clear(void)
{
    while (queue_is_empty() == 0)
        queue_dequeue();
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
