/*
 * mulatu.c - Mulatu number sequence implementation
 */

#include "mulatu.h"
#include <stdio.h>

int64_t mulatu(int n) {
    if (n == 0) return 4;
    if (n == 1) return 1;

    int64_t prev2 = 4, prev1 = 1, current;
    for (int i = 2; i <= n; i++) {
        current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }
    return current;
}

int64_t mulatu_recursive(int n) {
    if (n == 0) return 4;
    if (n == 1) return 1;
    return mulatu_recursive(n - 1) + mulatu_recursive(n - 2);
}

int64_t fibonacci(int n) {
    if (n < 0) {
        // F(-n) = (-1)^(n+1) * F(n)
        int64_t f = fibonacci(-n);
        return ((-n + 1) % 2 == 0) ? -f : f;
    }
    if (n == 0) return 0;
    if (n == 1) return 1;

    int64_t prev2 = 0, prev1 = 1, current;
    for (int i = 2; i <= n; i++) {
        current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }
    return current;
}

int64_t lucas(int n) {
    if (n < 0) {
        // L(-n) = (-1)^n * L(n)
        int64_t l = lucas(-n);
        return ((-n) % 2 == 0) ? l : -l;
    }
    if (n == 0) return 2;
    if (n == 1) return 1;

    int64_t prev2 = 2, prev1 = 1, current;
    for (int i = 2; i <= n; i++) {
        current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }
    return current;
}

void mulatu_sequence(int64_t *arr, int n) {
    if (n <= 0) return;
    arr[0] = 4;
    if (n == 1) return;
    arr[1] = 1;
    for (int i = 2; i < n; i++)
        arr[i] = arr[i-1] + arr[i-2];
}

void fibonacci_sequence(int64_t *arr, int n) {
    if (n <= 0) return;
    arr[0] = 0;
    if (n == 1) return;
    arr[1] = 1;
    for (int i = 2; i < n; i++)
        arr[i] = arr[i-1] + arr[i-2];
}

void lucas_sequence(int64_t *arr, int n) {
    if (n <= 0) return;
    arr[0] = 2;
    if (n == 1) return;
    arr[1] = 1;
    for (int i = 2; i < n; i++)
        arr[i] = arr[i-1] + arr[i-2];
}

int64_t mulatu_from_fibonacci(int n) {
    return fibonacci(n - 3) + fibonacci(n - 1) + fibonacci(n + 2);
}

int64_t mulatu_from_lucas_fib(int n) {
    return lucas(n) + 2 * fibonacci(n - 1);
}

int64_t mulatu_from_lucas(int n) {
    return (7 * lucas(n) + 2 * lucas(n - 2)) / 5;
}

int64_t mulatu_addition(int n, int k) {
    return fibonacci(n - 1) * mulatu(k) + fibonacci(n) * mulatu(k + 1);
}

int64_t mulatu_subtraction(int n, int k) {
    return 4 * fibonacci(n - k + 1) - 3 * fibonacci(n - k);
}

int64_t mulatu_double(int n) {
    int sign = ((n + 1) % 2 == 0) ? 1 : -1;
    return mulatu(n) * lucas(n) + 4 * sign;
}

bool mulatu_divisible_by_2(int n) {
    return mulatu(n) % 2 == 0;
}

bool mulatu_divisible_by_3(int n) {
    return mulatu(n) % 3 == 0;
}

/*
 * Theorem 1a: If M(n) % 2 == 0, then (M(n+1)^2 - M(n-1)^2) % 4 == 0
 * Returns true if theorem holds or doesn't apply.
 */
bool verify_divisibility_theorem_a(int n) {
    if (n < 1) return false;

    int64_t m_n = mulatu(n);
    if (m_n % 2 != 0) return true;

    int64_t m_next = mulatu(n + 1);
    int64_t m_prev = mulatu(n - 1);
    return (m_next * m_next - m_prev * m_prev) % 4 == 0;
}

/*
 * Theorem 1b: If M(n) % 3 == 0, then (M(n+1)^3 - M(n-1)^3) % 9 == 0
 * Returns true if theorem holds or doesn't apply.
 */
bool verify_divisibility_theorem_b(int n) {
    if (n < 1) return false;

    int64_t m_n = mulatu(n);
    if (m_n % 3 != 0) return true;

    int64_t m_next = mulatu(n + 1);
    int64_t m_prev = mulatu(n - 1);
    return (m_next * m_next * m_next - m_prev * m_prev * m_prev) % 9 == 0;
}

void print_sequence_table(int n) {
    printf("\n");
    printf("╔═══════╦═══════════════╦═══════════════╦═══════════════╗\n");
    printf("║   n   ║     M(n)      ║     F(n)      ║     L(n)      ║\n");
    printf("╠═══════╬═══════════════╬═══════════════╬═══════════════╣\n");

    for (int i = 0; i < n; i++) {
        printf("║  %3d  ║  %11lld  ║  %11lld  ║  %11lld  ║\n",
               i, (long long)mulatu(i), (long long)fibonacci(i), (long long)lucas(i));
    }
    printf("╚═══════╩═══════════════╩═══════════════╩═══════════════╝\n");
}

void verify_theorems(int n) {
    printf("\n=== Verifying Theorems for n = %d ===\n\n", n);

    int64_t m_n = mulatu(n);
    printf("M(%d) = %lld\n\n", n, (long long)m_n);

    int64_t t2 = mulatu_from_fibonacci(n);
    printf("Theorem 2: F(%d) + F(%d) + F(%d) = %lld %s\n",
           n-3, n-1, n+2, (long long)t2, t2 == m_n ? "✓" : "✗");

    int64_t c1 = mulatu_from_lucas_fib(n);
    printf("Corollary 1: L(%d) + 2*F(%d) = %lld %s\n",
           n, n-1, (long long)c1, c1 == m_n ? "✓" : "✗");

    int64_t t3 = mulatu_from_lucas(n);
    printf("Theorem 3: (7*L(%d) + 2*L(%d))/5 = %lld %s\n",
           n, n-2, (long long)t3, t3 == m_n ? "✓" : "✗");

    int k = n / 2;
    int64_t t4 = mulatu_addition(n - k, k);
    printf("Theorem 4: F(%d)*M(%d) + F(%d)*M(%d) = %lld %s\n",
           n-k-1, k, n-k, k+1, (long long)t4, t4 == m_n ? "✓" : "✗");

    if (n % 2 == 0) {
        int half = n / 2;
        int64_t t6 = mulatu_double(half);
        int sign = ((half + 1) % 2 == 0) ? 1 : -1;
        printf("Theorem 6: M(%d)*L(%d) + 4*(%d) = %lld %s\n",
               half, half, sign, (long long)t6, t6 == m_n ? "✓" : "✗");
    }

    printf("\nDivisibility: by 2: %s, by 3: %s\n",
           mulatu_divisible_by_2(n) ? "yes" : "no",
           mulatu_divisible_by_3(n) ? "yes" : "no");
}
