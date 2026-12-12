# Evaluate Reverse Polish Notation — Explanation

## Approach: Stack-Based Evaluation

Reverse Polish Notation (RPN), also known as postfix notation, places operators after their operands. This eliminates the need for parentheses and operator precedence rules. The natural way to evaluate RPN is using a stack.

### Algorithm

1. Initialize an empty stack.
2. Iterate through each token in the input array:
   - **If the token is an operand** (a number): Convert it to an integer and push it onto the stack.
   - **If the token is an operator** (`+`, `-`, `*`, `/`):
     - Pop the top value from the stack → this is the right operand (`b`).
     - Pop the next value from the stack → this is the left operand (`a`).
     - Apply the operator: `a op b`.
     - Push the result back onto the stack.
3. After processing all tokens, the stack contains exactly one value: the final result. Pop and return it.

### Key Details

- **Operand order matters**: For subtraction and division, the first popped value is the right operand, and the second popped value is the left operand. For example, given `["4", "13", "5", "/", "+"]`, when we hit `/`, we pop `5` then `13`, and compute `13 / 5 = 2` (not `5 / 13`).
- **Division truncation toward zero**: C's integer division already truncates toward zero for both positive and negative results, matching LeetCode's requirement exactly.
- **Guaranteed valid input**: The problem guarantees the expression is always valid, so we don't need to handle malformed expressions or division by zero.

### Complexity

- **Time**: O(n), where n is the number of tokens. Each token is processed exactly once, and each stack operation is O(1).
- **Space**: O(n) for the stack, which in the worst case holds all operands before any operators are applied.

### Example Walkthrough

For `tokens = ["2", "1", "+", "3", "*"]`:

| Token | Stack (bottom → top) | Action |
|-------|----------------------|--------|
| `"2"` | `[2]` | Push 2 |
| `"1"` | `[2, 1]` | Push 1 |
| `"+"` | `[3]` | Pop 1, pop 2, compute 2 + 1 = 3, push 3 |
| `"3"` | `[3, 3]` | Push 3 |
| `"*"` | `[9]` | Pop 3, pop 3, compute 3 * 3 = 9, push 9 |

**Result: 9**
