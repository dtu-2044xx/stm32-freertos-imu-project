#include "ansi.h"
#include <string.h>

void fgcolor(uint8_t foreground)
{
	/*  Value      foreground     Value     foreground
	 ------------------------------------------------
	 0        Black            8       Dark Gray
	 1        Red              9       Light Red
	 2        Green           10       Light Green
	 3        Brown           11       Yellow
	 4        Blue            12       Light Blue
	 5        Purple          13       Light Purple
	 6        Cyan            14       Light Cyan
	 7        Light Gray      15       White
	 */
	uint8_t type = 22; // normal text
	if (foreground > 7)
	{
		type = 1; // bold text
		foreground -= 8;
	}
	printf("%c[%d;%dm", ESC, type, foreground + 30);
}

void bgcolor(uint8_t background)
{
	/* IMPORTANT:   When you first use this function you cannot get back to true white background in HyperTerminal.
	 Why is that? Because ANSI does not support true white background (ANSI white is gray to most human eyes).
	 The designers of HyperTerminal, however, preferred black text on white background, which is why
	 the colors are initially like that, but when the background color is first changed there is no
	 way comming back.
	 Hint:        Use resetbgcolor(); clrscr(); to force HyperTerminal into gray text on black background.

	 Value      Color
	 ------------------
	 0        Black
	 1        Red
	 2        Green
	 3        Brown
	 4        Blue
	 5        Purple
	 6        Cyan
	 7        Gray
	 */
	printf("%c[%dm", ESC, background + 40);
}

void color(uint8_t foreground, uint8_t background)
{
	// combination of fgcolor() and bgcolor() - uses less bandwidth
	uint8_t type = 22; // normal text
	if (foreground > 7)
	{
		type = 1; // bold text
		foreground -= 8;
	}
	printf("%c[%d;%d;%dm", ESC, type, foreground + 30, background + 40);
}

void resetbgcolor()
{
	// gray on black text, no underline, no blink, no reverse
	printf("%c[m", ESC);
}

void clrscr()
{
	// First set cursor position to upper left corner with ESC[H
	// Then ESC[J is used to clear the entire screen
	printf("%c[H%c[J", ESC, ESC);
}

void clreol()
{
	printf("%c[K", ESC);
}

void gotoxy(uint8_t x, uint8_t y)
{
	printf("%c[%d;%dH", ESC, y, x);
}

void underline(uint8_t on)
{
	if (on)
	{
		printf("%c[4m", ESC);
	}
	else
	{
		printf("%c[24m", ESC);
	}
}

void blink(uint8_t on)
{
	if (on)
	{
		printf("%c[5m", ESC);
	}
	else
	{
		printf("%c[25m", ESC);
	}
}

void inverse(uint8_t on)
{
	if (on)
	{
		printf("%c[7m", ESC);
	}
	else
	{
		printf("%c[27m", ESC);
	}
}

void curUp()
{
	printf("%c[1A", ESC);
}

void curDown()
{
	printf("%c[1B", ESC);
}

void curRight()
{
	printf("%c[1C", ESC);
}

void curLeft()
{
	printf("%c[1D", ESC);
}

void window(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, char *title, uint8_t style)
{
	// Safety checks
	// x1/y1 must not be greater or equal to x2/y2
	if (x1 >= x2 || y1 >= y2)
	{
		printf("x1 or y1 is greater or equal to x2 or y2\n");
		return;
	}
	// The window width must be equal or larger than the title width + 10 (2 drawing lines and 3 spaces on either side of the title)
	int windowWidth = x2 - x1;
	int titleLength = strlen(title);
	if (windowWidth < titleLength + 10)
	{
		printf("The window width is too small\nNeed %d got %d\n",
			   titleLength + 10, windowWidth);
		return;
	}
	int windowHeight = y2 - y1;

	// Define the frame symbols based on the chosen style
	uint8_t upLeftCor;
	uint8_t titleLeft;
	uint8_t titleRight;
	uint8_t upRightCor;
	uint8_t vertBar;
	uint8_t downLeftCor;
	uint8_t horiBar;
	uint8_t downRightCor;

	if (style == 0 || style < 0 || style > 1)
	{
		upLeftCor = 218;
		titleLeft = 180;
		titleRight = 195;
		upRightCor = 191;
		vertBar = 179;
		downLeftCor = 192;
		horiBar = 196;
		downRightCor = 217;
	}
	else
	{
		upLeftCor = 201;
		titleLeft = 185;
		titleRight = 204;
		upRightCor = 187;
		vertBar = 186;
		downLeftCor = 200;
		horiBar = 205;
		downRightCor = 188;
	}

	// Draw the header
	gotoxy(x1, y1);
	printf("%c%c", upLeftCor, titleLeft);
	inverse(1);
	printf("   %s", title);
	int remainingHeader = windowWidth - 2 - 3 - titleLength - 2;
	for (int c = 0; c < remainingHeader; c++)
		printf(" ");
	inverse(0);
	printf("%c%c\n", titleRight, upRightCor);

	// Draw the walls and fill the inside with colors
	for (int l = 0; l < windowHeight - 2; l++)
	{
		// Go to x1 column and draw vertical bar
		printf("%c[%dG%c", ESC, x1, vertBar);

		// Print spaces until x2 column, in order to have color inside the window
		int remainingHeader = windowWidth - 2;
		for (int c = 0; c < remainingHeader; c++)
			printf(" ");

		// Print vertical bar and go to next line
		printf("%c\n", vertBar);
	}

	// Draw the footer
	printf("%c[%dG%c", ESC, x1, downLeftCor);
	for (int c = 0; c < windowWidth - 2; c++)
		printf("%c", horiBar);
	printf("%c\n", downRightCor);
}
