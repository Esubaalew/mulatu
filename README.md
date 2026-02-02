# Mulatu Numbers

A C implementation of the Mulatu number sequence and its mathematical properties.

## What are Mulatu Numbers?

The Mulatu sequence is a Fibonacci-like sequence defined as:

```
M(0) = 4
M(1) = 1
M(n) = M(n-1) + M(n-2)  for n > 1
```

**Sequence:** 4, 1, 5, 6, 11, 17, 28, 45, 73, 118, 191, 309, 500, 809, ...

Named after **Mulatu Lemma** from Savannah State University, who studied these numbers and their properties.

## Building

```bash
make
```

## Usage

### Interactive Mode
```bash
./mulatu
```

### Demo Mode (shows first n terms)
```bash
./mulatu 21
```

## Key Properties

### Relationship with Fibonacci (F) and Lucas (L) Numbers

| Formula | Description |
|---------|-------------|
| `M(n) = F(n-3) + F(n-1) + F(n+2)` | Express M using Fibonacci |
| `M(n) = L(n) + 2*F(n-1)` | Mixed Lucas-Fibonacci formula |
| `M(n) = (7*L(n) + 2*L(n-2)) / 5` | Express M using Lucas only |

### Addition & Double Angle Formulas

| Formula | Description |
|---------|-------------|
| `M(n+k) = F(n-1)*M(k) + F(n)*M(k+1)` | Addition formula |
| `M(n-k) = 4*F(n-k+1) - 3*F(n-k)` | Subtraction formula |
| `M(2n) = M(n)*L(n) + 4*(-1)^(n+1)` | Double angle formula |

### Divisibility Properties

- If M(n) is divisible by 2, then M²(n+1) - M²(n-1) is divisible by 4
- If M(n) is divisible by 3, then M³(n+1) - M³(n-1) is divisible by 9

## Comparison Table (First 12 terms)

| n | M(n) | F(n) | L(n) |
|---|------|------|------|
| 0 | 4 | 0 | 2 |
| 1 | 1 | 1 | 1 |
| 2 | 5 | 1 | 3 |
| 3 | 6 | 2 | 4 |
| 4 | 11 | 3 | 7 |
| 5 | 17 | 5 | 11 |
| 6 | 28 | 8 | 18 |
| 7 | 45 | 13 | 29 |
| 8 | 73 | 21 | 47 |
| 9 | 118 | 34 | 76 |
| 10 | 191 | 55 | 123 |
| 11 | 309 | 89 | 199 |

## API Reference

### Basic Functions
- `mulatu(n)` - Get the nth Mulatu number
- `fibonacci(n)` - Get the nth Fibonacci number
- `lucas(n)` - Get the nth Lucas number

### Formula Functions
- `mulatu_from_fibonacci(n)` - Calculate using Fibonacci formula
- `mulatu_from_lucas_fib(n)` - Calculate using Lucas+Fibonacci formula
- `mulatu_from_lucas(n)` - Calculate using Lucas-only formula
- `mulatu_addition(n, k)` - Calculate M(n+k) using addition formula
- `mulatu_double(n)` - Calculate M(2n) using double angle formula

### Utility Functions
- `print_sequence_table(n)` - Print comparison table
- `verify_theorems(n)` - Verify all theorems for given n

## Reference

"The Mathematical Magic of the Mulatu Numbers"
by Mulatu Lemma, Jonathan Lambright, and Spyros Andreou
Savannah State University, 2012
https://artshumanitieshawaii.org/wp-content/uploads/2020/08/M-Mulatu-Lemma-2.pdf

## License

Public domain - educational purposes.
