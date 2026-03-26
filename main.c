#include <windows.h>
#include <stdio.h>
#include <stdbool.h>

#define MAXSIZE 100

// --------------------- 栈的实现 ---------------------
typedef struct {
    int data[MAXSIZE];
    int top; // 栈顶指针，-1 表示空栈
} Stack;

// 初始化栈
void initStack(Stack *s) {
    s->top = -1;
}

// 判断栈是否为空
bool isStackEmpty(Stack *s) {
    return s->top == -1;
}

// 判断栈是否已满
bool isStackFull(Stack *s) {
    return s->top == MAXSIZE - 1;
}

// 入栈（push）
bool push(Stack *s, int val) {
    if (isStackFull(s)) {
        printf("栈已满，无法入栈！\n");
        return false;
    }
    s->data[++s->top] = val;
    return true;
}

// 出栈（pop）
bool pop(Stack *s, int *val) {
    if (isStackEmpty(s)) {
        printf("栈为空，无法出栈！\n");
        return false;
    }
    *val = s->data[s->top--];
    return true;
}

// 获取栈顶元素（不弹出）
bool getTop(Stack *s, int *val) {
    if (isStackEmpty(s)) {
        printf("栈为空，无栈顶元素！\n");
        return false;
    }
    *val = s->data[s->top];
    return true;
}

// --------------------- 队列的实现（循环队列） ---------------------
typedef struct {
    int data[MAXSIZE];
    int front; // 队头指针
    int rear;  // 队尾指针
} Queue;

// 初始化队列
void initQueue(Queue *q) {
    q->front = q->rear = 0;
}

// 判断队列是否为空
bool isQueueEmpty(Queue *q) {
    return q->front == q->rear;
}

// 判断队列是否已满
bool isQueueFull(Queue *q) {
    return (q->rear + 1) % MAXSIZE == q->front;
}

// 入队（enqueue）
bool enqueue(Queue *q, int val) {
    if (isQueueFull(q)) {
        printf("队列已满，无法入队！\n");
        return false;
    }
    q->data[q->rear] = val;
    q->rear = (q->rear + 1) % MAXSIZE;
    return true;
}

// 出队（dequeue）
bool dequeue(Queue *q, int *val) {
    if (isQueueEmpty(q)) {
        printf("队列为空，无法出队！\n");
        return false;
    }
    *val = q->data[q->front];
    q->front = (q->front + 1) % MAXSIZE;
    return true;
}

// 获取队头元素（不弹出）
bool getFront(Queue *q, int *val) {
    if (isQueueEmpty(q)) {
        printf("队列为空，无队头元素！\n");
        return false;
    }
    *val = q->data[q->front];
    return true;
}

// --------------------- 主函数（测试用例） ---------------------
int main() {
    printf("===== 栈测试 =====\n");
    Stack s;
    initStack(&s);
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    
    int top_val;
    if (getTop(&s, &top_val)) {
        printf("栈顶元素：%d\n", top_val);
    }
    
    int pop_val;
    while (!isStackEmpty(&s)) {
        if (pop(&s, &pop_val)) {
            printf("出栈元素：%d\n", pop_val);
        }
    }

    printf("\n===== 队列测试 =====\n");
    Queue q;
    initQueue(&q);
    enqueue(&q, 1);
    enqueue(&q, 2);
    enqueue(&q, 3);
    
    int front_val;
    if (getFront(&q, &front_val)) {
        printf("队头元素：%d\n", front_val);
    }
    
    int deq_val;
    while (!isQueueEmpty(&q)) {
        if (dequeue(&q, &deq_val)) {
            printf("出队元素：%d\n", deq_val);
        }
    }
SetConsoleOutputCP(CP_UTF8);

    return 0;
}