#include "../rps.h"

void abund(int t, int *phi);
void ic(const gsl_rng *rand, int *phi);
void op(int l, int *phi);

int main(int argc, char **argv){
	int i, j, t, ac, ps, tp, nb, gd, l=0;
	int *phi;
	double at, a0= r;


	phi= (int *) calloc(Nx*Ny, sizeof(int));

	gsl_rng_default_seed= (argc == 2) ? atoi(argv[1]) : time(NULL);
	gsl_rng *rand= gsl_rng_alloc(gsl_rng_taus);

	ic(rand, phi);
	op(l++, phi);

	for(t= 1; t<= NG; t++){
		gd= 0;
		while(gd < Nx*Ny){
			do{
				i= gsl_rng_uniform(rand)*Nx;
				j= gsl_rng_uniform(rand)*Ny;
				ac= i*Ny+j;
			}while(phi[ac] == 0);
			nb= gsl_rng_uniform(rand)*4;
			switch(nb){
				case 0:
					ps= i*Ny+(j+1)%Ny;
				break;
				case 1:
					ps= i*Ny+(j-1+Ny)%Ny;
				break;
				case 2:
					ps= ((i+1)%Nx)*Ny+j;
				break;
				default:
					ps= ((i-1+Nx)%Nx)*Ny+j;
			}
			at= gsl_rng_uniform(rand);
			if(at < pm){
//				mobilidade
				tp= phi[ac];
				phi[ac]= phi[ps];
				phi[ps]= tp;
				gd++;
			}else{
				if(at > pm && at < (pm+pp)){
//					predação
					if(phi[ps] != 0 && gsl_rng_uniform(rand) < mp[(phi[ac]-1)*3+(phi[ps]-1)]){
						phi[ps]= 0;
						gd++;
					}
				}else{
//					reprodução
					if(phi[ps] == 0){
						phi[ps]= phi[ac];
						gd++;
					}
				}
			}
		}
		if(t >= a0){
			printf("%d %d/%d\n", l, t, NG);
			a0+= r;
			op(l++, phi);
		}
		abund(t, phi);
	}

	free(phi);
	gsl_rng_free(rand);

	return 0;
}

void ic(const gsl_rng *rand, int *phi){
	int i;
	for(i= 0; i< Nx*Ny; i++){
		phi[i]= gsl_rng_uniform(rand)*4;
	}
}

void op(int l, int *phi){
	int i, j;
	char name[100];
	sprintf(name, "dat/phi-%d.dat", l);
	FILE *file= fopen(name, "w");
	for(i= 0; i< Nx; i++){
		for(j= 0; j< Ny; j++){
			fprintf(file, "%d ", phi[i*Ny+j]);
		}
		fprintf(file, "\n");
	}
	fclose(file);
}

void abund(int t, int *phi){
	double *count;
	int i, j;
	FILE *arq;
	arq= fopen("abund.dat", "a");
	count= (double *) calloc(4, sizeof(double));

	for(i = 0; i < Nx; i++){
		for(j = 0; j < Ny; j++){
			count[phi[i*Ny+j]] += 1;
		}
	}
	for (i = 0; i < NS+1; i++) {
		fprintf(arq, "%e ", count[i]/(Nx*Ny));
	}
	fprintf(arq, "\n");
	fclose(arq);
}
