#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>

typedef struct cvor {
	char* oznaka;
}Cvor;

typedef struct red {
	int* clan;
	int n;
}Red;
typedef struct reds {
	char** clan;
	int n;
}Reds;

Reds* staviS(Reds* red, char* c)
{
	red->n++;
	red->clan = realloc(red->clan, red->n * sizeof(char*));
	red->clan[red->n - 1] = malloc((strlen(c) + 1) * sizeof(char));
	strcpy(red->clan[red->n - 1], c);
	red->clan[red->n - 1][strlen(c)] = '\0';
	return red;
}

char* skiniS(Reds* red)
{
	char* c;
	c = malloc((strlen(red->clan[0]) + 1) * sizeof(char));
	strcpy(c, red->clan[0]);
	for (int i = 0; i < red->n - 1; i++)
	{
		red->clan[i] = realloc(red->clan[i], (strlen(red->clan[i + 1]) + 1) * sizeof(char));
		strcpy(red->clan[i], red->clan[i + 1]);
	}
	if (red->n != 0)
	{
		free(red->clan[(red->n) - 1]);
		red->n = red->n - 1;
		red->clan = realloc(red->clan, red->n * sizeof(char*));
	}
	else
	{
		free(red->clan);
		red->clan = NULL;
	}
	return c;
}

Red* stavi(Red* red, int s)
{
	red->n++;
	red->clan = realloc(red->clan, red->n * sizeof(int));
	red->clan[red->n - 1] = s;
	return red;
}

int skini(Red* red)
{
	int s = red->clan[0];
	red->n--;
	for (int i = 0; i < red->n; i++)
		red->clan[i] = red->clan[i + 1];
	if (red->n == 0)
	{
		free(red->clan);
		red->clan = NULL;
	}
	else
		red->clan = realloc(red->clan, red->n * sizeof(int));
	return s;
}

int** matsus(int n)
{
	int** a;
	a = malloc(n * sizeof(int*));
	for (int i = 0; i < n; i++)
	{
		a[i] = malloc(n * sizeof(int));
		for (int j = 0; j < n; j++)
			a[i][j] = 0;
	}
	return a;
}

int** dodajcvor(int** mat, int* n)
{
	*n = *n + 1;
	mat = realloc(mat, *n * sizeof(int*));
	mat[*n - 1] = NULL;
	for (int i = 0; i < *n; i++)
	{
		mat[i] = realloc(mat[i], *n * sizeof(int));
		mat[i][*n - 1] = mat[i][*n - 2];
		mat[i][*n - 2] = 0;
	}
	for (int i = 0; i < *n; i++)
	{
		mat[*n - 1][i] = mat[*n - 2][i];
		mat[*n - 2][i] = 0;
	}
	return mat;
}

char* napravistring(int i)
{
	char* oz;
	char* deo;
	int j = i / 27;
	deo = malloc((j + 1) * sizeof(char));
	oz = malloc((j + 2) * sizeof(char));
	if (i % 26 == 0)
		oz[0] = 'Z';
	else if (i % 26 == 24)
		oz[0] = '@';
	else if (i % 26 == 25)
		oz[0] = '#';
	else oz[0] = 'A' + (i % 26) - 1;
	for (int z = 0; z < j; z++)
	{
		deo[z] = 'A';
	}
	deo[j] = '\0';
	if (j > 0) oz[1] = '\0';
	strcat(oz, deo);
	oz[j + 1] = '\0';
	free(deo);
	return oz;
}

int** uklonicvor(int** mat, int* n, char* c)
{
	int poz;
	if (c[0] == 'X' || c[0] == 'Y')
	{
		printf("Dati cvor predstavlja ili pocetak ili kraj i on mora da postoji da bi mogla da se zapocne igra!");
		return mat;
	}
	int s = strlen(c);
	if (c[0] == 'Z')
		poz = (s - 1) * 26 + 26;
	else if (c[0] == '@')
		poz = (s - 1) * 26 + 24;
	else if (c[0] == '#')
		poz = (s - 1) * 26 + 25;
	else poz = (s - 1) * 26 + c[0] - 'A' + 1;
	if (poz >= *n - 1)
	{
		printf("Cvor sa datom oznakom ne postoji");
		return mat;
	}
	printf("\n");
	for (int i = 0; i < *n; i++)
	{
		if (i == 0)
			printf("  X ");
		else if (i == *n - 1)
			printf("Y");
		else if (i == poz)
		{
			char* oz;
			oz = napravistring(i);
			printf("\033[0;31m");
			printf("%s ", oz);
			printf("\033[0m");
			free(oz);
		}
		else
		{
			char* oz;
			oz = napravistring(i);
			printf("%s ", oz);
			free(oz);
		}
	}
	printf("\n");
	for (int i = 0; i < *n; i++)
	{
		if (i == 0)
			printf("X ");
		else if (i == *n - 1)
			printf("Y ");
		else if (i == poz)
		{
			char* oz;
			oz = napravistring(i);
			printf("\033[0;31m");
			printf("%s ", oz);
			printf("\033[0m");
			free(oz);
		}
		else
		{
			char* oz;
			oz = napravistring(i);
			printf("%s ", oz);
			free(oz);
		}
		for (int j = 0; j < *n; j++)
			if (i == poz || j == poz)
			{
				printf("\033[0;31m");
				printf("%d ", mat[i][j]);
				printf("\033[0m");
			}
			else printf("%d ", mat[i][j]);
		printf("\n");
	}
	for (int i = poz; i < *n - 1; i++)
		for (int j = 0; j < *n; j++)
			mat[i][j] = mat[i + 1][j];
	for (int j = poz; j < *n - 1; j++)
		for (int i = 0; i < *n; i++)
			mat[i][j] = mat[i][j + 1];
	for (int i = 0; i < *n; i++)
		mat[i] = realloc(mat[i], (*n - 1) * sizeof(int));
	mat = realloc(mat, (*n - 1) * sizeof(int*));
	*n = *n - 1;
	return mat;
}

int** dodajgranu(int** mat, char* a, char* b, int n)
{
	int poz1, poz2;
	if (!strcmp(a, "X")) poz1 = 0;
	if (!strcmp(b, "X")) poz2 = 0;
	if (!strcmp(a, "Y"))poz1 = n - 1;
	if (!strcmp(b, "Y"))poz2 = n - 1;
	if (strcmp(a, "X") && strcmp(a, "Y"))
	{
		int s = strlen(a);
		if (a[0] == 'Z')
			poz1 = (s - 1) * 26 + 26;
		else if (a[0] == '@')
			poz1 = (s - 1) * 26 + 24;
		else if (a[0] == '#')
			poz1 = (s - 1) * 26 + 25;
		else poz1 = (s - 1) * 26 + a[0] - 'A' + 1;
	}
	if (strcmp(b, "X") && strcmp(b, "Y"))
	{
		int s = strlen(b);
		if (b[0] == 'Z')
			poz2 = (s - 1) * 26 + 26;
		else if (b[0] == '@')
			poz2 = (s - 1) * 26 + 24;
		else if (b[0] == '#')
			poz2 = (s - 1) * 26 + 25;
		else poz2 = (s - 1) * 26 + b[0] - 'A' + 1;
	}
	if (poz1 >= n || poz2 >= n)
	{
		printf("Ne postoji dati cvor u grafu");
		return mat;
	}
	mat[poz1][poz2] = 1;
	return mat;
}

int** uklonigranu(int** mat, char* a, char* b, int n)
{
	int poz1, poz2;
	if (!strcmp(a, "X")) poz1 = 0;
	if (!strcmp(b, "X")) poz2 = 0;
	if (!strcmp(a, "Y"))poz1 = n - 1;
	if (!strcmp(b, "Y"))poz2 = n - 1;
	if (strcmp(a, "X") && strcmp(a, "Y"))
	{
		int s = strlen(a);
		if (a[0] == 'Z')
			poz1 = (s - 1) * 26 + 26;
		else if (a[0] == '@')
			poz1 = (s - 1) * 26 + 24;
		else if (a[0] == '#')
			poz1 = (s - 1) * 26 + 25;
		else poz1 = (s - 1) * 26 + a[0] - 'A' + 1;
	}
	if (strcmp(b, "X") && strcmp(b, "Y"))
	{
		int s = strlen(b);
		if (b[0] == 'Z')
			poz2 = (s - 1) * 26 + 26;
		else if (b[0] == '@')
			poz2 = (s - 1) * 26 + 24;
		else if (b[0] == '#')
			poz2 = (s - 1) * 26 + 25;
		else poz2 = (s - 1) * 26 + b[0] - 'A' + 1;
	}
	if (poz1 >= n || poz2 >= n)
	{
		printf("Ne postoji dati cvor u grafu");
		return mat;
	}
	mat[poz1][poz2] = 0;
	return mat;
}

void ispismat(int** mat, int n)
{
	for (int i = 0; i < n; i++)
	{
		if (i == 0)
			printf("  X ");
		else if (i == n - 1)
			printf("Y");
		else
		{
			char* oz;
			oz = napravistring(i);
			printf("%s ", oz);
			free(oz);
		}
	}
	printf("\n");
	for (int i = 0; i < n; i++)
	{
		if (i == 0)
			printf("X ");
		else if (i == n - 1)
			printf("Y ");
		else
		{
			char* oz;
			oz = napravistring(i);
			printf("%s ", oz);
			free(oz);
		}
		for (int j = 0; j < n; j++)
			printf("%d ", mat[i][j]);
		printf("\n");
	}
}

int** brisimat(int** mat, int n)
{
	for (int i = 0; i < n; i++)
	{
		free(mat[i]);
		mat[i] = NULL;
	}
	free(mat);
	return NULL;
}

int nadjimin(int** mat, int n)
{
	Red* red = malloc(sizeof(Red));
	red->clan = NULL;
	red->n = 0;
	int* v;
	int* l;
	v = malloc(n * sizeof(int));
	l = malloc(n * sizeof(int));
	for (int i = 0; i < n; i++)
	{
		v[i] = 0;
		l[i] = 0;
	}
	red = stavi(red, 0);
	while (red->n != 0)
	{
		int poz;
		poz = skini(red);
		for (int i = 0; i < n; i++)
		{
			if (mat[poz][i] == 1)
				if (v[i] != 1)
				{
					v[i] = 1;
					if (i != poz)
						l[i] = l[poz] + 1;
					red = stavi(red, i);
				}
		}

	}
	return l[n - 1];
}

char** nadjiputM(int** mat, int n, int min, Cvor** graf)
{
	Red* red = malloc(sizeof(Red));
	red->clan = NULL;
	red->n = 0;
	Reds* reds = malloc(sizeof(Reds));
	reds->clan = NULL;
	reds->n = 0;
	Red* redl = malloc(sizeof(Red));
	redl->clan = NULL;
	redl->n = 0;
	char* put;
	put = malloc(2 * sizeof(char));
	strcpy(put, graf[0]->oznaka);
	put = realloc(put, 100 * sizeof(char));
	int* v;
	v = malloc(n * sizeof(int));
	for (int i = 0; i < n; i++)
	{
		v[i] = 0;
	}
	red = stavi(red, 0);
	redl = stavi(redl, 0);
	reds = staviS(reds, put);
	int vel = strlen(put);
	char* last;
	char** putevi = NULL;
	int brput = 0;
	last = put;
	while (red->n != 0)
	{
		int poz, pot;
		poz = skini(red);
		pot = skini(redl);
		put = skiniS(reds);
		for (int i = 0; i < n; i++)
		{
			if (mat[poz][i] == 1)
				if (i == n - 1)
				{
					if (pot + 1 == min)
					{
						put = realloc(put, (strlen(put) + strlen(graf[i]->oznaka) + 4) * sizeof(char));
						strcat(put, "-->");
						strcat(put, graf[i]->oznaka);
						vel = strlen(put);
						put = realloc(put, (vel + 1) * sizeof(char));
						put[vel] = '\0';
						brput++;
						putevi = realloc(putevi, (brput + 1) * sizeof(char*));
						putevi[brput - 1] = malloc((strlen(put) + 1) * sizeof(char));
						strcpy(putevi[brput - 1], put);
						putevi[brput] = NULL;
					}
				}
				else if ((v[i] != 1 || strcmp(last, put)) && pot < min)
				{
					v[i] = 1;
					int pomt = pot + 1;
					char* pom = malloc((strlen(put) + 1) * sizeof(char));
					strcpy(pom, put);
					pom = realloc(pom, (strlen(put) + strlen(graf[i]->oznaka) + 4) * sizeof(char));
					strcat(pom, "-->");
					strcat(pom, graf[i]->oznaka);
					red = stavi(red, i);
					redl = stavi(redl, pomt);
					reds = staviS(reds, pom);
				}
		}
		last = put;
	}
	return putevi;
}

char** nadjiputS(int** mat, int n, Cvor** graf, int* min)
{
	int p = 0;
	for (int i = 0; i < n; i++)
		if (mat[i][n - 1] == 1)
			p = 1;
	if (p == 0)
	{
		*min = 1000;
		return NULL;
	}
	*min = 0;
	Red* red = malloc(sizeof(Red));
	red->clan = NULL;
	red->n = 0;
	Reds* reds = malloc(sizeof(Reds));
	reds->clan = NULL;
	reds->n = 0;
	Red* redl = malloc(sizeof(Red));
	redl->clan = NULL;
	redl->n = 0;
	char* put;
	put = malloc(2 * sizeof(char));
	strcpy(put, graf[0]->oznaka);
	put = realloc(put, 100 * sizeof(char));
	int* v;
	v = malloc(n * sizeof(int));
	int* k = malloc(n * sizeof(int));
	int** pret = calloc(n, sizeof(int*));
	for (int i = 0; i < n; i++)
		pret[i] = calloc(n, sizeof(int));
	for (int i = 0; i < n; i++)
	{
		v[i] = 0;
		k[i] = -1;
	}
	red = stavi(red, 0);
	reds = staviS(reds, put);
	redl = stavi(redl, 0);
	int vel;
	int brput = 0;
	int korak = 1;
	char* last;
	int t = 0;
	last = put;
	while (red->n != 0)
	{
		int poz;
		int pot;
		if (t == 1) break;
		poz = skini(red);
		put = skiniS(reds);
		pot = skini(redl);
		if (strlen(put) != strlen(last))
			korak = (korak + 1) % 2;
		if (korak == 1)
			for (int i = 0; i < n; i++)
				if (mat[poz][i] == 1)
				{
					if (i == n - 1)
					{
						*min = pot + 1;
						t = 1;
						break;
					}
					else if (v[i] != 1 || k[i] != korak || pret[i][poz] != 1)
					{
						v[i] = 1;
						pret[i][poz] = 1;
						int pomt;
						pomt = pot + 1;
						k[i] = korak;
						char* pom = malloc((strlen(put) + 1) * sizeof(char));
						strcpy(pom, put);
						pom = realloc(pom, (strlen(put) + strlen(graf[i]->oznaka) + 4) * sizeof(char));
						strcat(pom, "-->");
						strcat(pom, graf[i]->oznaka);
						pom[strlen(pom)] = '\0';
						red = stavi(red, i);
						redl = stavi(redl, pomt);
						reds = staviS(reds, pom);
					}
				}
		if (korak == 0)
		{
			for (int i = 0; i < n; i++)
			{
				if (mat[poz][i] == 1)
					for (int j = 0; j < n; j++)
						if (mat[i][j] == 1)
							if (v[j] != 1 || k[j] != korak || pret[j][i] != 1)
							{
								v[j] = 1;
								v[i] = 1;
								pret[j][i] = 1;
								pret[i][poz] = 1;
								int pomt;
								pomt = pot + 1;
								k[j] = korak;
								char* pom = malloc((strlen(put) + 1) * sizeof(char));
								strcpy(pom, put);
								pom = realloc(pom, (strlen(pom) + strlen(graf[i]->oznaka) + 5) * sizeof(char));
								strcat(pom, "-->(");
								strcat(pom, graf[i]->oznaka);
								pom = realloc(pom, (strlen(pom) + strlen(graf[j]->oznaka) + 5) * sizeof(char));
								strcat(pom, "-->");
								strcat(pom, graf[j]->oznaka);
								strcat(pom, ")");
								pom[strlen(pom)] = '\0';
								if (j == n - 1)
								{
									*min = pomt;
									t = 1;
									break;
								}
								else
								{
									red = stavi(red, j);
									redl = stavi(redl, pomt);
									reds = staviS(reds, pom);
								}

							}
			}
		}
		last = put;
	}
	if (*min == 0)
	{
		*min = 1000;
		return NULL;
	}
	free(red->clan);
	red->clan = NULL;
	red->n = 0;
	free(redl->clan);
	redl->clan = NULL;
	redl->n = 0;
	for (int i = 0; i < red->n; i++)
		free(reds->clan[i]);
	free(reds->clan);
	reds->clan = NULL;
	for (int i = 0; i < n; i++)
		free(pret[i]);
	for (int i = 0; i < n; i++)
		pret[i] = calloc(n, sizeof(int));
	for (int i = 0; i < n; i++)
	{
		v[i] = 0;
		k[i] = -1;
	}
	reds->n = 0;
	free(put);
	put = malloc(2 * sizeof(char));
	strcpy(put, graf[0]->oznaka);
	red = stavi(red, 0);
	redl = stavi(redl, 0);
	reds = staviS(reds, put);
	vel = strlen(put);
	brput = 0;
	korak = 1;
	char** putevi = NULL;
	last = put;
	while (red->n != 0)
	{
		int poz;
		int pot;
		poz = skini(red);
		pot = skini(redl);
		put = skiniS(reds);
		if (strlen(last) != strlen(put))
			korak = (korak + 1) % 2;
		if (korak == 1)
		{
			for (int i = 0; i < n; i++)
			{
				if (mat[poz][i] == 1)
					if (i == n - 1)
					{
						if (pot + 1 <= *min)
						{
							*min = pot + 1;
							char* pom = malloc((strlen(put) + strlen(graf[i]->oznaka) + 4) * sizeof(char));
							strcpy(pom, put);
							strcat(pom, "-->");
							strcat(pom, graf[i]->oznaka);
							vel = strlen(pom);
							pom = realloc(pom, (vel + 1) * sizeof(char));
							pom[vel] = '\0';
							brput++;
							putevi = realloc(putevi, (brput + 1) * sizeof(char*));
							putevi[brput - 1] = malloc((strlen(pom) + 1) * sizeof(char));
							strcpy(putevi[brput - 1], pom);
							putevi[brput] = NULL;
						}
					}
					else if ((v[i] != 1 || k[i] != korak || strcmp(last, put) || pret[i][poz] != 1) && pot <= *min)
					{
						v[i] = 1;
						pret[i][poz] = 1;
						int pomt;
						pomt = pot + 1;
						k[i] = korak;
						char* pom = malloc((strlen(put) + 1) * sizeof(char));
						strcpy(pom, put);
						pom = realloc(pom, (strlen(put) + strlen(graf[i]->oznaka) + 4) * sizeof(char));
						strcat(pom, "-->");
						strcat(pom, graf[i]->oznaka);
						pom[strlen(pom)] = '\0';
						red = stavi(red, i);
						redl = stavi(redl, pomt);
						reds = staviS(reds, pom);
					}
			}
		}
		if (korak == 0)
		{
			for (int i = 0; i < n; i++)
			{
				if (mat[poz][i] == 1)
					for (int j = 0; j < n; j++)
						if (mat[i][j] == 1)
							if ((v[j] != 1 || k[j] != korak || pret[j][i] != 1 || strcmp(last, put)) && pot <= *min)
							{
								if (i != n - 1)
									v[i] = 1;
								if (j != n - 1)
									v[j] = 1;
								int pomt;
								pomt = pot + 1;
								pret[j][i] = 1;
								pret[i][poz] = 1;
								k[j] = korak;
								char* pom = malloc((strlen(put) + 1) * sizeof(char));
								strcpy(pom, put);
								pom = realloc(pom, (strlen(pom) + strlen(graf[i]->oznaka) + 5) * sizeof(char));
								strcat(pom, "-->(");
								strcat(pom, graf[i]->oznaka);
								pom = realloc(pom, (strlen(pom) + strlen(graf[j]->oznaka) + 5) * sizeof(char));
								strcat(pom, "-->");
								strcat(pom, graf[j]->oznaka);
								strcat(pom, ")");
								pom[strlen(pom)] = '\0';
								if (j == n - 1)
									if (pomt <= *min)
									{
										*min = pomt;
										brput++;
										putevi = realloc(putevi, (brput + 1) * sizeof(char*));
										putevi[brput - 1] = malloc((strlen(pom) + 1) * sizeof(char));
										strcpy(putevi[brput - 1], pom);
										putevi[brput] = NULL;
									}
									else free(pom);
								else
								{
									red = stavi(red, j);
									redl = stavi(redl, pomt);
									reds = staviS(reds, pom);
								}

							}
			}
		}
		last = put;
	}
	return putevi;
}

int main()
{
	int** mat = NULL;
	int n;
	char* a, * b;
	Cvor** graf;
	time_t t1 = time(NULL);
	srand(time(0));
	while (1)
	{
		int op;
		printf("U ovom programu postoje sledece opcije:\n");
		printf("1.Kreiranje matrice susednosti\n");
		printf("2.Dodavanje cvora u graf\n");
		printf("3.Uklanjanje cvora iz grafa\n");
		printf("4.Dodavanje grane u graf\n");
		printf("5.Uklanjanje grane iz grafa\n");
		printf("6.Ispis matrice susednosti\n");
		printf("7.Brisanje grafa(matrice susednosti) iz memorije\n");
		printf("8.Zapocnite igru\n");
		printf("0.Izlaz\n");
		scanf("%d", &op);
		switch (op)
		{
		case 1:
			printf("Ukoliko hocete da testirate PRIMER 1 ukucajte 0\nUkoliko hocete da testirate PRIMER 2 ukucajte 1\n");
			printf("Ukoliko hocete RANDOM matricu ukucajte 2\nUkoliko hocete praznu matricu unesite broj redova(kolona) veci od 2\n");
			scanf("%d", &n);
			if (n < 0)
			{
				printf("Neispravan unos!\n");
				break;
			}
			if (n == 0)
			{
				n = 6;
				mat = matsus(n);
				mat[0][1] = 1;
				mat[1][5] = 1;
				mat[1][3] = 1;
				mat[3][4] = 1;
				mat[4][2] = 1;
				mat[2][0] = 1;
				mat[2][5] = 1;
				mat[5][4] = 1;
			}
			else if (n == 1)
			{
				n = 6;
				mat = matsus(n);
				mat[0][1] = 1;
				mat[1][3] = 1;
				mat[3][5] = 1;
				mat[4][2] = 1;
				mat[2][3] = 1;
				mat[2][0] = 1;
				mat[5][4] = 1;
			}
			else if (n == 2)
			{
				printf("Unesite broj elemenata grafa\n");
				scanf("%d", &n);
				mat = matsus(n);
				for (int i = 0; i < n; i++)
					for (int j = 0; j < n; j++)
					{
						mat[i][j] = rand() % 2;
						if (i == 0) mat[i][n - 1] = 0;
						if (i == j)mat[i][j] = 0;
					}
			}
			else mat = matsus(n);
			break;
		case 2:
			if (mat == NULL)
			{
				printf("Ne postoji matrica\n");
				break;
			}
			mat = dodajcvor(mat, &n);
			printf("Cvor je uspesno dodat, stavljen je na pretposlednje mesto u matrici i data mu je odgovarajuca oznaka\n");
			break;
		case 3:
			if (mat == NULL)
			{
				printf("Ne postoji matrica\n");
				break;
			}
			printf("Unesite oznaku cvora koga zelite da uklonite iz grafa:\n");
			a = malloc(100 * sizeof(char));
			scanf("%s", a);
			int vel = strlen(a);
			a = realloc(a, (vel + 1) * sizeof(char));
			a[vel] = '\0';
			mat = uklonicvor(mat, &n, a);
			free(a);
			break;
		case 4:
			if (mat == NULL)
			{
				printf("Ne postoji matrica\n");
				break;
			}
			printf("Unesite oznake cvorova izmedju kojih hocete da napravite granu:\n");
			a = malloc(100 * sizeof(char));
			b = malloc(100 * sizeof(char));
			scanf("%s %s", a, b);
			vel = strlen(a);
			a = realloc(a, (vel + 1) * sizeof(char));
			a[vel] = '\0';
			vel = strlen(b);
			b = realloc(b, (vel + 1) * sizeof(char));
			b[vel] = '\0';
			mat = dodajgranu(mat, a, b, n);
			break;
		case 5:
			if (mat == NULL)
			{
				printf("Ne postoji matrica\n");
				break;
			}
			printf("Unesite oznake cvorova izmedju kojih hocete da uklonite granu:\n");
			a = malloc(100 * sizeof(char));
			b = malloc(100 * sizeof(char));
			scanf("%s %s", a, b);
			vel = strlen(a);
			a = realloc(a, (vel + 1) * sizeof(char));
			a[vel] = '\0';
			vel = strlen(b);
			b = realloc(b, (vel + 1) * sizeof(char));
			b[vel] = '\0';
			mat = uklonigranu(mat, a, b, n);
			break;
		case 6:
			if (mat == NULL)
			{
				printf("Ne postoji matrica\n");
				break;
			}
			printf("Matrica susednosti izgleda ovako:\n");
			ispismat(mat, n);
			break;
		case 7:
			mat = brisimat(mat, n);
			break;
		case 8:
			graf = malloc(n * sizeof(Cvor*));
			for (int i = 0; i < n; i++)
			{
				graf[i] = malloc(sizeof(Cvor));
				if (i == 0)
				{
					graf[i]->oznaka = malloc(2 * sizeof(char));
					graf[i]->oznaka[0] = 'X';
					graf[i]->oznaka[1] = '\0';
				}
				else if (i == n - 1)
				{
					graf[i]->oznaka = malloc(2 * sizeof(char));
					graf[i]->oznaka[0] = 'Y';
					graf[i]->oznaka[1] = '\0';
				}
				else graf[i]->oznaka = napravistring(i);
			}
			int min2 = 0;
			char** put1;
			char** put2;
			int min1 = nadjimin(mat, n);
			put1 = nadjiputM(mat, n, min1, graf);
			put2 = nadjiputS(mat, n, graf, &min2);
			int i = 0;
			int p = 0;
			int m = 0;
			if (put2 != NULL)
			{
				while (put2[0][i] != '\0')
				{
					if (put2[0][i] == '>')p++;
					if (put2[0][i] == '(')m++;
					i++;
				}
				p = p - m;
				min2 = p;
			}
			else min2 = 1000;
			if (min1 == 0 && min2 == 1000)
				printf("Ni Maja ni Sanja ne mogu da dodju do cilja!\n");
			else if (min1 == 0)
				printf("Maja ne moze da dodje do cilja! Sanja je pobedila! Sanjin broj poteza je %d\n", min2);
			else if (min2 == 1000)
				printf("Sanja ne moze da dodje do cilja! Maja je pobedila! Majin broj poteza je %d\n", min1);
			else if (min1 == min2)
				printf("I Sanja i Maja su stigle do cilja za isti broj poteza! Njihov broj poteza je %d\n", min1);
			else if (min1 < min2)
				printf("Maja je pobedila! Majin broj poteza je %d, a Sanjin broj poteza je %d\n", min1, min2);
			else
				printf("Sanja je pobedila! Majin broj poteza je %d, a Sanjin broj poteza je %d\n", min1, min2);
			printf("Majini potezi:\n");
			while (put1 != NULL && *put1 != NULL)
			{
				printf("%s\n", *put1);
				put1++;
			}
			printf("Sanjini potezi:\n");
			while (put2 != NULL && *put2 != NULL)
			{
				printf("%s\n", *put2);
				put2++;
			}
			break;
		case 0:
			return(0);
		}
	}
}