
set terminal postscript eps enhanced
set output "E_graph.eps"
 
set title "loss" 
set xlabel "noise %"
set ylabel "loss"
 
set key top right
 
set xrange [0.5:5.5]
set xtics ("10" 1, "20" 2, "30" 3, "40" 4, "50" 5)
 
plot \
    "E_ae.dat"    using 1:2 with linespoints title "AE"    lt 1 lw 2 pt 5
