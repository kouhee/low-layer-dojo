#define _POSIX_C_SOURCE 200809L

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIDE 1024
#define REPETITIONS 5
#define ELEMENT_COUNT ((size_t)MATRIX_SIDE * MATRIX_SIDE)

enum scan_mode {
    DENSE_ROW,
    DENSE_COLUMN,
    SCATTERED_ROW,
    SCATTERED_COLUMN,
    SCAN_MODE_COUNT
};

static uint64_t random_state = UINT64_C(0x9E3779B97F4A7C15);

static uint64_t next_random(void)
{
    random_state ^= random_state >> 12;
    random_state ^= random_state << 25;
    random_state ^= random_state >> 27;
    return random_state * UINT64_C(0x2545F4914F6CDD1D);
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

static double scan_dense(const double *values, bool column_major)
{
    double sum = 0.0;
    if (column_major) {
        for (size_t j = 0; j < MATRIX_SIDE; ++j) {
            for (size_t i = 0; i < MATRIX_SIDE; ++i) {
                sum += values[i * MATRIX_SIDE + j];
            }
        }
    } else {
        for (size_t i = 0; i < MATRIX_SIDE; ++i) {
            for (size_t j = 0; j < MATRIX_SIDE; ++j) {
                sum += values[i * MATRIX_SIDE + j];
            }
        }
    }
    return sum;
}

static double scan_scattered(double *const *values, bool column_major)
{
    double sum = 0.0;
    if (column_major) {
        for (size_t j = 0; j < MATRIX_SIDE; ++j) {
            for (size_t i = 0; i < MATRIX_SIDE; ++i) {
                sum += *values[i * MATRIX_SIDE + j];
            }
        }
    } else {
        for (size_t i = 0; i < MATRIX_SIDE; ++i) {
            for (size_t j = 0; j < MATRIX_SIDE; ++j) {
                sum += *values[i * MATRIX_SIDE + j];
            }
        }
    }
    return sum;
}

static double run_scan(
    enum scan_mode mode, const double *dense, double *const *scattered)
{
    switch (mode) {
    case DENSE_ROW:
        return scan_dense(dense, false);
    case DENSE_COLUMN:
        return scan_dense(dense, true);
    case SCATTERED_ROW:
        return scan_scattered(scattered, false);
    case SCATTERED_COLUMN:
        return scan_scattered(scattered, true);
    case SCAN_MODE_COUNT:
        break;
    }
    return 0.0;
}

static void print_scattered_addresses(double *const *scattered)
{
    printf("Addresses of independently allocated values (top-left 3 x 3):\n");
    for (size_t i = 0; i < 3; ++i) {
        printf("  row %zu:", i);
        for (size_t j = 0; j < 3; ++j) {
            printf(" %p", (void *)scattered[i * MATRIX_SIDE + j]);
        }
        putchar('\n');
    }
}

int main(void)
{
    double *dense = malloc(ELEMENT_COUNT * sizeof(*dense));
    double **scattered = calloc(ELEMENT_COUNT, sizeof(*scattered));
    size_t *permutation = malloc(ELEMENT_COUNT * sizeof(*permutation));
    int result = EXIT_FAILURE;

    if (dense == NULL || scattered == NULL || permutation == NULL) {
        perror("allocating matrix storage");
        goto cleanup;
    }

    for (size_t index = 0; index < ELEMENT_COUNT; ++index) {
        size_t i = index / MATRIX_SIDE;
        size_t j = index % MATRIX_SIDE;
        dense[index] = (double)(((i + 1) + 3 * (j + 1)) % 1000);
        permutation[index] = index;
    }

    for (size_t i = ELEMENT_COUNT - 1; i > 0; --i) {
        size_t j = (size_t)(next_random() % (i + 1));
        size_t temporary = permutation[i];
        permutation[i] = permutation[j];
        permutation[j] = temporary;
    }

    for (size_t i = 0; i < ELEMENT_COUNT; ++i) {
        size_t index = permutation[i];
        scattered[index] = malloc(sizeof(*scattered[index]));
        if (scattered[index] == NULL) {
            perror("allocating individual matrix element");
            goto cleanup;
        }
        *scattered[index] = dense[index];
    }
    free(permutation);
    permutation = NULL;

    print_scattered_addresses(scattered);
    printf("One separate malloc allocation per cell: %zu allocations\n",
           ELEMENT_COUNT);
    printf("Average of %d alternating runs (allocation time excluded):\n",
           REPETITIONS);

    uint64_t elapsed_ns[SCAN_MODE_COUNT] = {0};
    double checksums[SCAN_MODE_COUNT] = {0};
    const enum scan_mode orders[2][SCAN_MODE_COUNT] = {
        {DENSE_ROW, SCATTERED_ROW, SCATTERED_COLUMN, DENSE_COLUMN},
        {DENSE_COLUMN, SCATTERED_COLUMN, SCATTERED_ROW, DENSE_ROW},
    };

    for (int repetition = 0; repetition < REPETITIONS; ++repetition) {
        const enum scan_mode *order = orders[repetition % 2];
        for (size_t position = 0; position < SCAN_MODE_COUNT; ++position) {
            enum scan_mode mode = order[position];
            uint64_t start = monotonic_time_ns();
            checksums[mode] += run_scan(mode, dense, scattered);
            elapsed_ns[mode] += monotonic_time_ns() - start;
        }
    }

    for (int mode = 1; mode < SCAN_MODE_COUNT; ++mode) {
        if (checksums[mode] != checksums[DENSE_ROW]) {
            fprintf(stderr, "Access patterns produced different checksums.\n");
            goto cleanup;
        }
    }

    double average_ms[SCAN_MODE_COUNT];
    for (int mode = 0; mode < SCAN_MODE_COUNT; ++mode) {
        average_ms[mode] = (double)elapsed_ns[mode] / REPETITIONS / 1000000.0;
    }

    printf("  Dense, row-wise:       %10.3f ms\n", average_ms[DENSE_ROW]);
    printf("  Dense, column-wise:    %10.3f ms\n", average_ms[DENSE_COLUMN]);
    printf("  Separate, row-wise:    %10.3f ms\n", average_ms[SCATTERED_ROW]);
    printf("  Separate, column-wise: %10.3f ms\n", average_ms[SCATTERED_COLUMN]);
    if (average_ms[DENSE_ROW] > 0.0 && average_ms[DENSE_COLUMN] > 0.0) {
        printf("Slowdown versus dense storage:\n");
        printf("  row-wise:    %.2fx\n",
               average_ms[SCATTERED_ROW] / average_ms[DENSE_ROW]);
        printf("  column-wise: %.2fx\n",
               average_ms[SCATTERED_COLUMN] / average_ms[DENSE_COLUMN]);
    }
    printf("Checksum per run (all patterns): %.1f\n",
           checksums[DENSE_ROW] / REPETITIONS);
    result = EXIT_SUCCESS;

cleanup:
    if (scattered != NULL) {
        for (size_t i = 0; i < ELEMENT_COUNT; ++i) {
            free(scattered[i]);
        }
    }
    free(permutation);
    free(scattered);
    free(dense);
    return result;
}
