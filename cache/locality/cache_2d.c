#define _POSIX_C_SOURCE 200809L

#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIDE 2048
#define REPETITIONS 5

static void fill_matrix(volatile double (*values)[MATRIX_SIDE])
{
    for (size_t i = 0; i < MATRIX_SIDE; ++i) {
        for (size_t j = 0; j < MATRIX_SIDE; ++j) {
            values[i][j] = (double)(((i + 1) + 3 * (j + 1)) % 1000);
        }
    }
}

static uint64_t monotonic_time_ns(void)
{
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
        perror("clock_gettime");
        exit(EXIT_FAILURE);
    }
    return (uint64_t)now.tv_sec * UINT64_C(1000000000) + (uint64_t)now.tv_nsec;
}

static uint64_t measure_contiguous(
    volatile double (*values)[MATRIX_SIDE], double *checksum)
{
    uint64_t start = monotonic_time_ns();
    *checksum = 0.0;
    for (size_t i = 0; i < MATRIX_SIDE; ++i) {
        for (size_t j = 0; j < MATRIX_SIDE; ++j) {
            *checksum += values[i][j];
        }
    }
    return monotonic_time_ns() - start;
}

static uint64_t measure_strided(
    volatile double (*values)[MATRIX_SIDE], double *checksum)
{
    uint64_t start = monotonic_time_ns();
    *checksum = 0.0;
    for (size_t j = 0; j < MATRIX_SIDE; ++j) {
        for (size_t i = 0; i < MATRIX_SIDE; ++i) {
            *checksum += values[i][j];
        }
    }
    return monotonic_time_ns() - start;
}

int main(void)
{
    volatile double (*values)[MATRIX_SIDE] =
        malloc(sizeof(*values) * MATRIX_SIDE);
    if (values == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    printf("Language: C (row-major array layout)\n");
    printf("Array: %d x %d double values (~32 MiB)\n",
           MATRIX_SIDE, MATRIX_SIDE);
    printf("Base address (&values[0][0]): %p\n", (void *)&values[0][0]);
    printf("Byte offsets from base (rows are i, columns are j):\n");
    printf("                 j=0       j=1       j=2\n");
    for (size_t i = 0; i < 3; ++i) {
        printf("  i=%zu", i);
        for (size_t j = 0; j < 3; ++j) {
            ptrdiff_t offset =
                (char *)&values[i][j] - (char *)&values[0][0];
            printf(" %9td", offset);
        }
        putchar('\n');
    }
    printf("First elements in increasing-address order:\n");
    printf("  values[0][0] -> values[0][1] -> values[0][2] -> ... -> ");
    printf("values[0][%d] -> values[1][0]\n", MATRIX_SIDE - 1);

    double contiguous_elapsed_ns = 0.0;
    double strided_elapsed_ns = 0.0;
    double contiguous_sum = 0.0;
    double strided_sum = 0.0;

    for (int repetition = 0; repetition < REPETITIONS; ++repetition) {
        double checksum;
        if (repetition % 2 == 0) {
            fill_matrix(values);
            contiguous_elapsed_ns +=
                (double)measure_contiguous(values, &checksum);
            contiguous_sum += checksum;

            fill_matrix(values);
            strided_elapsed_ns += (double)measure_strided(values, &checksum);
            strided_sum += checksum;
        } else {
            fill_matrix(values);
            strided_elapsed_ns += (double)measure_strided(values, &checksum);
            strided_sum += checksum;

            fill_matrix(values);
            contiguous_elapsed_ns +=
                (double)measure_contiguous(values, &checksum);
            contiguous_sum += checksum;
        }
    }

    double contiguous_ms = contiguous_elapsed_ns / REPETITIONS / 1000000.0;
    double strided_ms = strided_elapsed_ns / REPETITIONS / 1000000.0;
    printf("Average of %d alternating runs:\n", REPETITIONS);
    printf("  contiguous access (inner index j): %10.3f ms\n", contiguous_ms);
    printf("  strided access (inner index i):    %10.3f ms\n", strided_ms);
    if (contiguous_ms > 0.0) {
        printf("  difference (strided - contiguous): %+10.3f ms (%.2fx)\n",
               strided_ms - contiguous_ms, strided_ms / contiguous_ms);
    }

    if (contiguous_sum != strided_sum) {
        fprintf(stderr, "The two access patterns produced different checksums.\n");
        free((void *)values);
        return EXIT_FAILURE;
    }
    printf("  checksum per run (both patterns): %.1f\n",
           contiguous_sum / REPETITIONS);

    free((void *)values);
    return EXIT_SUCCESS;
}
