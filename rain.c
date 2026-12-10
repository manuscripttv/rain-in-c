#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

enum { GREEN = 1, WHITE }; // colour pairs
int width, height;         // screen size
char *letters;             // random letter for every cell on the screen
int *head;                 // for eachncol: the row of its drops head
int *length;               // for each col: how long the drops tail is
int *speed;                // for each col: moves every 1st, 2nd or 3rd frame

// the letter at (x,y)
#define LETTER(x, y) letters[(y) * width + (x)]

char random_letter(void) { return '!' + rand() % 94; }

void new_drop(int x) { // a new drop for col x, starting above the screen
  head[x] = -(rand() % height);
  length[x] = 5 + rand() % (height / 2);
  speed[x] = 1 + rand() % 3;
}

void step(int frame) {
  for (int x = 0; x < width; x++) {
    if (frame % speed[x] == 0)
      head[x]++;
    if (head[x] - length[x] > height) // the drop is off the bottom
      new_drop(x);
  }
  for (int i = 0; i < width; i++) // a few letters change each frame
    LETTER(rand() % width, rand() % height) = random_letter();
}

void draw(void) {
  erase();
  for (int x = 0; x < width; x++) {
    int tail = head[x] - length[x]; // top end of the drop
    for (int y = tail; y <= head[x]; y++) {
      if (y < 0 || y >= height)
        continue;
      int look = COLOR_PAIR(GREEN) | A_BOLD; // the young half is bright
      if (y == head[x])
        look = COLOR_PAIR(WHITE) | A_BOLD; // head is white
      else if (y < tail + length[x] / 2)
        look = COLOR_PAIR(GREEN) | A_DIM; // old hald fades
      mvaddch(y, x, LETTER(x, y) | look);
    }
  }
  refresh();
}

int main(void) {
  initscr();
  cbreak();
  noecho();
  curs_set(0);
  timeout(50); // frame rate
  start_color();
  use_default_colors();
  init_pair(GREEN, COLOR_GREEN, -1);
  init_pair(WHITE, COLOR_WHITE, -1);
  srand(time(NULL));
  getmaxyx(stdscr, height, width);
  letters = malloc(width * height);
  head = malloc(width * sizeof(int));
  length = malloc(width * sizeof(int));
  speed = malloc(width * sizeof(int));
  for (int i = 0; i < width * height; i++)
    letters[i] = random_letter();
  for (int x = 0; x < width; x++)
    new_drop(x);
  int frame = 0;
  while (getch() != 'q') {
    step(frame++);
    draw();
  }
  endwin();
  free(letters);
  free(head);
  free(length);
  free(speed);
  return 0;
}
