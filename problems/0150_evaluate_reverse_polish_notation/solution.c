/*
 * Evaluate Reverse Polish Notation (LeetCode #150, Medium)
 *
 * Use a stack. Iterate through each token:
 * - If the token is an operand, push its integer value onto the stack.
 * - If the token is an operator, pop the top two values from the stack,
 *   apply the operation (second popped value is the left operand), and
 *   push the result back onto the stack.
 * Division truncates toward zero, which matches C integer division behavior
 * for positive results; for negative results, C truncates toward zero as well,
 * so standard integer division works correctly.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int *items;
    int top;
    int capacity;
} Stack;

static void stack_init(Stack *s, int capacity)
{
    s->items = (int *)malloc(capacity * sizeof(int));
    s->top = -1;
    s->capacity = capacity;
}

static void stack_push(Stack *s, int value)
{
    s->items[++s->top] = value;
}

static int stack_pop(Stack *s)
{
    return s->items[s->top--];
}

static int stack_is_empty(Stack *s)
{
    return s->top == -1;
}

static int is_operator(const char *token)
{
    return strcmp(token, "+") == 0 || strcmp(token, "-") == 0 ||
           strcmp(token, "*") == 0 || strcmp(token, "/") == 0;
}

static int apply_op(int a, int b, const char *op)
{
    if (strcmp(op, "+") == 0)
        return a + b;
    if (strcmp(op, "-") == 0)
        return a - b;
    if (strcmp(op, "*") == 0)
        return a * b;
    if (strcmp(op, "/") == 0)
        return a / b; /* C truncates toward zero, matching LeetCode requirement */
    return 0;
}

int evalRPN(char **tokens, int tokensSize)
{
    Stack stack;
    stack_init(&stack, tokensSize);

    for (int i = 0; i < tokensSize; i++)
    {
        if (is_operator(tokens[i]))
        {
            int b = stack_pop(&stack);
            int a = stack_pop(&stack);
            int result = apply_op(a, b, tokens[i]);
            stack_push(&stack, result);
        }
        else
        {
            stack_push(&stack, atoi(tokens[i]));
        }
    }

    int result = stack_pop(&stack);
    free(stack.items);
    return result;
}

static void print_result(const char **tokens, int size, int expected)
{
    /* Convert const char ** to char ** for the function call */
    char **mutable_tokens = (char **)malloc(size * sizeof(char *));
    for (int i = 0; i < size; i++)
    {
        mutable_tokens[i] = (char *)tokens[i];
    }

    int result = evalRPN(mutable_tokens, size);
    free(mutable_tokens);

    printf("Result: %d | Expected: %d | %s\n", result, expected,
           result == expected ? "PASS" : "FAIL");
}

int main(void)
{
    /* Example 1 */
    const char *tokens1[] = {"2", "1", "+", "3", "*"};
    print_result(tokens1, 5, 9);

    /* Example 2 */
    const char *tokens2[] = {"4", "13", "5", "/", "+"};
    print_result(tokens2, 4, 6);

    /* Example 3 */
    const char *tokens3[] = {"10", "6", "9", "3", "+", "-11", "*",
                             "/", "*", "17", "+", "5", "+"};
    print_result(tokens3, 13, 22);

    return 0;
}
