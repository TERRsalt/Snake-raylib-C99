#pragma once

typedef struct SnakeBody {
    int x;
    int y;

    char direction; // 'l' - left, 'r' - right, 'u' - up, 'd' - down

    struct SnakeBody *previous;
    struct SnakeBody *next;
} SnakeBody;

extern SnakeBody *snakeHead;

SnakeBody *SnakeBody_free(SnakeBody *head);

void SnakeBody_print(const SnakeBody *head);

SnakeBody *SnakeBody_addElement(SnakeBody *head, int x, int y);
SnakeBody *SnakeBody_removeFirstElement(SnakeBody *head);

void SnakeBody_drawSnake(const SnakeBody *head, int rowStep, int columnStep);
void SnakeBody_move(SnakeBody *head);
void SnakeBody_changeDirection(SnakeBody *head, char direction);