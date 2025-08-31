#include <stdio.h>
#include <assert.h>
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define BAR_SIZE 4
#define P1_UP 'a'
#define P1_DOWN 's'
#define P2_UP 'j'
#define P2_DOWN 'k'
#define CHARACTER '|'
#define BALL 'o'
#define VICTORY_MSG "Victory of player: "

static int p1_y, p2_y;

static int bar_xpos = (WIDTH/2) - BAR_SIZE;
static int bar_ypos = HEIGHT - 1;
static int ball_xpos = WIDTH/2;
static int ball_ypos = HEIGHT/2;
static int ball_vx = -1;
static int ball_vy = 1;

static char pixels[HEIGHT * WIDTH];

void update_pixels() {
  for (int i = 0; i < HEIGHT; i++) {
     for (int j = 0; j < WIDTH; j++) {
       pixels[i* WIDTH + j] = ' ';
     }
  }

  for (int i = 0; i < BAR_SIZE; i++) pixels[WIDTH*(i+p1_y) ] = CHARACTER; 

  for (int i = 0; i < BAR_SIZE; i++) pixels[WIDTH*(i+p2_y)+ WIDTH - 1 ] = CHARACTER; 
  
  pixels[ball_ypos * WIDTH + ball_xpos] = BALL;
}

void draw_screen(WINDOW* main_win) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      mvwaddch(main_win, i, j,  pixels[i * WIDTH + j]);
    }
  }

}

int update_ball_position() {
  if (pixels[WIDTH * (ball_ypos + ball_vy) + (ball_xpos + ball_vx)] == CHARACTER) {
    int multiplex = 1; 

    int random = rand();  

    if( random < RAND_MAX/2) multiplex = -1;

    ball_vy= (ball_vy)*(multiplex);
    ball_vx= (ball_vx)*(-1);
    return 0;
  }

  if (ball_xpos + ball_vx > WIDTH - 1) {
    return 1;
  }

  if (ball_xpos + ball_vx == 0) {
    return 2;
  }

  if (ball_ypos + ball_vy >= HEIGHT)  {
    ball_vy= (ball_vy)*(-1);
    return 0;
  }

  if (ball_ypos + ball_vy < 0) ball_vy = (ball_vy)*(-1);
 
  return 0;
}

int main() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  int rows, cols;
  getmaxyx(stdscr, rows, cols);

  WINDOW* main_win = newwin(HEIGHT, WIDTH, 0, 0);

  wtimeout(main_win, 100);

  int quit = 0;

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      pixels[i * WIDTH + j] = ' ';
    }
  }

  while (!quit) {
    update_pixels();
    draw_screen(main_win);
    int pv =update_ball_position();

    if (pv) {
      mvwprintw(main_win, HEIGHT/3, (WIDTH / 2) - (strlen(VICTORY_MSG)/2), VICTORY_MSG"%d", pv);
      wrefresh(main_win);
      break;
    }

    wrefresh(main_win);

    int chr = wgetch(main_win);  

    if (chr == 'q') {
      quit = 1;
    }

    if (chr == P1_UP) {
      if (p1_y + BAR_SIZE < HEIGHT) p1_y++;      
    } else if (chr == P1_DOWN) {
      if (p1_y > 0) p1_y--;      
    }

    if (chr == P2_UP) {
      if (p2_y + BAR_SIZE < HEIGHT) p2_y++;      
    } else if (chr == P2_DOWN) {
      if (p2_y > 0) p2_y--;      
    }
    ball_xpos+=(ball_vx);
    ball_ypos+=(ball_vy);
    wclear(main_win);
  }

  while (!quit) {
    int ch = wgetch(main_win);  
    if (ch == 'q') {
      endwin();
      return 1;
    } 
  }

  endwin();
  return 0;
}
