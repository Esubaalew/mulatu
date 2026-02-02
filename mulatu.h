/*
 * mulatu.h - Mulatu number sequence library
 *
 * M(0)=4, M(1)=1, M(n)=M(n-1)+M(n-2)
 * Sequence: 4, 1, 5, 6, 11, 17, 28, 45, 73, 118, 191, ...
 *
 * Reference: Mulatu Lemma et al., "The Mathematical Magic of the Mulatu Numbers"
 *            Savannah State University, 2012
 */

#ifndef MULATU_H
#define MULATU_H

#include <stdint.h>
#include <stdbool.h>

int64_t mulatu(int n);
int64_t mulatu_recursive(int n);
int64_t fibonacci(int n);
int64_t lucas(int n);

void mulatu_sequence(int64_t *arr, int n);
void fibonacci_sequence(int64_t *arr, int n);
void lucas_sequence(int64_t *arr, int n);

/* Theorem 2: M(n) = F(n-3) + F(n-1) + F(n+2) */
int64_t mulatu_from_fibonacci(int n);

/* Corollary 1: M(n) = L(n) + 2*F(n-1) */
int64_t mulatu_from_lucas_fib(int n);

/* Theorem 3: M(n) = (7*L(n) + 2*L(n-2)) / 5 */
int64_t mulatu_from_lucas(int n);

/* Theorem 4: M(n+k) = F(n-1)*M(k) + F(n)*M(k+1) */
int64_t mulatu_addition(int n, int k);

/* Corollary 3: M(n-k) = 4*F(n-k+1) - 3*F(n-k) */
int64_t mulatu_subtraction(int n, int k);

/* Theorem 6: M(2n) = M(n)*L(n) + 4*(-1)^(n+1) */
int64_t mulatu_double(int n);

bool mulatu_divisible_by_2(int n);
bool mulatu_divisible_by_3(int n);
bool verify_divisibility_theorem_a(int n);
bool verify_divisibility_theorem_b(int n);

void print_sequence_table(int n);
void verify_theorems(int n);

#endif
