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
        printf(".xy.x = %f, .xy.y = %f, .direction = %c\n", currentHead->xy.x, currentHead->xy.y, currentHead->direction);
}

SnakeBody *SnakeBody_addElementToTheBack(SnakeBody *head, const Vector2 xy) {
    SnakeBody *element = malloc(sizeof *element);
    if (element == NULL) {
        printf("Couldn't allocate memory to the `SnakeBody` list!\n");
        return head;
    }

    element->xy.x = xy.x;
    element->xy.y = xy.y;
    element->previous = NULL;

    if (head == NULL) return element;

    SnakeBody *currentHead = head;
    while (currentHead->previous != NULL) currentHead = currentHead->previous;
    currentHead->previous = element;
    element->next = currentHead;
    element->direction = element->next->direction;

    return head;
}

SnakeBody *SnakeBody_addElementToTheFront(SnakeBody *head, const Vector2 xy) {
    SnakeBody *element = malloc(sizeof *element);
    if (element == NULL) {
        printf("Couldn't allocate memory to the `SnakeBody` list!\n");
        return head;
    }

    element->xy.x = xy.x;
    element->xy.y = xy.y;
    element->next = NULL;

    if (head == NULL) return element;

    head->next = element;
    element->previous = head;
    element->direction = element->previous->direction;

    return element;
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

    char whichPartOfTheBody = 'h'; // 'h' - Head, 'n' - Neck, 'b' - Body
    for (const SnakeBody *currentHead = head; currentHead != NULL; currentHead = currentHead->previous) {
        const int positionX = rowStep * ((int)currentHead->xy.x + 1);
        const int positionY = columnStep * ((int)currentHead->xy.y + 1);
        const int widthAndHeight = 40;

        if (whichPartOfTheBody == 'n') {
            DrawRectangle(positionX, positionY, widthAndHeight, widthAndHeight, SNAKE_NECK_COLOR);
            whichPartOfTheBody = 'b';
        }
        else if (whichPartOfTheBody == 'b') {
            DrawRectangle(positionX, positionY, widthAndHeight, widthAndHeight, SNAKE_COLOR);
            whichPartOfTheBody = 'n'; // The snake just looks better with this in my opinion
        }
        else {
            DrawRectangle(positionX, positionY, widthAndHeight, widthAndHeight, SNAKE_HEAD_COLOR);
            whichPartOfTheBody = 'n';
        }

    }
}

void SnakeBody_move(SnakeBody *head) {
    if (head == NULL) {
        printf("Couldn't move the snake body, due to the empty `SnakeBody` list!\n");
        return;
    }

    for (SnakeBody *currentHead = head; currentHead != NULL; currentHead = currentHead->previous) {
        if (currentHead->direction == 'l') currentHead->xy.x -= 1;
        else if (currentHead->direction == 'r') currentHead->xy.x += 1;
        else if (currentHead->direction == 'u') currentHead->xy.y -= 1;
        else currentHead->xy.y += 1;
    }
}

void SnakeBody_changeDirection(SnakeBody *head, const char direction) {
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

int SnakeBody_checkIfTheSnakeBodyIsCollidingWithRect(const SnakeBody *head, const Vector2 xy) {
    if (head == NULL) {
        printf("Couldn't check the random location, due to the empty `SnakeBody` list!\n");
        return 0;
    }

    for (const SnakeBody *currentHead = head; currentHead != NULL; currentHead = currentHead->previous)
        if (xy.x == currentHead->xy.x && xy.y == currentHead->xy.y) return 1;
    return 0;
}