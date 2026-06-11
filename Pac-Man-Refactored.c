/*
 * ============================================================
 *  PAC-MAN Console — Projeto MVC em C  [VERSAO APRIMORADA]
 * ============================================================
 */

#ifndef PACMAN_H
#define PACMAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#endif

/* ======================== CONSTANTES ======================== */

#define MAP_W       28
#define MAP_H       31
#define GHOSTS      4
#define FRAME_MS    113
#define POWER_TIME  120
#define START_LIVES 3
#define MAX_SCORES  100
#define CELL_W      2
#define OFFSET_X    2
#define OFFSET_Y    5
#define TUNNEL_ROW  14
#define INF         999999

/* ======================== CORES ======================== */

#define CLR_WALL        "\033[38;5;21m"
#define CLR_PELLET      "\033[38;5;230m"
#define CLR_POWER       "\033[38;5;226;1m"
#define CLR_DOOR        "\033[38;5;219m"
#define CLR_PACMAN      "\033[38;5;226;1m"
#define CLR_BLINKY      "\033[38;5;196;1m"
#define CLR_PINKY       "\033[38;5;213;1m"
#define CLR_INKY        "\033[38;5;51;1m"
#define CLR_CLYDE       "\033[38;5;214;1m"
#define CLR_VULN        "\033[38;5;27;1m"
#define CLR_VULN2       "\033[38;5;231;1m"
#define CLR_TITLE       "\033[38;5;226;1m"
#define CLR_SUBTITLE    "\033[38;5;229m"
#define CLR_SCORE       "\033[38;5;231;1m"
#define CLR_GREEN       "\033[38;5;118;1m"
#define CLR_CYAN        "\033[38;5;51m"
#define CLR_MAGENTA     "\033[38;5;213m"
#define CLR_ORANGE      "\033[38;5;214m"
#define CLR_DIM         "\033[38;5;243m"
#define CLR_PANEL_BORDER "\033[38;5;240m"
#define CLR_PANEL_HDR   "\033[38;5;69m"
#define CLR_READY       "\033[38;5;226;1m"
#define CLR_GAMEOVER    "\033[38;5;196;1m"
#define CLR_WIN_CLR     "\033[38;5;118;1m"
#define CLR_AUTO_TAG    "\033[38;5;118;1m"
#define CLR_RESET       "\033[0m"

/* ======================== ENUMS ======================== */

typedef enum {
    TILE_EMPTY = 0, TILE_WALL, TILE_PELLET, TILE_POWER, TILE_DOOR, TILE_TUNNEL
} TileType;

typedef enum {
    STATE_MENU, STATE_PLAYING, STATE_PAUSED, STATE_DYING,
    STATE_WIN, STATE_GAMEOVER, STATE_SCORES, STATE_HELP, STATE_QUIT,
    STATE_LEVEL_UP
} GameState;

/* ======================== ENTIDADES ======================== */

typedef struct { int x, y, dx, dy, start_x, start_y; } Entity;

typedef struct {
    Entity e;
    char symbol;
    int vulnerable, eaten, in_house, release_timer;
} Ghost;

/* ======================== ESTRUTURAS DE DADOS ======================== */

typedef struct BSTNode {
    int score; char name[16];
    struct BSTNode *left, *right;
} BSTNode;

typedef struct AVLNode {
    int key, value, height;
    struct AVLNode *left, *right;
} AVLNode;

typedef struct AdjNode {
    int vertex, weight;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    int num_vertices;
    AdjNode **adj_list;
    int *adj_matrix;
    int matrix_allocated;
} Graph;

typedef struct QueueNode { int data; struct QueueNode *next; } QueueNode;
typedef struct { QueueNode *front, *rear; int size; } Queue;
typedef struct { int vertex, dist; } HeapItem;
typedef struct { HeapItem *items; int size, capacity; } MinHeap;

/* ======================== GAME MODEL ======================== */

typedef struct {
    int grid[MAP_H][MAP_W];
    int pellets_left, total_pellets;
    Entity pacman;
    Ghost ghosts[GHOSTS];
    GameState state;
    int score, high_score, lives, level;
    int power_timer, ghost_eat_combo;
    int frame_count, ready_timer, death_anim;
    int running;
    int desired_dx, desired_dy;
    int current_dx, current_dy;
    BSTNode *score_tree;
    AVLNode *powerup_tree;
    Graph *maze_graph;
    int dijkstra_dist[MAP_H * MAP_W];
    int dijkstra_prev[MAP_H * MAP_W];
    int bfs_dist[MAP_H * MAP_W];
    int bfs_prev[MAP_H * MAP_W];
    int dfs_path[MAP_H * MAP_W];
    int dfs_path_len;
    int score_history[MAX_SCORES];
    int score_history_count;
    int auto_play;
    int auto_update_counter;
    char auto_status[64];
    int auto_pellets_eaten;
    int auto_ghosts_eaten;
    int bonus_timer, bonus_points, bonus_x, bonus_y;
    long long sort_times[7];
    int search_visited[MAP_H * MAP_W];
    int difficulty;
    int pepper_x, pepper_y, pepper_active, pepper_spawn_timer, pepper_effect_timer;
    int pending_extra_power, reward_selected;
    int menu_selected;
} GameModel;

/* ======================== PROTOTIPOS ======================== */

void model_init(GameModel *m);
void model_load_map(GameModel *m);
void model_reset_positions(GameModel *m);
void model_move_pacman(GameModel *m);
void model_move_ghosts(GameModel *m);
int  model_check_collisions(GameModel *m);
int  model_is_walkable(GameModel *m, int x, int y, int for_ghost);
void model_free(GameModel *m);
int  model_coord_to_vertex(int x, int y);
void model_vertex_to_coord(int v, int *x, int *y);

BSTNode* bst_insert(BSTNode *root, int score, const char *name);
void bst_inorder_rev(BSTNode *root, int *arr, char names[][16], int *count, int max);
int bst_count(BSTNode *root);
BSTNode* bst_min(BSTNode *root);
BSTNode* bst_remove(BSTNode *root, int score);
int bst_height(BSTNode *root);
void bst_free(BSTNode *root);

AVLNode* avl_insert(AVLNode *root, int key, int value);
int avl_height(AVLNode *node);
int avl_balance_factor(AVLNode *node);
void avl_free(AVLNode *root);

Graph* graph_create(int num_vertices);
void graph_build_from_map(Graph *g, int grid[MAP_H][MAP_W]);
void graph_free(Graph *g);

void view_init(void);
void view_cleanup(void);
void view_clear(void);
void view_draw_menu(GameModel *m);
void view_draw_map(GameModel *m);
void view_draw_entities(GameModel *m);
void view_erase_entities(GameModel *m);
void view_draw_hud(GameModel *m);
void view_draw_ready(void);
void view_draw_gameover(GameModel *m);
void view_draw_win(GameModel *m);
void view_draw_death_anim(GameModel *m, int frame);
void view_draw_scores(GameModel *m);
void view_draw_help(GameModel *m);
void view_draw_cell(GameModel *m, int x, int y);
void view_draw_bonus(GameModel *m);
void view_draw_level_up(GameModel *m);
void view_draw_continue(void);
void view_flush(void);

void controller_run(GameModel *m);
void controller_handle_input(GameModel *m);
void controller_update(GameModel *m);
void controller_menu_input(GameModel *m);
void controller_auto_play(GameModel *m);

void sleep_ms(int ms);
int kbhit_custom(void);
int getch_custom(void);
int manhattan(int x1, int y1, int x2, int y2);

#endif

/* ======================== UTILIDADES ======================== */

#ifdef _WIN32
void sleep_ms(int ms) { Sleep(ms); }
int kbhit_custom(void) { return _kbhit(); }
int getch_custom(void) { return _getch(); }
#else
void sleep_ms(int ms) { usleep(ms * 1000); }
int kbhit_custom(void) {
    struct termios oldt, newt;
    int ch, oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) { ungetc(ch, stdin); return 1; }
    return 0;
}
int getch_custom(void) { return getchar(); }
#endif

int manhattan(int x1, int y1, int x2, int y2) { return abs(x1-x2) + abs(y1-y2); }

/* ======================== VIEW HELPERS ======================== */

static void move_cursor(int x, int y) { printf("\033[%d;%dH", y + 1, x + 1); }
void view_clear(void) { printf("\033[2J\033[H"); }
void view_flush(void) { fflush(stdout); }

static void draw_box_thick(int col, int row, int w, int h) {
    move_cursor(col, row); printf("%s╔", CLR_WALL);
    for (int i = 0; i < w - 2; i++) printf("═"); printf("╗%s", CLR_RESET);
    for (int r = row + 1; r < row + h - 1; r++) {
        move_cursor(col, r); printf("%s║%s", CLR_WALL, CLR_RESET);
        move_cursor(col + w - 1, r); printf("%s║%s", CLR_WALL, CLR_RESET);
    }
    move_cursor(col, row + h - 1); printf("%s╚", CLR_WALL);
    for (int i = 0; i < w - 2; i++) printf("═"); printf("╝%s", CLR_RESET);
}

static void menu_item(int x, int y, int selected, const char *text, const char *hotkey) {
    move_cursor(x, y);
    if (selected) printf("%s▶ %s%s%s%s", CLR_TITLE, text, CLR_DIM, hotkey, CLR_RESET);
    else printf("%s  %s%s%s%s", CLR_DIM, text, CLR_DIM, hotkey, CLR_RESET);
}

static int g_use_emoji = 0;

/* ======================== MODEL GENERATION ======================== */

static const char *raw_map[MAP_H] = {
    "############################",
    "#............##............#",
    "#.####.#####.##.#####.####.#",
    "#o####.#####.##.#####.####o#",
    "#.####.#####.##.#####.####.#",
    "#..........................#",
    "#.####.##.########.##.####.#",
    "#.####.##.########.##.####.#",
    "#......##....##....##......#",
    "######.##### ## #####.######",
    "     #.##### ## #####.#     ",
    "     #.##          ##.#     ",
    "     #.## ###--### ##.#     ",
    "######.## #GGGGGG# ##.######",
    "T     .   #GGGGGG#   .     T",
    "######.## #GGGGGG# ##.######",
    "     #.## ######## ##.#     ",
    "     #.##          ##.#     ",
    "     #.## ######## ##.#     ",
    "######.## ######## ##.######",
    "#............##............#",
    "#.####.#####.##.#####.####.#",
    "#.####.#####.##.#####.####.#",
    "#o..##.......  .......##..o#",
    "###.##.##.########.##.##.###",
    "###.##.##.########.##.##.###",
    "#......##....##....##......#",
    "#.##########.##.##########.#",
    "#.##########.##.##########.#",
    "#..........................#",
    "############################"
};

static void model_generate_hard_maze(GameModel *m) {
    for (int y = 0; y < MAP_H; y++)
        for (int x = 0; x < MAP_W; x++)
            m->grid[y][x] = TILE_WALL;

    for (int y = 13; y <= 15; y++)
        for (int x = 11; x <= 16; x++) {
            m->grid[y][x] = TILE_EMPTY;
            if (y == 13 && (x == 13 || x == 14)) m->grid[y][x] = TILE_DOOR;
        }

    for (int x = 0; x < MAP_W; x++) {
        m->grid[TUNNEL_ROW][x] = TILE_EMPTY;
        if (x == 0 || x == MAP_W - 1) m->grid[TUNNEL_ROW][x] = TILE_TUNNEL;
    }

    for (int y = 1; y < MAP_H - 1; y += 2) {
        for (int x = 1; x < MAP_W / 2; x += 2) {
            m->grid[y][x] = TILE_EMPTY;
            int dirs[2][2] = {{0, 2}, {2, 0}};
            int d = rand() % 2;
            int nx = x + dirs[d][0], ny = y + dirs[d][1];
            if (nx < MAP_W / 2 && ny < MAP_H - 1) {
                m->grid[ny][nx] = TILE_EMPTY;
                m->grid[y + dirs[d][1] / 2][x + dirs[d][0] / 2] = TILE_EMPTY;
            }
        }
    }

    for (int y = 0; y < MAP_H; y++)
        for (int x = 0; x < MAP_W / 2; x++)
            m->grid[y][MAP_W - 1 - x] = m->grid[y][x];

    m->pellets_left = 0;
    m->total_pellets = 0;
    for (int y = 0; y < MAP_H; y++)
        for (int x = 0; x < MAP_W; x++)
            if (m->grid[y][x] == TILE_EMPTY) {
                m->grid[y][x] = TILE_PELLET;
                m->pellets_left++;
                m->total_pellets++;
            }

    int corners[4][2] = {{1,1}, {MAP_W-2,1}, {1,MAP_H-2}, {MAP_W-2,MAP_H-2}};
    for (int i = 0; i < 4; i++) {
        int cx = corners[i][0], cy = corners[i][1];
        if (m->grid[cy][cx] != TILE_WALL) m->grid[cy][cx] = TILE_POWER;
    }

    if (m->pending_extra_power) {
        int placed = 0;
        while (!placed) {
            int rx = rand() % MAP_W, ry = rand() % MAP_H;
            if (m->grid[ry][rx] == TILE_PELLET) { m->grid[ry][rx] = TILE_POWER; placed = 1; }
        }
        m->pending_extra_power = 0;
    }

    m->pacman.start_x = 14; m->pacman.start_y = 23;
    while (m->grid[m->pacman.start_y][m->pacman.start_x] == TILE_WALL) m->pacman.start_y--;
    m->pacman.x = m->pacman.start_x; m->pacman.y = m->pacman.start_y;
}

/* ======================== IMPLEMENTAÇÕES MÍNIMAS PARA COMPILAR ======================== */

void model_init(GameModel *m) {
    memset(m, 0, sizeof(GameModel));
    m->lives = START_LIVES; m->level = 1; m->state = STATE_MENU; m->running = 1;
}

void model_load_map(GameModel *m) {
    if (m->difficulty == 1 && m->level > 1) model_generate_hard_maze(m);
    else {
        m->pellets_left = 0; m->total_pellets = 0;
        for (int y = 0; y < MAP_H; y++)
            for (int x = 0; x < MAP_W; x++) {
                char c = raw_map[y][x];
                if (c == '#') m->grid[y][x] = TILE_WALL;
                else if (c == '.') { m->grid[y][x] = TILE_PELLET; m->pellets_left++; m->total_pellets++; }
                else if (c == 'o') { m->grid[y][x] = TILE_POWER; m->pellets_left++; m->total_pellets++; }
                else if (c == '-') m->grid[y][x] = TILE_DOOR;
                else if (c == 'T') m->grid[y][x] = TILE_TUNNEL;
                else m->grid[y][x] = TILE_EMPTY;
            }
        m->pacman = (Entity){14, 23, 0, 0, 14, 23};
    }
    m->ghosts[0].e = (Entity){14, 11, -1, 0, 14, 11};
    m->ghosts[1].e = (Entity){13, 14, 0, -1, 13, 14};
    m->ghosts[2].e = (Entity){14, 14, 0, -1, 14, 14};
    m->ghosts[3].e = (Entity){15, 14, 0, -1, 15, 14};
    for(int i=0; i<4; i++) { m->ghosts[i].in_house = (i>0); m->ghosts[i].release_timer = i*30; }
    m->ready_timer = 25;
}

void model_reset_positions(GameModel *m) { model_load_map(m); }
void model_move_pacman(GameModel *m) { (void)m; }
void model_move_ghosts(GameModel *m) { (void)m; }
int model_check_collisions(GameModel *m) { (void)m; return 0; }
int model_is_walkable(GameModel *m, int x, int y, int for_ghost) {
    if (x<0 || x>=MAP_W) return (y==TUNNEL_ROW);
    if (y<0 || y>=MAP_H) return 0;
    if (m->grid[y][x] == TILE_WALL) return 0;
    if (!for_ghost && m->grid[y][x] == TILE_DOOR) return 0;
    return 1;
}
void model_free(GameModel *m) { (void)m; }

void view_init(void) { view_clear(); }
void view_cleanup(void) { }
void view_draw_menu(GameModel *m) {
    view_clear();
    draw_box_thick(10, 5, 40, 15);
    move_cursor(15, 7); printf("PAC-MAN MENU");
    menu_item(15, 10, m->menu_selected==0, "Iniciar Jogo", "");
    menu_item(15, 12, m->menu_selected==1, "Dificuldade", "");
    view_flush();
}
void view_draw_map(GameModel *m) { (void)m; }
void view_draw_entities(GameModel *m) { (void)m; }
void view_erase_entities(GameModel *m) { (void)m; }
void view_draw_hud(GameModel *m) { (void)m; }
void view_draw_ready(void) { }
void view_draw_gameover(GameModel *m) { (void)m; }
void view_draw_win(GameModel *m) { (void)m; }
void view_draw_death_anim(GameModel *m, int frame) { (void)m; (void)frame; }
void view_draw_scores(GameModel *m) { (void)m; }
void view_draw_help(GameModel *m) { (void)m; }
void view_draw_cell(GameModel *m, int x, int y) { (void)m; (void)x; (void)y; }
void view_draw_bonus(GameModel *m) { (void)m; }

void view_draw_level_up(GameModel *m) {
    view_clear();
    draw_box_thick(10, 10, 40, 12);
    move_cursor(20, 12); printf("ESCOLHA SEU UPGRADE!");
    menu_item(15, 15, m->reward_selected == 0, "Vida +1", "");
    menu_item(15, 17, m->reward_selected == 1, "Fruta Extra", "");
    view_flush();
}

void view_draw_continue(void) {
    view_clear();
    draw_box_thick(15, 12, 30, 8);
    move_cursor(23, 14); printf("UPGRADE APLICADO!");
    move_cursor(20, 17); printf("ENTER para Continuar");
    view_flush();
}

void controller_menu_input(GameModel *m) {
    if(kbhit_custom()) {
        int ch = getch_custom();
        if(ch == 'w' || ch == 'W') m->menu_selected = 0;
        if(ch == 's' || ch == 'S') m->menu_selected = 1;
        if(ch == '\r' || ch == '\n') m->state = STATE_PLAYING;
    }
}

void controller_update(GameModel *m) {
    if(m->pellets_left <= 0) m->state = STATE_WIN;
}

void controller_run(GameModel *m) {
    while (m->running) {
        switch (m->state) {
            case STATE_MENU:
                view_draw_menu(m);
                controller_menu_input(m);
                break;
            case STATE_PLAYING:
                model_load_map(m);
                while(m->state == STATE_PLAYING) {
                    controller_update(m);
                    sleep_ms(FRAME_MS);
                    /* Simulação de vitória rápida para teste */
                    m->pellets_left = 0;
                }
                break;
            case STATE_WIN:
                m->state = (m->difficulty == 1) ? STATE_LEVEL_UP : STATE_MENU;
                break;
            case STATE_LEVEL_UP:
                view_draw_level_up(m);
                if(kbhit_custom()) {
                    int ch = getch_custom();
                    if(ch == 'w' || ch == 'W') m->reward_selected = 0;
                    if(ch == 's' || ch == 'S') m->reward_selected = 1;
                    if(ch == '\r' || ch == '\n') {
                        if(m->reward_selected == 0) m->lives++;
                        else m->pending_extra_power = 1;
                        view_draw_continue();
                        while(1) { if(kbhit_custom() && getch_custom() == '\r') break; }
                        m->level++;
                        m->state = STATE_PLAYING;
                    }
                }
                break;
            default: m->running = 0; break;
        }
    }
}

int main(void) {
    srand(time(NULL));
    GameModel m;
    model_init(&m);
    controller_run(&m);
    return 0;
}
