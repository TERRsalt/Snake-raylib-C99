#include "snakeBody.h"

#include <stdio.h>
#include <stdlib.h>

SnakeBody *SnakeBody_free(SnakeBody *head) {
    while (head != NULL) {
        SnakeBody *currentHead = head;
        head = head->next;

        free(currentHead);
    }

    return NULL;
}

void SnakeBody_print(const SnakeBody *head) {
    if (head == NULL) {
        printf("Couldn't print, due to the empty `SnakeBody` list!\n");
        return;
    }

    for (const SnakeBody *currentHead = head; currentHead != NULL; currentHead = currentHead->next)
        printf("X = %d, Y = %d\n", currentHead->x, currentHead->y);
}

SnakeBody *SnakeBody_addElement(SnakeBody *head, const int x, const int y) {
    SnakeBody *element = malloc(sizeof *element);
    if (element == NULL) {
        printf("Couldn't allocate memory to the `SnakeBody` list!\n");
        return head;
    }

    element->x = x;
    element->y = y;
    element->next = NULL;

    if (head == NULL) return element;

    SnakeBody *currentHead = head;
    while (currentHead->next != NULL) currentHead = currentHead->next;
    currentHead->next = element;

    return head;
}

SnakeBody *SnakeBody_removeFirstElement(SnakeBody *head) {
    if (head == NULL) {
        printf("Couldn't remove the first element, due to the empty `SnakeBody` list!\n");
        return head;
    }

    SnakeBody *firstElementHead = head;
    head = head->next;
    free(firstElementHead);

    return head;
}