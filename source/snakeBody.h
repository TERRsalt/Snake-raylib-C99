#pragma once

#include <raylib.h>

typedef struct SnakeBody {
    Vector2 xy;
    char direction; // 'l' - Left, 'r' - Right, 'u' - Up, 'd' - Down

    struct SnakeBody *previous;
    struct SnakeBody *next;
} SnakeBody;

extern SnakeBody *snakeHead;

SnakeBody *SnakeBody_free(SnakeBody *head);

void SnakeBody_print(const SnakeBody *head);

SnakeBody *SnakeBody_addElementToTheBack(SnakeBody *head, Vector2 xy);
SnakeBody *SnakeBody_addElementToTheFront(SnakeBody *head, Vector2 xy);
SnakeBody *SnakeBody_removeFirstElement(SnakeBody *head);

void SnakeBody_drawSnake(const SnakeBody *head, int rowStep, int columnStep);
void SnakeBody_move(SnakeBody *head);
void SnakeBody_changeDirection(SnakeBody *head, char direction);

int SnakeBody_checkIfTheSnakeIsInARandomLocation(const SnakeBody *head, float randomRow, float randomColumn);