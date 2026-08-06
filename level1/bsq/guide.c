 /*
4o.x
xxx.o -> 11110
xxx.o -> 12220
xxx.. -> 12331
..o.. -> 12011
..... -> 11112
*/


struct s_m
{
	char **map; // - > int **
	int h;
	int w;
	
	char open;
	char obs;
	char market;
}

s_m parse(){

}

int min(int a, int b, int c){ return (min(a,b,c) + 1);}


void bsq(s_m *m)
{
	for ()
	{
		for ()
			if (valAtual > maiorValor)
				save i j valor
	}

	for (int t_i = maiorValor t_i >= 0 )
	{
		for (int t_j = maiorValor t_j >= 0 )
		{
			map[i- t_i][j - t_j] = market
		}
	}
}

/*
int	parse_map(FILE *fp, t_info *info)
{
	char	*line;
	size_t	len;
	ssize_t	n;
	int		i;

	line = NULL;
	len = 0;

	// ---------- first line ---------- 

	if (getline(&line, &len, fp) == -1)
		return (free(line), 0);

	n = strlen(line);

	if (n < 5 || line[n - 1] != '\n')
		return (free(line), 0);

	info->market = line[n - 2];
	info->obj = line[n - 3];
	info->open = line[n - 4];

	if (info->open == info->obj
		|| info->open == info->market
		|| info->obj == info->market)
		return (free(line), 0);

	line[n - 4] = '\0';
	info->h = atoi(line);

	if (info->h <= 0)
		return (free(line), 0);

	info->map = malloc(sizeof(char *) * info->h);

	// ---------- map ---------- 

	for (i = 0; i < info->h; i++)
	{
		if (getline(&line, &len, fp) == -1)
			return (free(line), 0);

		n = strlen(line);

		if (n == 0 || line[n - 1] != '\n')
			return (free(line), 0);

		line[n - 1] = '\0';

		if (i == 0)
			info->w = strlen(line);
		else if ((int)strlen(line) != info->w)
			return (free(line), 0);

		info->map[i] = malloc(info->w + 1);
		strcpy(info->map[i], line);

		for (int j = 0; j < info->w; j++)
		{
			if (info->map[i][j] != info->open
				&& info->map[i][j] != info->obj)
				return (free(line), 0);
		}
	}

	free(line);
	return (1);
}

int	main(int argc, char **argv)
{
	FILE	*fp;
	t_info	info;
	int		i;

	if (argc == 2)
		fp = fopen(argv[1], "r");
	else
		fp = stdin;

	if (!fp)
	{
		printf("Error: cannot open file\n");
		return (1);
	}

	if (!parse_map(fp, &info))
	{
		printf("Error: invalid map\n");
		if (fp != stdin)
			fclose(fp);
		return (1);
	}

	if (fp != stdin)
		fclose(fp);

	bsq(&info);

	for (i = 0; i < info.h; i++)
	{
		printf("%s\n", info.map[i]);
		free(info.map[i]);
	}
	free(info.map);

	return (0);
}

*/

 /*
4o.x
xxx.o -> 11110
xxx.o -> 12220
xxx.. -> 12331
..o.. -> 12011
..... -> 11112
*/