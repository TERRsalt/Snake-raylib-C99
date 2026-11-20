#include "snakeBody.h"

#include <stdio.h>
#include <stdlib.h>

#include <raylib.h>

#include "colors.h"

SnakeBody *snakeHead;

SnakeBody *SnakeBody_free(SnakeBody *head) {
    while (head != NULL) {
        SnakeBody *currentHead = head;
        head = head->previous;

        free(currentHead);
    }

    return NULL;
}

void SnakeBody_print(const SnakeBody *head) {
    if (head == NULL) {
        printf("Couldn't print, due to the empty `SnakeBody` list!\n");
        return;
    }

    for (const SnakeBody *currentHead = head; currentHead != NULL; currentHead = currentHead->previous)
        printf(".x = %d, .y = %d, .direction = %c\n", currentHead->x, currentHead->y, currentHead->direction);
}

SnakeBody *SnakeBody_addElement(SnakeBody *head, const int x, const int y) {
    SnakeBody *element = malloc(sizeof *element);
    if (element == NULL) {
        printf("Couldn't allocate memory to the `SnakeBody` list!\n");
        return head;
    }

    element->x = x;
    element->y = y;
    element->previous = NULL;

    if (head == NULL) return element;

    SnakeBody *currentHead = head;
    while (currentHead->previous != NULL) currentHead = currentHead->previous;
    currentHead->previous = element;
    element->next = currentHead;
    element->direction = element->next->direction;

    return head;
}

SnakeBody *SnakeBody_removeFirstElement(SnakeBody *head) {
    if (head == NULL) {
        printf("Couldn't remove the first element, due to the empty `SnakeBody` list!\n");
        return head;
    }

    SnakeBody *firstElementHead = head;
    head = head->previous;
    free(firstElementHead);

    return head;
}

void SnakeBody_drawSnake(const SnakeBody *head, const int rowStep, const int columnStep) {
    if (head == NULL) {
        printf("Couldn't draw the snake body, due to the empty `SnakeBody` list!\n");
        return;
    }

    for (const SnakeBody *currentHead = head; currentHead != NULL; currentHead = currentHead->previous)
        DrawRectangle(rowStep * (currentHead->x + 1) - 1, columnStep * (currentHead->y + 1) - 1, 40, 40, SNAKE_COLOR);
}

void SnakeBody_move(SnakeBody *head) {
    if (head == NULL) {
        printf("Couldn't move the snake body, due to the empty `SnakeBody` list!\n");
        return;
    }

    for (SnakeBody *currentHead = head; currentHead != NULL; currentHead = currentHead->previous) {
        if (currentHead->direction == 'l') currentHead->x -= 1;
        else if (currentHead->direction == 'r') currentHead->x += 1;
        else if (currentHead->direction == 'u') currentHead->y -= 1;
        else currentHead->y += 1;
    }
}

void SnakeBody_changeDirection(SnakeBody *head, char direction) {
    if (head == NULL) {
        printf("Couldn't change the direction of the snake body, due to the empty `SnakeBody` list!\n");
        return;
    }

    SnakeBody *tail = head;
    while (tail->previous != NULL) tail = tail->previous;

    for (SnakeBody *currentHead = tail; currentHead != head; currentHead = currentHead->next)
        currentHead->direction = currentHead->next->direction;
    head->direction = direction;
}