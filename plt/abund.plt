#gnuplot abund.plt && pdflatex abund.tex && rm -f *.aux *.tex *.log

NG= ` sed -n "/#define NG / p" ../rps.h | cut -f3 -d" "`

set terminal tikz fulldoc size 8.4cm, 5.0cm

set output "abund.tex"
set yrange [0:0.5]
set xrange [0:NG]
set ytics 0 ,0.1
set xtics 0, NG/2
set xlabel 't'
set ylabel 'ρ'

plot "../abund.dat" u 0:1 w l lc rgb "#000000" t"",\
	 "../abund.dat" u 0:2 w l lc rgb "#a455ff" t"",\
	 "../abund.dat" u 0:3 w l lc rgb "#ffa455" t"",\
	 "../abund.dat" u 0:4 w l lc rgb "#55ffff" t"",\

unset output
