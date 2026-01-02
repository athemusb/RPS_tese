#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <gsl/gsl_rng.h>

#define Nx 500
#define Ny 500
#define pm 0.6
#define pp (1-pm)/2
#define pr (1-pm)/2
#define NG 5000
#define NS 3
#define NF 250
#define r (double)NG/NF

const double mp[NS*NS]= {0.0, 1.0, 0.0,\
		   	 0.0, 0.0, 1.0,\
			 1.0, 0.0, 0.0};
