#pragma once

typedef struct SnakeBody {
    int x;
    int y;

    struct SnakeBody *next;
} SnakeBody;

SnakeBody *SnakeBody_free(SnakeBody *head);

void SnakeBody_print(const SnakeBody *head);

SnakeBody *SnakeBody_addElement(SnakeBody *head, int x, int y);
SnakeBody *SnakeBody_removeFirstElement(SnakeBody *head);