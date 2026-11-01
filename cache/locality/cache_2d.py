#!/usr/bin/env python3
"""Compare contiguous and strided access to a flat double buffer."""

from array import array
from time import perf_counter

MATRIX_SIDE = 2048
REPETITIONS = 5
LAYOUT_SAMPLE_SIDE = 3


def sum_contiguous(values: array) -> float:
    """Treat the flat buffer as C-order values[i][j]."""
    total = 0.0
    for i in range(MATRIX_SIDE):
        row_start = i * MATRIX_SIDE
        for j in range(MATRIX_SIDE):
            total += values[row_start + j]
    return total


def sum_strided(values: array) -> float:
    """Walk down columns, jumping MATRIX_SIDE elements each time."""
    total = 0.0
    for j in range(MATRIX_SIDE):
        for i in range(MATRIX_SIDE):
            total += values[i * MATRIX_SIDE + j]
    return total


def print_layout(values: array) -> None:
    base_address = values.buffer_info()[0]
    item_size = values.itemsize

    print("Language: Python (array('d'), C-order flat buffer)")
    print(
        f"Array: {MATRIX_SIDE} x {MATRIX_SIDE} double values "
        f"(~{len(values) * item_size / (1024 * 1024):.0f} MiB)"
    )
    print(f"Base address (array buffer): {base_address:#x}")
    print("Byte offsets from base (rows are i, columns are j):")
    print("                 j=0       j=1       j=2")
    for i in range(LAYOUT_SAMPLE_SIDE):
        offsets = [(i * MATRIX_SIDE + j) * item_size for j in range(LAYOUT_SAMPLE_SIDE)]
        print(f"  i={i} " + "".join(f"{offset:10}" for offset in offsets))

    print("First elements in increasing-address order:")
    print(
        "  values[0,0] -> values[0,1] -> values[0,2] -> ... -> "
        f"values[0,{MATRIX_SIDE - 1}] -> values[1,0]"
    )
    print(f"Buffer item size: {item_size} bytes")


def main() -> None:
    values = array(
        "d",
        (
            float(((i + 1) + 3 * (j + 1)) % 1000)
            for i in range(MATRIX_SIDE)
            for j in range(MATRIX_SIDE)
        ),
    )
    print_layout(values)

    elapsed = {"contiguous": 0.0, "strided": 0.0}
    checksums = {"contiguous": 0.0, "strided": 0.0}
    scanners = {"contiguous": sum_contiguous, "strided": sum_strided}
    order = ("contiguous", "strided")

    for repetition in range(REPETITIONS):
        run_order = order if repetition % 2 == 0 else tuple(reversed(order))
        for access_pattern in run_order:
            start = perf_counter()
            checksum = scanners[access_pattern](values)
            elapsed[access_pattern] += perf_counter() - start
            checksums[access_pattern] += checksum

    if checksums["contiguous"] != checksums["strided"]:
        raise RuntimeError("The two access patterns produced different checksums")

    contiguous_ms = elapsed["contiguous"] * 1000 / REPETITIONS
    strided_ms = elapsed["strided"] * 1000 / REPETITIONS
    print(f"Average of {REPETITIONS} alternating runs:")
    print(f"  contiguous access (inner index j): {contiguous_ms:10.3f} ms")
    print(f"  strided access (inner index i):    {strided_ms:10.3f} ms")
    if contiguous_ms > 0.0:
        print(
            "  difference (strided - contiguous): "
            f"{strided_ms - contiguous_ms:+10.3f} ms "
            f"({strided_ms / contiguous_ms:.2f}x)"
        )
    print(
        "  checksum per run (both patterns): "
        f"{checksums['contiguous'] / REPETITIONS:.1f}"
    )
    print(
        "Note: Python loop overhead is included; compare the two access "
        "patterns within this Python run, not absolute times against C/Fortran."
    )


if __name__ == "__main__":
    main()
