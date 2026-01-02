rps:
	@gcc -O3 -Wall src/rps.c -lgsl -lgslcblas -lm -o rps.out

clean:
	@rm -f dat/*.dat
	@rm -f *.out
	@rm -f abund.dat
	@rm -f plt/snaps/*.png
	@rm -f plt/*.log
	@rm -f plt/*.gz
	@rm -f plt/*.tex
	@rm -f plt/*.aux
