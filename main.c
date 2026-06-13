#include <ncurses.h>
#include <stdlib.h>
#include <sys/time.h>

typedef struct {
  int y;
  int x;
} position;

typedef struct {
  position pos;
  char ch;
  bool is_sand;
  bool is_water;
} entity;

#define AREA_HEIGHT 20
#define AREA_WIDTH 40

#define MAX_ENTITIES 99
entity* ent_arr[MAX_ENTITIES];
int entity_counter = 0;

enum { CURSOR, SAND, WATER };

entity* create_entity(position init_pos, char character, int type) {
  entity* new_entity = malloc(sizeof(entity));
  new_entity->pos.y = init_pos.y;
  new_entity->pos.x = init_pos.x;
  new_entity->ch = character;
  new_entity->is_sand = true ? type == SAND : false;
  new_entity->is_water = true ? type == WATER : false;
  if (entity_counter < MAX_ENTITIES) {
    ent_arr[entity_counter] = new_entity; 
    entity_counter++;
  }
  return new_entity;
}

bool will_collide(int y, int x, char target[], int arr_size) {
  chtype data = mvinch(y, x);
  char char_out = data & A_CHARTEXT;
  for (int i = 0; i < arr_size; i++) if (char_out == target[i]) return true;
  return false;
}

void handle_input(int input, entity* target) {
  int y = target->pos.y;
  int x = target->pos.x;
  char target_arr[] = { '#' };
  int size = sizeof(target_arr)/sizeof(target_arr[0]);
  switch(input) {
    case 'h':
      if (!will_collide(y, --x, target_arr, size)) target->pos.x--;
      break;
    case 'j':
      if (!will_collide(++y, x, target_arr, size)) target->pos.y++;
      break;
    case 'k':
      if (!will_collide(--y, x, target_arr, size)) target->pos.y--;
      break;
    case 'l':
      if (!will_collide(y, ++x, target_arr, size)) target->pos.x++;
      break;
    case 's':
      if (!will_collide(y, x, target_arr, size)) create_entity(target->pos, 'O', SAND);
      break;
    case 'w':
      if (!will_collide(y, x, target_arr, size)) create_entity(target->pos, '~', WATER);
      break;
    default:
      break;
  }
}

void handle_entity_physics() {
  for (int i = 0; i < entity_counter; i++) {
    if (ent_arr[i]->is_sand == false && ent_arr[i]->is_water == false) continue;
    int y = ent_arr[i]->pos.y;
    int x = ent_arr[i]->pos.x;
    char target_arr[] = { '#', '0', '~' };
    int size = sizeof(target_arr)/sizeof(target_arr[0]);
    if (!will_collide(y + 1, x, target_arr, size)) {
      ent_arr[i]->pos.y++;
    } else if (!will_collide(y + 1, x + 1, target_arr, size)){
      ent_arr[i]->pos.y++;
      ent_arr[i]->pos.x++;
    } else if (!will_collide(y + 1, x - 1, target_arr, size)){
      ent_arr[i]->pos.y++;
      ent_arr[i]->pos.x--;
    } else if (ent_arr[i]->is_water){
      if (!will_collide(y, x+1, target_arr, size)) {
        ent_arr[i]->pos.x++;
      } else if (!will_collide(y, x - 1, target_arr, size)) {
        ent_arr[i]->pos.x--;
      }
    } else {
      ent_arr[i]->ch = '0';
      ent_arr[i]->is_sand = false;
    }
  }
}

void build_play_area(int height, int width) {
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (y == 0 || y == height-1) mvaddch(y, x, '#');
      if (x == 0 || x == width-1) mvaddch(y, x, '#');
    }
  }
}

int main(void) {
  initscr();
  noecho();
  curs_set(0);

  int input_ch;
  position start_pos = { AREA_HEIGHT/2, AREA_WIDTH/2 };
  entity* cursor = create_entity(start_pos, 'X', CURSOR);

  while (true) {
    input_ch = getch();
    if (input_ch == 'q') break;
    handle_input(input_ch, cursor);
    clear(); 
    build_play_area(AREA_HEIGHT, AREA_WIDTH);
    for (int i = 0; i < entity_counter; i++) {
      mvaddch(ent_arr[i]->pos.y, ent_arr[i]->pos.x, ent_arr[i]->ch);
    }
    handle_entity_physics();
  }
  for (int i = 0; i < sizeof(ent_arr)/sizeof(ent_arr[0]); i++) free(ent_arr[i]);
  endwin();
  return 0;
}
