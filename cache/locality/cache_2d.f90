program cache_2d_demo
  use iso_c_binding, only: c_double, c_intptr_t, c_loc
  use iso_fortran_env, only: int64, real64
  implicit none

  integer, parameter :: matrix_side = 2048
  integer, parameter :: repetitions = 5
  real(c_double), allocatable, target, volatile :: values(:, :)
  real(real64) :: contiguous_elapsed_ms, strided_elapsed_ms
  real(c_double) :: contiguous_sum, strided_sum, checksum
  integer(c_intptr_t) :: base_address, cell_address
  integer(int64) :: clock_rate
  integer :: repetition, layout_i, layout_j

  allocate(values(matrix_side, matrix_side))
  call system_clock(count_rate=clock_rate)
  if (clock_rate <= 0_int64) error stop "system_clock has no usable rate"

  base_address = transfer(c_loc(values(1, 1)), 0_c_intptr_t)

  contiguous_elapsed_ms = 0.0_real64
  strided_elapsed_ms = 0.0_real64
  contiguous_sum = 0.0_c_double
  strided_sum = 0.0_c_double

  do repetition = 1, repetitions
    if (mod(repetition, 2) == 1) then
      call fill_matrix(values)
      call measure_contiguous(values, clock_rate, contiguous_elapsed_ms, checksum)
      contiguous_sum = contiguous_sum + checksum

      call fill_matrix(values)
      call measure_strided(values, clock_rate, strided_elapsed_ms, checksum)
      strided_sum = strided_sum + checksum
    else
      call fill_matrix(values)
      call measure_strided(values, clock_rate, strided_elapsed_ms, checksum)
      strided_sum = strided_sum + checksum

      call fill_matrix(values)
      call measure_contiguous(values, clock_rate, contiguous_elapsed_ms, checksum)
      contiguous_sum = contiguous_sum + checksum
    end if
  end do

  contiguous_elapsed_ms = contiguous_elapsed_ms / real(repetitions, real64)
  strided_elapsed_ms = strided_elapsed_ms / real(repetitions, real64)

  print '(A)', 'Language: Fortran (column-major array layout)'
  print '(A,I0,A,I0,A)', 'Array: ', matrix_side, ' x ', matrix_side, &
      ' double-precision values (~32 MiB)'
  print '(A)', 'Base address (values(1,1)): '
  write(*, '(A,Z0)') '  0x', base_address
  print '(A)', 'Byte offsets from base (rows are i, columns are j):'
  write(*, '(A)', advance='no') '             '
  do layout_j = 1, 3
    write(*, '(3X,A,I0)', advance='no') 'j=', layout_j
  end do
  write(*, *)
  do layout_i = 1, 3
    write(*, '(A,I0)', advance='no') '  i=', layout_i
    do layout_j = 1, 3
      cell_address = transfer(c_loc(values(layout_i, layout_j)), 0_c_intptr_t)
      write(*, '(3X,I8)', advance='no') cell_address - base_address
    end do
    write(*, *)
  end do
  print '(A)', 'First elements in increasing-address order:'
  write(*, '(A,I0,A)', advance='no') &
      '  values(1,1) -> values(2,1) -> values(3,1) -> ... -> values(', &
      matrix_side
  write(*, '(A)', advance='no') ',1) -> values(1,2)'
  write(*, *)

  print '(A,I0,A)', 'Average of ', repetitions, ' alternating runs:'
  print '(A,F10.3,A)', '  contiguous access (inner index i): ', &
      contiguous_elapsed_ms, ' ms'
  print '(A,F10.3,A)', '  strided access (inner index j):    ', &
      strided_elapsed_ms, ' ms'

  if (contiguous_elapsed_ms > 0.0_real64) then
    print '(A,F10.3,A,F8.2,A)', &
        '  difference (strided - contiguous): ', &
        strided_elapsed_ms - contiguous_elapsed_ms, ' ms (', &
        strided_elapsed_ms / contiguous_elapsed_ms, 'x)'
  end if

  if (abs(contiguous_sum - strided_sum) > 1.0e-9_c_double) then
    error stop 'The two access patterns produced different checksums'
  end if
  print '(A,F16.1)', '  checksum per run (both patterns): ', &
      contiguous_sum / real(repetitions, c_double)

contains

  subroutine fill_matrix(data)
    real(c_double), intent(out), volatile :: data(:, :)
    integer :: i, j

    do j = 1, size(data, 2)
      do i = 1, size(data, 1)
        data(i, j) = real(mod(i + 3 * j, 1000), c_double)
      end do
    end do
  end subroutine fill_matrix

  subroutine measure_contiguous(data, rate, elapsed_ms, total)
    real(c_double), volatile :: data(:, :)
    integer(int64), intent(in) :: rate
    real(real64), intent(inout) :: elapsed_ms
    real(c_double), intent(out) :: total
    integer(int64) :: start_tick, end_tick
    integer :: i, j

    call system_clock(count=start_tick)
    total = 0.0_c_double
    do j = 1, size(data, 2)
      do i = 1, size(data, 1)
        total = total + data(i, j)
      end do
    end do
    call system_clock(count=end_tick)
    elapsed_ms = elapsed_ms + &
        real(end_tick - start_tick, real64) * 1000.0_real64 / real(rate, real64)
  end subroutine measure_contiguous

  subroutine measure_strided(data, rate, elapsed_ms, total)
    real(c_double), volatile :: data(:, :)
    integer(int64), intent(in) :: rate
    real(real64), intent(inout) :: elapsed_ms
    real(c_double), intent(out) :: total
    integer(int64) :: start_tick, end_tick
    integer :: i, j

    call system_clock(count=start_tick)
    total = 0.0_c_double
    do i = 1, size(data, 1)
      do j = 1, size(data, 2)
        total = total + data(i, j)
      end do
    end do
    call system_clock(count=end_tick)
    elapsed_ms = elapsed_ms + &
        real(end_tick - start_tick, real64) * 1000.0_real64 / real(rate, real64)
  end subroutine measure_strided

end program cache_2d_demo
