/* cat example_file

9.ox
...........................
....o......................
............o..............
...........................
....o......................
...............o...........
...........................
......o..............o.....
..o.......o................ 
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

typedef struct s_info
{
	int w;
	int h;
	
	char open;
	char obj;
	char market;

	char** map;
	//int** m;?

} t_info;

typedef enum 
{
	false,
	true
} bool;

#define ERROR "Error: Invalid Map\n"

int ft_min(int a, int b, int c)
{
	int min;

	min = a;
	if (b < min)
		min = b;
	if (c < min)
		min = c;

	return min;
}

void bsq(t_info *info)
{
	int **dp;
	int y, x;

	int bestSize = 0;
	int bestY = 0;
	int bestX = 0;

	dp = (int**)malloc(info->h * sizeof(int *));
	for (y = 0; y < info->h; ++y)
		dp[y] = (int *)malloc(info->w * sizeof(int));

	for (y = 0; y < info->h; ++y)
	{
		for (x = 0; x < info->w; ++x)
		{
			if (info->map[y][x] == info->obj)
				dp[y][x] = 0;
			else if (y == 0 || x == 0)
				dp[y][x] = 1;
			else
				dp[y][x] = ft_min(dp[y][x - 1], dp[y - 1][x], dp[y - 1][x - 1]) + 1;

			if (dp[y][x] > bestSize)
			{
				bestSize = dp[y][x];
				bestY = y - bestSize + 1;
				bestX = x - bestSize + 1;
			}
		}
	}

	for (y = bestY; y < bestY + bestSize; ++y)
		for (x = bestX; x < bestX + bestSize; ++x)
			info->map[y][x] = info->market;


	for (y = 0; y < info->h; ++y)
		free(dp[y]);
	free(dp);
}

void free_map(t_info *info, int rows)
{
	if(!info->map)
		return;

	for (int y = 0; y < rows; ++y)
	{
		if (info->map[y])
		{
			free(info->map[y]);
			info->map[y] = NULL;
		}
	}
	free(info->map);
	info->map = NULL;

}

size_t	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

bool	parse(FILE *fp, t_info *info)
{
	char*	line;
	size_t	len;
	size_t	n;
	int		x;

	line = NULL;
	len = 0;

	// First line
	if(getline(&line, &len, fp) == -1)
		return (free(line), false);

	n = ft_strlen(line);

	if (n < 5 || line[n - 1] != '\n')
		return (free(line), false);

	info->open = line[n - 4];
	info->obj = line[n - 3];
	info->market = line[n - 2];

	if (info->open == info->obj
		|| info->open == info->market
		|| info->obj == info->market)
		return (free(line), false);

	line[n - 4] = '\0';

	info->h = 0;
	for (x = 0; x < (int)n - 4; ++x)
	{
		if (line[x] < '0' || line[x] > '9')
			return (free(line), false);

		info->h *= 10 + (line[x] - '0');
	}


	if (info->h <= 0)
		return (free(line), false);



	// Map

	info->map = (char **)malloc(info->h * sizeof(char *));
	if (!info->map)
		return (free(line), false);

	for (int y = 0; y < info->h; ++y)
	{
		if(getline(&line, &len, fp) == -1)
			return (free(line), free_map(info, y), false);

		n = ft_strlen(line);

		if (n == 0 || line[n - 1] != '\n')
			return (free(line), free_map(info, y), false);

		line[n - 1] = '\0';

		if (y == 0)
			info->w = strlen(line);
		else if ((int)strlen(line) != info->w)
			return (free(line), free_map(info, y), false);

		info->map[y] = (char *)malloc((info->w + 1) * sizeof(char));
		if (!info->map[y])
			return (free(line), free_map(info, y), false);

		
		for (x = 0; x < info->w; ++x)
			info->map[y][x] = line[x];
		info->map[y][x] = '\0';

		for (x = 0; x < info->w; ++x)
		{
			if (info->map[y][x] != info->open
				&& info->map[y][x] != info->obj)
					return (free(line), free_map(info, y), false);
		}
	}

	if(getline(&line, &len, fp) == -1)
		return (free(line), free_map(info, info->h), false);

	free(line);
	return (true);
}




int main(int argc, char** argv)
{
	FILE *fp;
	t_info info;

	if (argc > 2)
	{
		printf("Error: Too many arguments\n");
		return 1;
	}

	if (argc == 2)
		fp = fopen(argv[1], "r");
	else
		fp = stdin;

	if (!fp)
	{
		printf("Error: cannot open file\n");
		return (1);
	}


	info.map = NULL;

	if (!parse(fp, &info))
	{
		printf(ERROR);
		if (fp != stdin)
			fclose(fp);
		return (1);
	}


	if (fp != stdin)
		fclose(fp);

	bsq(&info);

	for (int y = 0; y < info.h; y++)
		printf("%s\n", info.map[y]);

	free_map(&info, info.h);


	return 0;
}