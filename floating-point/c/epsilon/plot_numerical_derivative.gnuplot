set terminal svg size 1280,800 enhanced font "sans,18" background rgb "#ffffff"
set output "numerical_derivative_sin.svg"

set datafile separator comma
set datafile columnheaders
set logscale xy
set format x "%.0e"
set format y "%.0e"
set tics font "sans,16" scale 1.2
set border linewidth 1.5
set grid xtics ytics linecolor rgb "#cccccc" linewidth 1
set key outside bottom center horizontal font "sans,14" spacing 1.2 samplen 2
set title "Forward-difference error: float vs double" font "sans,22"
set xlabel "Step size h" font "sans,18" offset 0,-1
set ylabel "Absolute error" font "sans,18" offset -1,0

set style line 1 linecolor rgb "#0072B2" dashtype 1 linewidth 3 pointtype 7 pointsize 1.5
set style line 2 linecolor rgb "#0072B2" dashtype 2 linewidth 3 pointtype 5 pointsize 1.5
set style line 3 linecolor rgb "#D55E00" dashtype 1 linewidth 3 pointtype 9 pointsize 1.5
set style line 4 linecolor rgb "#D55E00" dashtype 2 linewidth 3 pointtype 11 pointsize 1.5

plot "numerical_derivative_sin.csv" using 1:2 with linespoints linestyle 1 title "sin(x), double", "numerical_derivative_sin.csv" using 1:4 with linespoints linestyle 2 title "sin(x), float", "numerical_derivative_sin.csv" using 1:3 with linespoints linestyle 3 title "f(x)=x, double", "numerical_derivative_sin.csv" using 1:5 with linespoints linestyle 4 title "f(x)=x, float"
