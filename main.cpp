#define _USE_MATH_DEFINES
#include<math.h>
#include<stdio.h>
#include<string.h>

extern "C" {
#include"./SDL2-2.0.10/include/SDL.h"
#include"./SDL2-2.0.10/include/SDL_main.h"
}

#define SCREEN_WIDTH	640
#define SCREEN_HEIGHT	480
#define sp 2
// narysowanie napisu txt na powierzchni screen, zaczynaj¹c od punktu (x, y)
// charset to bitmapa 128x128 zawieraj¹ca znaki
void DrawString(SDL_Surface *screen, int x, int y, const char *text, SDL_Surface *charset) {
	int px, py, c;
	SDL_Rect s, d;
	s.w = 8;
	s.h = 8;
	d.w = 8;
	d.h = 8;
	while(*text) {
		c = *text & 255;
		px = (c % 16) * 8;
		py = (c / 16) * 8;
		s.x = px;
		s.y = py;
		d.x = x;
		d.y = y;
		SDL_BlitSurface(charset, &s, screen, &d);
		x += 8;
		text++;
		};
	};
// narysowanie na ekranie screen powierzchni sprite w punkcie (x, y)
// (x, y) to punkt œrodka obrazka sprite na ekranie
void DrawSurface(SDL_Surface *screen, SDL_Surface *sprite, int x, int y) {
	SDL_Rect dest;
	dest.x = x - sprite->w / 2;
	dest.y = y - sprite->h / 2;
	dest.w = sprite->w;
	dest.h = sprite->h;
	SDL_BlitSurface(sprite, NULL, screen, &dest);
	};
// rysowanie pojedynczego pixela
void DrawPixel(SDL_Surface *surface, int x, int y, Uint32 color) {
	int bpp = surface->format->BytesPerPixel;
	Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * bpp;
	*(Uint32 *)p = color;
	};
// rysowanie linii o d³ugoœci l w pionie (gdy dx = 0, dy = 1) 
void DrawLine(SDL_Surface *screen, int x, int y, int l, int dx, int dy, Uint32 color) {
	for(int i = 0; i < l; i++) {
		DrawPixel(screen, x, y, color);
		x += dx;
		y += dy;
		};
	};
// rysowanie prostok¹ta o d³ugoœci boków l i k
void DrawRectangle(SDL_Surface *screen, int x, int y, int l, int k, Uint32 outlineColor, Uint32 fillColor) {
	int i;
	DrawLine(screen, x, y, k, 0, 1, outlineColor);
	DrawLine(screen, x + l - 1, y, k, 0, 1, outlineColor);
	DrawLine(screen, x, y, l, 1, 0, outlineColor);
	DrawLine(screen, x, y + k - 1, l, 1, 0, outlineColor);
	for(i = y + 1; i < y + k - 1; i++)
		DrawLine(screen, x + 1, i, l - 2, 1, 0, fillColor);
	};

void ustawienia() {
	SDL_Event event;
	SDL_Surface* screen, * charset;
	SDL_Surface* ludzik;
	SDL_Surface* mapa1;
	SDL_Texture* scrtex;
	SDL_Window* window;
	SDL_Renderer* renderer;
}

void rysMap(char mapa[][640]) {
	for (int i = 0; i < 530; i++) {
		mapa[36][i + 110] = 's';
	}
	for (int i = 0; i < (640 - 377); i++) {
		mapa[148][i + 377] = 's';
	}
	for (int i = 0; i < 110; i++) {
		mapa[196][i + 287] = 's';
	}
	for (int i = 0; i < 359; i++) {
		mapa[254][i+1] = 's';
	}
	for (int i = 0; i < 533; i++) {
		mapa[340][i + 107] = 's';
	}
	for (int i = 0; i < 545; i++) {
		mapa[400][i+1] = 's';
	}
	for (int i = 0; i < 112; i++) {
		for (int j = 0; j <= 4; j ++) {
			mapa[36 + i][567 + j] = 'd';
		}
	}
	for (int i = 0; i < 48; i++) {
		for (int j = 0; j <= 4; j ++) {
			mapa[148 + i][387 + j] = 'd';
		}
	}
	for (int i = 0; i < 58; i++) {
		for (int j = 0; j <= 4; j ++) {
			mapa[196 + i][307 + j] = 'd';
		}
	}
	for (int i = 0; i < 86; i++) {
		for (int j = 0; j <= 4; j ++) {
			mapa[254 + i][151 + j] = 'd';
		}
	}
	for (int i = 0; i < 60; i++) {
		for (int j = 0; j <= 4; j ++) {
			mapa[340 + i][521 + j] = 'd';
		}
	}
	mapa[339][601] = 'o';
	mapa[253][31] = 'o';
	mapa[147][621] = 'o';
	mapa[35][130] = 'w';
}

void granie() {
	int lok[2]={9,400}, quit, ekran, t1, t2, tPkt=-1000, stan=0,liczn,stn=0,pkt=0,win=0;
	char txt[128];
	char mapa[430][640];
	rysMap(mapa);
	double delta,worldTime;
	SDL_Event event;
	SDL_Surface* screen, * charset;
	SDL_Surface* ludzik,*ludzikL,*ludzikP,*ludzikP2, * ludzikL2,*ludzikW1,*ludzikW2,*sol,*zwyc;
	SDL_Surface* mapa1;
	SDL_Texture* scrtex;
	SDL_Window* window;
	SDL_Renderer* renderer;
	ekran = SDL_CreateWindowAndRenderer(SCREEN_WIDTH, SCREEN_HEIGHT, 0, &window, &renderer);
	//ekran= SDL_CreateWindowAndRenderer(0, 0, SDL_WINDOW_FULLSCREEN_DESKTOP, &window, &renderer);
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	SDL_RenderSetLogicalSize(renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_SetWindowTitle(window, "krzkacz PP2");
	SDL_ShowCursor(SDL_DISABLE);
	screen = SDL_CreateRGBSurface(0, SCREEN_WIDTH, SCREEN_HEIGHT, 32,
		0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
	scrtex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		SCREEN_WIDTH, SCREEN_HEIGHT);
	charset = SDL_LoadBMP("./cs8x8.bmp");
	SDL_SetColorKey(charset, true, 0x000000);
	ludzik = SDL_LoadBMP("./hooded.bmp");
	ludzikL = SDL_LoadBMP("./hoodedBL.bmp");
	ludzikP = SDL_LoadBMP("./hoodedBP.bmp");
	ludzikP2 = SDL_LoadBMP("./hoodedBP2.bmp");
	ludzikL2 = SDL_LoadBMP("./hoodedBL2.bmp");
	ludzikW1 = SDL_LoadBMP("./hoodedW1.bmp");
	ludzikW2 = SDL_LoadBMP("./hoodedW2.bmp");
	zwyc= SDL_LoadBMP("./end.bmp");
	sol = SDL_LoadBMP("./sol.bmp");
	mapa1 = SDL_LoadBMP("./mapaG1.bmp");
	int czarny = SDL_MapRGB(screen->format, 0x00, 0x00, 0x00);
	int zielony = SDL_MapRGB(screen->format, 0x00, 0xFF, 0x00);
	int czerwony = SDL_MapRGB(screen->format, 0xFF, 0x00, 0x00);
	int niebieski = SDL_MapRGB(screen->format, 0x11, 0x11, 0xCC);

	t1 = SDL_GetTicks();
	quit = 0;
	worldTime = 0;
	while (!quit) {
		if (win == 0) {
			t2 = SDL_GetTicks();
			delta = (t2 - t1) * 0.001;
			t1 = t2;
			worldTime += delta;
			SDL_FillRect(screen, NULL, czarny);
			DrawSurface(screen, mapa1, 320, 220);
			sprintf_s(txt, "czas trwania gry %.0lf s, lok: %d,%d, pkt: %d", worldTime, lok[0], lok[1], pkt);
			DrawString(screen, 0, 0, txt, charset);
			sprintf_s(txt, "Esc - wyjscie, n - nowa gra");
			DrawString(screen, 0, 10, txt, charset);
			switch (stan) {
			case 0:
				DrawSurface(screen, ludzik, lok[0], lok[1]);
				break;
			case 1:
				DrawSurface(screen, ludzikP, lok[0], lok[1]);
				break;
			case 2:
				DrawSurface(screen, ludzikL, lok[0], lok[1]);
				break;
			case 3:
				DrawSurface(screen, ludzikP2, lok[0], lok[1]);
				break;
			case 4:
				DrawSurface(screen, ludzikL2, lok[0], lok[1]);
				break;
			case 5:
				DrawSurface(screen, ludzikW1, lok[0], lok[1]);
				break;
			case 6:
				DrawSurface(screen, ludzikW2, lok[0], lok[1]);
				break;
			}
			for (int i = 0; i < 430; i++) {
				for (int j = 0; j < 680; j++) {
					//if (mapa[i][j] == 's' || mapa[i][j] == 'd')DrawPixel(screen, j, i, zielony);
					//if (mapa[i][j] == 'w')DrawPixel(screen, j, i, czerwony);
					if (mapa[i][j] == 'o') {
						if (lok[0] == j && lok[1] == i + 1) {
							mapa[i][j] = 'x';
							pkt += 100;
							tPkt = t2;
						}
						DrawSurface(screen, sol, j, i + 3);
					}
				}
			}
			if (t2 - tPkt < 1000) {
				sprintf_s(txt, "+100");
				DrawString(screen, lok[0] - 16, lok[1] - 30, txt, charset);
			}
			if (lok[1] == 36 && lok[0] == 131) {
				DrawSurface(screen, zwyc, 320, 210);
				win = 1;
			}
		}
		SDL_UpdateTexture(scrtex, NULL, screen->pixels, screen->pitch);
		SDL_RenderCopy(renderer, scrtex, NULL, NULL);
		SDL_RenderPresent(renderer);
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_KEYDOWN:
				if (event.key.keysym.sym == SDLK_ESCAPE) quit = 1;
				else if (event.key.keysym.sym == 'n') {
					lok[0] = 9;
					lok[1] = 400;
					worldTime = 0;
					rysMap(mapa);
					pkt = 0;
					win = 0;
				}
				else if (event.key.keysym.sym == SDLK_UP) {
					if (mapa[lok[1]-1][lok[0]] == 'd') {
						if (t2 - stn < 100) {
							stan = 5;
						}
						else if (t2 - stn < 200) {
							stan = 6;
						}
						else {
							stn = t2;
						}
						lok[1] -= sp;
					}
				}
				else if (event.key.keysym.sym == SDLK_DOWN) {
					if (mapa[lok[1]+1][lok[0]] == 'd') {
						if (t2 - stn < 100) {
							stan = 5;
						}
						else if (t2 - stn < 200) {
							stan = 6;
						}
						else {
							stn = t2;
						}
						lok[1] += sp;
					}
				}
				else if (event.key.keysym.sym == SDLK_RIGHT) {
					if (mapa[lok[1]][lok[0]+1] == 's' || mapa[lok[1]][lok[0] + 1] == 'd') {
						if (t2 - stn < 100) {
							stan = 1;
						}
						else if (t2 - stn < 200) {
							stan = 3;
						}
						else {
							stn = t2;
						}
						lok[0] += sp;
					}
				}
				else if (event.key.keysym.sym == SDLK_LEFT)
					if (mapa[lok[1]][lok[0]-1] == 's' || mapa[lok[1]][lok[0] - 1] == 'd') {
						if (t2 - stn < 100) {
							stan = 2;
						}
						else if (t2 - stn < 200) {
							stan = 4;
						}
						else {
							stn = t2;
						}
						lok[0] -= sp;
					}
				break;
			case SDL_KEYUP:
				stan = 0;
				break;
			case SDL_QUIT:
				quit = 1;
				break;
			};
		};
	};

	SDL_FreeSurface(charset);
	SDL_FreeSurface(screen);
	SDL_DestroyTexture(scrtex);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();
}
// main
#ifdef __cplusplus
extern "C"
#endif
int main(int argc, char **argv) {
	int g = 1;
	granie();
	return 0;
	};
