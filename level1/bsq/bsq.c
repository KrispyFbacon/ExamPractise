#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

typedef struct s_m
{
	int h;
	int w;

	char open;
	char obs;
	char market;

	char **map; // -> int
	int	 **m;
} t_m;

#define ERROR "Error: invalid map \n"

t_m* parse(char* path)
{
	if (!path)
		return NULL;

	FILE* file = fopen(path, "r");
	if (!file)
	{
		fputs(ERROR, stdout);
		exit (1);
	}

	return ()

}

int main(int argc, char** argv)
{
	t_m bsq;

	if (argc != 2)
	{
		fputs("Error: Needs at least 1 parameters\n", stdout);
		return 1;
	}

	t_m info = parse(argv[1]);
	
	return 1;
}