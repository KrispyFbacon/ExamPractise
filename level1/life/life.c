#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"

typedef enum
{
	false,
	true
} bool;



int main(int argc, char* argv[])
{
	if (argc != 4)
		return 1;

	int width = atoi(argv[1]);
	int height = atoi(argv[2]);
	int iter = atoi(argv[3]);
	int board[height][width];


	int x;
	int y;

	for (y = 0; y < height; ++y)
		for (x = 0; x < width; ++x)
			board[y][x] = 0;

	x = 0;
	y = 0;
	bool draw = false;
	char c;

	// First loop
	while (read(0, &c, 1) > 0)
	{
		if (c == 'w' && y > 0)
			--y;
		else if (c == 's' && y < height - 1 )
			++y;
		else if (c == 'd' && x < width - 1)
			++x;
		else if (c == 'a' && x > 0)
			--x;
		else if (c == 'x')
			draw = !draw;

		if (draw)
			board[y][x] = 1;

	}


	// Iterators
	int new[height][width];
	for (int it = 0; it < iter; ++it)
	{
		for (y = 0; y < height; ++y)
		{
			for (x = 0; x < width; ++x)
			{
				int n = 0;
				for (int yy = -1; yy <= 1; ++yy)
					for (int xx = -1; xx <= 1; ++xx)
						if ((xx || yy) 
							&& y + yy >= 0 && y + yy < height
							&& x + xx >= 0 && x + xx < width)
								n += board[y + yy][x + xx];
				
				if (board[y][x] && (n == 2 || n == 3))
					new[y][x] = 1;
				else if (board[y][x] == 0 &&  n == 3)
					new[y][x] = 1;
				else
					new[y][x] = 0;
			}
		}

		for (int i = 0; i < height; ++i)
			for (int j = 0; j < width; ++j)
				board[i][j] = new[i][j];
	}


	// Draw
	for (y = 0; y < height; ++y)
	{
		for (x = 0; x < width; ++x)
			putchar(board[y][x] ? 'O' : ' ');
		putchar('\n');
	}
}