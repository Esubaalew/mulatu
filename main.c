/*
 * main.c - Mulatu numbers demo
 * Usage: ./mulatu [n]
 */

#include <stdio.h>
#include <stdlib.h>
#include "mulatu.h"

static void print_header(void) {
    printf("\n");
    printf("  MULATU NUMBERS\n");
    printf("  M(0)=4, M(1)=1, M(n)=M(n-1)+M(n-2)\n");
    printf("  4, 1, 5, 6, 11, 17, 28, 45, 73, 118, 191, ...\n\n");
}

static void print_formulas(void) {
    printf("Formulas:\n");
    printf("  M(n) = F(n-3) + F(n-1) + F(n+2)\n");
    printf("  M(n) = L(n) + 2*F(n-1)\n");
    printf("  M(n) = (7*L(n) + 2*L(n-2)) / 5\n");
    printf("  M(n+k) = F(n-1)*M(k) + F(n)*M(k+1)\n");
    printf("  M(2n) = M(n)*L(n) + 4*(-1)^(n+1)\n\n");
}

static void interactive_mode(void) {
    int choice, n, k;

    while (1) {
        printf("\n[1] Calculate M(n)  [2] Table  [3] Verify  [4] Formulas\n");
        printf("[5] Addition M(n+k) [6] Double M(2n)  [0] Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
        case 0:
            return;

        case 1:
            printf("n: ");
            scanf("%d", &n);
            printf("M(%d) = %lld\n", n, (long long)mulatu(n));
            break;

        case 2:
            printf("How many: ");
            scanf("%d", &n);
            print_sequence_table(n);
            break;

        case 3:
            printf("n: ");
            scanf("%d", &n);
            verify_theorems(n);
            break;

        case 4:
            print_formulas();
            break;

        case 5:
            printf("n k: ");
            scanf("%d %d", &n, &k);
            printf("M(%d+%d) = M(%d) = %lld\n", n, k, n+k, (long long)mulatu_addition(n, k));
            break;

        case 6:
            printf("n: ");
            scanf("%d", &n);
            printf("M(2*%d) = M(%d) = %lld\n", n, 2*n, (long long)mulatu_double(n));
            break;

        default:
            printf("Invalid choice\n");
        }
    }
}

int main(int argc, char *argv[]) {
    print_header();

    if (argc > 1) {
        int n = atoi(argv[1]);
        if (n <= 0) n = 21;

        print_sequence_table(n);
        print_formulas();
        verify_theorems(6);
        verify_theorems(10);
    } else {
        interactive_mode();
    }

    return 0;
}
