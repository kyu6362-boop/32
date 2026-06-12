
set terminal postscript eps enhanced
set output "E_graph.eps"
 
set title "loss" 
set xlabel "noise %"
set ylabel "loss"
 
set key top right
 
set xrange [0.5:8.5]
set xtics ("1" 1, "2" 2, "3" 3, "4" 4, "5" 5,"6" 6,"7" 7, "8" 8)
 
plot \
    "E_ae.dat"    using 1:2 with linespoints title "AE"    lt 1 lw 2 pt 5
