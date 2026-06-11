/*
 * ============================================================
 *  PAC-MAN Console — Projeto MVC em C  [VERSAO APRIMORADA]
 * ============================================================
 *  Estruturas de dados academicas integradas ao gameplay:
 *
 *  - Arvore Binaria de Busca (BST)  → ranking de high scores
 *  - Arvore AVL (balanceada)        → inventario de power-ups
 *  - Grafos (matriz + lista adj.)   → representacao do labirinto
 *  - Busca em profundidade (DFS)    → IA do fantasma Inky
 *  - Busca em largura (BFS)         → IA do fantasma Pinky + Auto-Play
 *  - Dijkstra                       → IA do fantasma Blinky
 *  - Bubble/Selection/Insertion/Shell/Merge/Quick/Heap Sort → rankings
 * ============================================================
 */

#ifndef PACMAN_H
#define PACMAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

#define MAP_W       40
#define MAP_H       40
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

/* ======================== PALETA DE CORES 256 ======================== */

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

#define CLR_BG_DARK     "\033[48;5;232m"

#define CLR_RESET       "\033[0m"

/* ======================== ENUMS ======================== */

typedef enum {
    TILE_EMPTY = 0, TILE_WALL, TILE_PELLET, TILE_POWER, TILE_DOOR, TILE_TUNNEL
} TileType;

typedef enum {
    STATE_MENU, STATE_PLAYING, STATE_PAUSED, STATE_DYING,
    STATE_WIN, STATE_GAMEOVER, STATE_SCORES, STATE_HELP, STATE_QUIT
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
    Ghost  ghosts[GHOSTS];

    GameState state;
    int score, high_score, lives, level;
    int power_timer, ghost_eat_combo;
    int frame_count, ready_timer, death_anim;
    int running;

    int desired_dx, desired_dy;
    int current_dx, current_dy;

    BSTNode *score_tree;
    AVLNode *powerup_tree;
    Graph   *maze_graph;

    int dijkstra_dist[MAP_H * MAP_W];
    int dijkstra_prev[MAP_H * MAP_W];
    int bfs_dist[MAP_H * MAP_W];
    int bfs_prev[MAP_H * MAP_W];
    int dfs_path[MAP_H * MAP_W];
    int dfs_path_len;

    int score_history[MAX_SCORES];
    int score_history_count;

    /* Modo auto-play */
    int auto_play;
    int auto_update_counter;
    char auto_status[64];
    int auto_pellets_eaten;
    int auto_ghosts_eaten;

    /* Overlay de bônus (ex.: +200 ao comer fantasma) */
    int bonus_timer;   /* frames restantes */
    int bonus_points;
    int bonus_x, bonus_y; /* coordenadas no grid */

    /* Tempos de sorting (em microsegundos) */
    long long sort_times[7]; /* bubble, selection, insertion, shell, merge, quick, heap */

    /* Buffer para algoritmos de busca */
    int search_visited[MAP_H * MAP_W];

    /* Dificuldade e Mecânica de Pimenta / Gelo */
    int difficulty;         /* 0: Facil, 1: Normal, 2: Dificil */
    int pepper_x, pepper_y;
    int pepper_active;
    int pepper_spawn_timer;
    int pepper_effect_timer;

    int ice_x, ice_y;
    int ice_active;
    int ice_spawn_timer;
    int freeze_timer;

    /* Recompensas de nível */
    int pending_extra_power;
    int bonus_lives_awarded;

    /* Menu */
    int menu_selected; /* 0..N-1 */

    /* Dimensões dinâmicas do mapa */
    int curr_w, curr_h;

} GameModel;

/* ======================== PROTOTIPOS — MODEL ======================== */

BSTNode *bst_insert(BSTNode *root, int score, const char *name);
BSTNode *bst_search(BSTNode *root, int score);
BSTNode *bst_remove(BSTNode *root, int score);
void     bst_inorder(BSTNode *root, int *arr, int *count, int max);
void     bst_inorder_rev(BSTNode *root, int *arr, char names[][16], int *count, int max);
BSTNode *bst_min(BSTNode *root);
BSTNode *bst_max(BSTNode *root);
int      bst_height(BSTNode *root);
int      bst_count(BSTNode *root);
void     bst_free(BSTNode *root);

AVLNode *avl_insert(AVLNode *root, int key, int value);
AVLNode *avl_remove(AVLNode *root, int key);
AVLNode *avl_search(AVLNode *root, int key);
int      avl_height(AVLNode *node);
AVLNode *avl_rotate_left(AVLNode *node);
AVLNode *avl_rotate_right(AVLNode *node);
AVLNode *avl_rotate_left_right(AVLNode *node);
AVLNode *avl_rotate_right_left(AVLNode *node);
int      avl_balance_factor(AVLNode *node);
void     avl_free(AVLNode *root);

Graph   *graph_create(int num_vertices);
void     graph_add_edge(Graph *g, int u, int v, int weight);
void     graph_build_from_map(GameModel *m, int grid[MAP_H][MAP_W]);
void     graph_free(Graph *g);
int      graph_has_edge_matrix(Graph *g, int u, int v);
int      graph_has_edge_list(Graph *g, int u, int v);

void     bfs(Graph *g, int src, int *dist, int *prev);
void     dfs(Graph *g, int src, int dst, int *visited, int *path, int *path_len);
void     dijkstra(Graph *g, int src, int *dist, int *prev, int *visited);

void     bubble_sort(int *arr, int n);
void     selection_sort(int *arr, int n);
void     insertion_sort(int *arr, int n);
void     shell_sort(int *arr, int n);
void     merge_sort(int *arr, int n);
void     quick_sort(int *arr, int low, int high);
void     heap_sort(int *arr, int n);

MinHeap *heap_create(int capacity);
void     heap_push(MinHeap *h, int vertex, int dist);
HeapItem heap_pop(MinHeap *h);
int      heap_empty(MinHeap *h);
void     heap_free(MinHeap *h);

Queue   *queue_create(void);
void     queue_push(Queue *q, int data);
int      queue_pop(Queue *q);
int      queue_empty(Queue *q);
void     queue_free(Queue *q);

void     model_init(GameModel *m);
void     model_load_map(GameModel *m);
void     model_reset_positions(GameModel *m);
void     model_move_pacman(GameModel *m);
void     model_move_ghosts(GameModel *m);
int      model_check_collisions(GameModel *m);
int      model_is_walkable(GameModel *m, int x, int y, int for_ghost);
void     model_free(GameModel *m);
int      model_coord_to_vertex(GameModel *m, int x, int y);
void     model_vertex_to_coord(GameModel *m, int v, int *x, int *y);

/* ======================== PROTOTIPOS — VIEW ======================== */

void  view_init(void);
void  view_cleanup(void);
void  view_clear(void);
void  view_draw_menu(GameModel *m);
void  view_draw_game(GameModel *m);
void  view_draw_map(GameModel *m);
void  view_draw_entities(GameModel *m);
void  view_erase_entities(GameModel *m);
void  view_draw_hud(GameModel *m);
void  view_draw_side_panel(GameModel *m);
void  view_draw_ready(GameModel *m);
void  view_clear_ready(GameModel *m);
void  view_draw_gameover(GameModel *m);
void  view_draw_win(GameModel *m);
void  view_draw_death_anim(GameModel *m, int frame);
void  view_draw_scores(GameModel *m);
void  view_draw_help(GameModel *m);
void  view_draw_cell(GameModel *m, int x, int y);
void  view_draw_bonus(GameModel *m);
void  view_flush(void);

/* ======================== PROTOTIPOS — CONTROLLER ======================== */

void  controller_run(GameModel *m);
void  controller_handle_input(GameModel *m);
void  controller_update(GameModel *m);
void  controller_menu_input(GameModel *m);
void  controller_auto_play(GameModel *m);

/* ======================== UTILIDADES ======================== */

void  sleep_ms(int ms);
void  enable_ansi(void);
int   kbhit_custom(void);
int   getch_custom(void);
int   manhattan(int x1, int y1, int x2, int y2);

#endif /* PACMAN_H */

/*
 * ============================================================
 *  CONTROLLER — Loop principal + Auto-Play (IA do Pac-Man)
 * ============================================================
 *  Auto-Play usa BFS no grafo do labirinto para encontrar
 *  o pellet mais proximo nao coletado, desviando de fantasmas.
 *  O Pac-Man escolhe o proximo passo pelo caminho BFS.
 * ============================================================
 */

// #include "pacman.h"
#include <math.h>

/* ======================== INPUT ======================== */

void controller_handle_input(GameModel *m) {
    while (kbhit_custom()) {
        int ch = getch_custom();
        int dir_key = 0;
#ifdef _WIN32
        if (ch == 0 || ch == 224) {
            int arrow = getch_custom();
            if (arrow == 72) { m->desired_dx = 0;  m->desired_dy = -1; dir_key = 1; }
            if (arrow == 80) { m->desired_dx = 0;  m->desired_dy = 1;  dir_key = 1; }
            if (arrow == 75) { m->desired_dx = -1; m->desired_dy = 0;  dir_key = 1; }
            if (arrow == 77) { m->desired_dx = 1;  m->desired_dy = 0;  dir_key = 1; }
            if (dir_key && m->auto_play) m->auto_play = 0;
            continue;
        }
#else
        if (ch == 27 && kbhit_custom()) {
            int c2 = getch_custom();
            if (c2 == '[' && kbhit_custom()) {
                int c3 = getch_custom();
                if (c3 == 'A') { m->desired_dx = 0;  m->desired_dy = -1; dir_key = 1; }
                if (c3 == 'B') { m->desired_dx = 0;  m->desired_dy = 1;  dir_key = 1; }
                if (c3 == 'D') { m->desired_dx = -1; m->desired_dy = 0;  dir_key = 1; }
                if (c3 == 'C') { m->desired_dx = 1;  m->desired_dy = 0;  dir_key = 1; }
                if (dir_key && m->auto_play) m->auto_play = 0;
            }
            continue;
        }
#endif
        if (ch == 'w' || ch == 'W') { m->desired_dx = 0;  m->desired_dy = -1; dir_key = 1; }
        if (ch == 's' || ch == 'S') { m->desired_dx = 0;  m->desired_dy = 1;  dir_key = 1; }
        if (ch == 'a' || ch == 'A') { m->desired_dx = -1; m->desired_dy = 0;  dir_key = 1; }
        if (ch == 'd' || ch == 'D') { m->desired_dx = 1;  m->desired_dy = 0;  dir_key = 1; }
        if (dir_key && m->auto_play) m->auto_play = 0;

        if (ch == 'm' || ch == 'M') m->auto_play = !m->auto_play;
        if (ch == 'q' || ch == 'Q') { m->running = 0; m->state = STATE_QUIT; }
        if (ch == 'p' || ch == 'P') {
            if (m->state == STATE_PLAYING) m->state = STATE_PAUSED;
            else if (m->state == STATE_PAUSED) m->state = STATE_PLAYING;
        }
    }
}

void controller_menu_input(GameModel *m) {
    enum { MENU_START = 0, MENU_DIFFICULTY = 1, MENU_HELP = 2, MENU_SCORES = 3, MENU_QUIT = 4, MENU_COUNT = 5 };
    while (kbhit_custom()) {
        int ch = getch_custom();
#ifdef _WIN32
        if (ch == 0 || ch == 224) {
            int arrow = getch_custom();
            if (arrow == 72) { /* up */
                m->menu_selected = (m->menu_selected - 1 + MENU_COUNT) % MENU_COUNT;
            } else if (arrow == 80) { /* down */
                m->menu_selected = (m->menu_selected + 1) % MENU_COUNT;
            } else if (arrow == 75 || arrow == 77) { /* left/right */
                if (m->menu_selected == MENU_START) m->auto_play = !m->auto_play;
                if (m->menu_selected == MENU_DIFFICULTY) {
                    if (arrow == 77) m->difficulty = (m->difficulty + 1) % 3;
                    else m->difficulty = (m->difficulty - 1 + 3) % 3;
                }
            }
            continue;
        }
#else
        if (ch == 27 && kbhit_custom()) {
            int c2 = getch_custom();
            if (c2 == '[' && kbhit_custom()) {
                int c3 = getch_custom();
                if (c3 == 'A') m->menu_selected = (m->menu_selected - 1 + MENU_COUNT) % MENU_COUNT; /* up */
                if (c3 == 'B') m->menu_selected = (m->menu_selected + 1) % MENU_COUNT;             /* down */
                if (c3 == 'D' || c3 == 'C') { /* left/right */
                    if (m->menu_selected == MENU_START) m->auto_play = !m->auto_play;
                    if (m->menu_selected == MENU_DIFFICULTY) {
                        if (c3 == 'C') m->difficulty = (m->difficulty + 1) % 3;
                        else m->difficulty = (m->difficulty - 1 + 3) % 3;
                    }
                }
            }
            continue;
        }
#endif

        /* Atalhos de navegação */
        if (ch == 'w' || ch == 'W') { m->menu_selected = (m->menu_selected - 1 + MENU_COUNT) % MENU_COUNT; continue; }
        if (ch == 's' || ch == 'S') { m->menu_selected = (m->menu_selected + 1) % MENU_COUNT; continue; }
        if (ch == 'a' || ch == 'A' || ch == 'd' || ch == 'D') {
            if (m->menu_selected == MENU_START) { m->auto_play = !m->auto_play; continue; }
            if (m->menu_selected == MENU_DIFFICULTY) {
                if (ch == 'd' || ch == 'D') m->difficulty = (m->difficulty + 1) % 3;
                else m->difficulty = (m->difficulty - 1 + 3) % 3;
                continue;
            }
        }

        /* Atalhos diretos */
        if (ch == 'h' || ch == 'H') {
            m->state = STATE_SCORES;
            return;
        }
        if (ch == 'e' || ch == 'E') {
            m->state = STATE_HELP;
            return;
        }
        if (ch == 'q' || ch == 'Q') {
            m->running = 0;
            m->state = STATE_QUIT;
            return;
        }

        /* ENTER / SPACE: confirma seleção atual */
        if (ch == '\r' || ch == '\n' || ch == ' ') {
            switch (m->menu_selected) {
                case MENU_START:
                    if (m->auto_play) {
                        m->auto_pellets_eaten = 0;
                        m->auto_ghosts_eaten = 0;
                        m->auto_update_counter = 0;
                        strncpy(m->auto_status, "SA", sizeof(m->auto_status) - 1);
                    }
                    m->state = STATE_PLAYING;
                    return;
                case MENU_DIFFICULTY:
                    /* Cicla a dificuldade */
                    m->difficulty = (m->difficulty + 1) % 3;
                    return;
                case MENU_HELP:
                    m->state = STATE_HELP;
                    return;
                case MENU_SCORES:
                    m->state = STATE_SCORES;
                    return;
                case MENU_QUIT:
                default:
                    m->running = 0;
                    m->state = STATE_QUIT;
                    return;
            }
        }
    }
}

/* ======================== AUTO-PLAY ======================== */
/*
 * Algoritmo:
 * 1. Executa BFS a partir da posicao do Pac-Man no grafo do labirinto.
 * 2. Encontra o pellet/power-up mais proximo (menor dist BFS).
 *    Se power estiver ativo, prioriza fantasmas vulneraveis.
 * 3. Reconstroi o caminho e extrai o primeiro passo.
 * 4. Aplica penalidade nos vertices proximos a fantasmas ativos
 *    para evitar colisoes.
 */

/* ======================== META-HEURISTICA (SIMULATED ANNEALING) ======================== */

typedef struct { int dx, dy; } Move;

static const Move MOVES4[4] = {{1,0},{-1,0},{0,1},{0,-1}};

static int is_opposite(int dx1, int dy1, int dx2, int dy2) { return dx1 == -dx2 && dy1 == -dy2; }

static int wrap_x(GameModel *m, int x) {
    if (x < 0) return m->curr_w - 1;
    if (x >= m->curr_w) return 0;
    return x;
}

static int in_bounds_y(GameModel *m, int y) { return y >= 0 && y < m->curr_h; }

static int is_in_ghost_house(GameModel *m, int x, int y) {
    /* Calcula o centro da Ghost House */
    int mid_x = m->curr_w / 2;
    int mid_y = m->curr_h / 2;
    /* Verifica se está dentro da zona da Ghost House (raio ~3) */
    return (x >= mid_x - 3 && x <= mid_x + 3 && y >= mid_y - 2 && y <= mid_y + 2);
}

static int valid_moves_from(GameModel *m, int x, int y, int cur_dx, int cur_dy, Move *out, int max_out) {
    int n = 0;
    for (int i = 0; i < 4; i++) {
        int dx = MOVES4[i].dx, dy = MOVES4[i].dy;
        if (cur_dx || cur_dy) {
            /* Evita ficar "chacoalhando" voltando no mesmo frame, mas permite se for a unica saida */
            if (is_opposite(dx, dy, cur_dx, cur_dy)) continue;
        }
        int nx = wrap_x(m, x + dx);
        int ny = y + dy;
        if (!in_bounds_y(m, ny)) continue;
        if (!model_is_walkable(m, nx, ny, 0)) continue;
        if (n < max_out) out[n] = (Move){dx, dy};
        n++;
    }
    /* Se nao tinha nenhuma (ex.: corredor), libera reverso */
    if (n == 0) {
        for (int i = 0; i < 4; i++) {
            int dx = MOVES4[i].dx, dy = MOVES4[i].dy;
            int nx = wrap_x(m, x + dx);
            int ny = y + dy;
            if (!in_bounds_y(m, ny)) continue;
            if (!model_is_walkable(m, nx, ny, 0)) continue;
            if (n < max_out) out[n] = (Move){dx, dy};
            n++;
        }
    }
    return n;
}

static double ghost_penalty(GameModel *m, int x, int y) {
    double p = 0.0;
    for (int i = 0; i < GHOSTS; i++) {
        Ghost *g = &m->ghosts[i];
        if (g->in_house) continue;
        int d = manhattan(x, y, g->e.x, g->e.y);
        if (!g->vulnerable) {
            if (d == 0) return 1e9;     /* colisao */
            if (d <= 1) p += 800.0;
            else if (d == 2) p += 220.0;
            else if (d == 3) p += 90.0;
            else p += 30.0 / (double)d;
        } else {
            /* Incentiva aproximar quando vulneravel — bem mais forte durante POWER */
            double k = (m->power_timer > 0) ? 120.0 : 18.0;
            if (d == 0) p -= 1500.0; /* "comeu" fantasma: recompensa alta */
            else p -= k / (double)d;
        }
    }
    return p;
}

static double evaluate_path(GameModel *m, const Move *path, int len) {
    int x = m->pacman.x, y = m->pacman.y;
    int cur_dx = m->current_dx, cur_dy = m->current_dy;

    /* Marca rapidamente pellets coletados no rollout (horizonte pequeno) */
    unsigned char eaten[MAP_W * MAP_H];
    memset(eaten, 0, sizeof(eaten));

    double score = 0.0;
    for (int t = 0; t < len; t++) {
        int dx = path[t].dx, dy = path[t].dy;

        /* Se o passo for invalido, penaliza pesado e termina */
        int nx = wrap_x(m, x + dx);
        int ny = y + dy;
        if (!in_bounds_y(m, ny) || !model_is_walkable(m, nx, ny, 0)) {
            score -= 2000.0;
            break;
        }

        /* Avanca */
        x = nx; y = ny;
        cur_dx = dx; cur_dy = dy;

        /* Recompensa por coletar */
        int idx = y * m->curr_w + x;
        int tile = m->grid[y][x];
        if (!eaten[idx]) {
            if (tile == TILE_PELLET) score += 12.0;
            else if (tile == TILE_POWER) score += 80.0;
            eaten[idx] = 1;
        }

        /*
         * MODO CAÇA: durante o POWER, prioriza encostar em fantasmas vulneráveis.
         * Isso ajuda o auto-play a realmente "matar" os fantasmas em vez de só fugir.
         */
        if (m->power_timer > 0) {
            int best_d = 9999;
            for (int i = 0; i < GHOSTS; i++) {
                Ghost *g = &m->ghosts[i];
                if (g->in_house) continue;
                if (!g->vulnerable) continue;
                int d = manhattan(x, y, g->e.x, g->e.y);
                if (d < best_d) best_d = d;
                if (d == 0) score += 2000.0; /* pegou um fantasma */
            }
            if (best_d < 9999) score += 260.0 / (double)(best_d + 1);
        }

        /* Penaliza risco de fantasma */
        score -= ghost_penalty(m, x, y);

        /* Leve incentivo por manter direcao (movimento mais "fluido") */
        if (t > 0 && path[t].dx == path[t - 1].dx && path[t].dy == path[t - 1].dy) score += 0.8;

        /* Evita becos: menos opcoes futuras = penalidade */
        Move tmp[4];
        int nm = valid_moves_from(m, x, y, cur_dx, cur_dy, tmp, 4);
        if (nm <= 1) score -= 18.0;
    }
    return score;
}

static void rollout_greedy(GameModel *m, int start_x, int start_y, int start_dx, int start_dy, Move *out, int len) {
    int x = start_x, y = start_y;
    int cur_dx = start_dx, cur_dy = start_dy;

    for (int t = 0; t < len; t++) {
        Move cand[4];
        int n = valid_moves_from(m, x, y, cur_dx, cur_dy, cand, 4);

        /* Escolhe melhor passo imediato (1-step lookahead) */
        double best = -1e18;
        Move bestm = (Move){ (cur_dx || cur_dy) ? cur_dx : 1, (cur_dx || cur_dy) ? cur_dy : 0 };
        for (int i = 0; i < n; i++) {
            int nx = wrap_x(m, x + cand[i].dx);
            int ny = y + cand[i].dy;
            double s = 0.0;
            int tile = m->grid[ny][nx];
            if (tile == TILE_PELLET) s += 12.0;
            if (tile == TILE_POWER)  s += 80.0;
            s -= ghost_penalty(m, nx, ny);
            if (s > best) { best = s; bestm = cand[i]; }
        }
        out[t] = bestm;
        x = wrap_x(m, x + bestm.dx);
        y = y + bestm.dy;
        cur_dx = bestm.dx; cur_dy = bestm.dy;
        if (!in_bounds_y(m, y)) break;
    }
}

static void controller_auto_play_sa(GameModel *m) {
    /* Parâmetros: horizonte curto + iterações limitadas p/ rodar em tempo real */
    enum { H = 14, ITERS = 220 };
    const double T0 = 120.0;
    const double COOL = 0.985;

    Move cur[H], best[H], neigh[H];

    rollout_greedy(m, m->pacman.x, m->pacman.y, m->current_dx, m->current_dy, cur, H);
    memcpy(best, cur, sizeof(cur));

    double cur_score = evaluate_path(m, cur, H);
    double best_score = cur_score;

    double T = T0;
    for (int it = 0; it < ITERS; it++) {
        memcpy(neigh, cur, sizeof(cur));

        /* Mutação: escolhe um passo e tenta trocar por outra direção válida */
        int k = rand() % H;

        /* Re-simula até o passo k para saber estado e movimentos válidos */
        int x = m->pacman.x, y = m->pacman.y;
        int pdx = m->current_dx, pdy = m->current_dy;
        for (int t = 0; t < k; t++) {
            x = wrap_x(m, x + neigh[t].dx);
            y = y + neigh[t].dy;
            pdx = neigh[t].dx; pdy = neigh[t].dy;
            if (!in_bounds_y(m, y)) break;
        }

        Move cand[4];
        int n = valid_moves_from(m, x, y, pdx, pdy, cand, 4);
        if (n > 0) {
            /* Escolhe um candidato diferente do atual, quando possível */
            int pick = rand() % n;
            for (int tries = 0; tries < n; tries++) {
                Move mm = cand[pick];
                if (mm.dx != neigh[k].dx || mm.dy != neigh[k].dy) { neigh[k] = mm; break; }
                pick = (pick + 1) % n;
            }

            /* Completa o resto com greedy (para manter coerência) */
            int sx = wrap_x(m, x + neigh[k].dx);
            int sy = y + neigh[k].dy;
            rollout_greedy(m, sx, sy, neigh[k].dx, neigh[k].dy, &neigh[k + 1], H - (k + 1));
        }

        double nscore = evaluate_path(m, neigh, H);
        double delta = nscore - cur_score;

        int accept = 0;
        if (delta >= 0) accept = 1;
        else {
            double r = (double)rand() / (double)RAND_MAX;
            double prob = exp(delta / (T + 1e-9));
            if (r < prob) accept = 1;
        }

        if (accept) {
            memcpy(cur, neigh, sizeof(cur));
            cur_score = nscore;
            if (cur_score > best_score) {
                memcpy(best, cur, sizeof(cur));
                best_score = cur_score;
            }
        }

        T *= COOL;
        if (T < 1.0) T = 1.0;
    }

    /* Próxima ação = primeiro passo do melhor caminho */
    m->desired_dx = best[0].dx;
    m->desired_dy = best[0].dy;
    strncpy(m->auto_status, (m->power_timer > 0) ? "HUNT" : "SA", sizeof(m->auto_status) - 1);
}

void controller_auto_play(GameModel *m) {
    if (!m->maze_graph) return;

    /* Meta-heurística: simulated annealing (mais "inteligente" que BFS puro) */
    controller_auto_play_sa(m);
}

/* ======================== UPDATE ======================== */

void controller_update(GameModel *m) {
    if (m->state != STATE_PLAYING) return;

    /* Fase "READY!" */
    if (m->ready_timer > 0) {
        m->ready_timer--;
        return;
    }

    /* Lógica da Pimenta (Modo Difícil) */
    if (m->difficulty == 2) {
        m->pepper_spawn_timer++;
        /* 88 frames ~ 10 segundos com FRAME_MS=113 */
        if (m->pepper_spawn_timer >= 88) {
            m->pepper_spawn_timer = 0;
            if (!m->pepper_active) {
                /* Sorteia um local livre para a pimenta */
                int attempts = 0;
                int center_x = m->curr_w / 2;
                int center_y = m->curr_h / 2;
                int min_x = center_x - 6;
                int max_x = center_x + 6;
                int min_y = center_y - 6;
                int max_y = center_y + 6;
                if (min_x < 1) min_x = 1;
                if (max_x > m->curr_w - 2) max_x = m->curr_w - 2;
                if (min_y < 1) min_y = 1;
                if (max_y > m->curr_h - 2) max_y = m->curr_h - 2;
                while (attempts < 100) {
                    int rx = min_x + rand() % (max_x - min_x + 1);
                    int ry = min_y + rand() % (max_y - min_y + 1);
                    if ((m->grid[ry][rx] == TILE_EMPTY || m->grid[ry][rx] == TILE_PELLET) &&
                        !is_in_ghost_house(m, rx, ry)) {
                        /* Valida se tem vizinho acessível */
                        int has_neighbor = 0;
                        if ((m->grid[ry-1][rx] == TILE_EMPTY || m->grid[ry-1][rx] == TILE_PELLET) ||
                            (m->grid[ry+1][rx] == TILE_EMPTY || m->grid[ry+1][rx] == TILE_PELLET) ||
                            (m->grid[ry][rx-1] == TILE_EMPTY || m->grid[ry][rx-1] == TILE_PELLET) ||
                            (m->grid[ry][rx+1] == TILE_EMPTY || m->grid[ry][rx+1] == TILE_PELLET)) {
                            has_neighbor = 1;
                        }
                        if (has_neighbor) {
                            m->pepper_x = rx; m->pepper_y = ry;
                            m->pepper_active = 1;
                            view_draw_cell(m, rx, ry);
                            break;
                        }
                    }
                    attempts++;
                }
            }
        }
        if (m->pepper_effect_timer > 0) m->pepper_effect_timer--;
    }

    /* Lógica do Bloco de Gelo (Modo Fácil) */
    if (m->difficulty == 0) {
        m->ice_spawn_timer++;
        if (m->ice_spawn_timer >= 88) { /* 10 segundos */
            m->ice_spawn_timer = 0;
            if (!m->ice_active) {
                int attempts = 0;
                int center_x = m->curr_w / 2;
                int center_y = m->curr_h / 2;
                int min_x = center_x - 6;
                int max_x = center_x + 6;
                int min_y = center_y - 6;
                int max_y = center_y + 6;
                if (min_x < 1) min_x = 1;
                if (max_x > m->curr_w - 2) max_x = m->curr_w - 2;
                if (min_y < 1) min_y = 1;
                if (max_y > m->curr_h - 2) max_y = m->curr_h - 2;
                while (attempts < 100) {
                    int rx = min_x + rand() % (max_x - min_x + 1);
                    int ry = min_y + rand() % (max_y - min_y + 1);
                    if ((m->grid[ry][rx] == TILE_EMPTY || m->grid[ry][rx] == TILE_PELLET) &&
                        !is_in_ghost_house(m, rx, ry)) {
                        /* Valida se tem vizinho acessível */
                        int has_neighbor = 0;
                        if ((m->grid[ry-1][rx] == TILE_EMPTY || m->grid[ry-1][rx] == TILE_PELLET) ||
                            (m->grid[ry+1][rx] == TILE_EMPTY || m->grid[ry+1][rx] == TILE_PELLET) ||
                            (m->grid[ry][rx-1] == TILE_EMPTY || m->grid[ry][rx-1] == TILE_PELLET) ||
                            (m->grid[ry][rx+1] == TILE_EMPTY || m->grid[ry][rx+1] == TILE_PELLET)) {
                            has_neighbor = 1;
                        }
                        if (has_neighbor) {
                            m->ice_x = rx; m->ice_y = ry;
                            m->ice_active = 1;
                            view_draw_cell(m, rx, ry);
                            break;
                        }
                    }
                    attempts++;
                }
            }
        }
        if (m->freeze_timer > 0) m->freeze_timer--;

        /* Verifica colisão com o gelo */
        if (m->ice_active && m->pacman.x == m->ice_x && m->pacman.y == m->ice_y) {
            m->ice_active = 0;
            m->freeze_timer = 44; /* 5 segundos (44 frames * 113ms) */
            view_draw_cell(m, m->ice_x, m->ice_y);
        }
    }

    view_erase_entities(m);

    /* Controle do Pac-Man: auto ou manual */
    if (m->auto_play) {
        m->auto_update_counter++;
        /* Recalcula rota a cada 3 frames para performance */
        if (m->auto_update_counter >= 3) {
            m->auto_update_counter = 0;
            controller_auto_play(m);
        }
    }

    /* Efeito da pimenta (ativo enquanto a pimenta estiver no mapa): 
       Pac-Man 10% mais lento (pula 1 movimento a cada 10 frames) */
    int skip_move = 0;
    if (m->pepper_active && (m->frame_count % 10 == 0)) skip_move = 1;

    int col = 0;
    if (!skip_move) {
        int prev_score = m->score;
        model_move_pacman(m);

        /* Detecta pellet comido pelo auto-play */
        if (m->auto_play && m->score > prev_score) {
            m->auto_pellets_eaten++;
        }

        col = model_check_collisions(m);
        if (m->state == STATE_DYING || m->state == STATE_GAMEOVER) return;

        if (col > 0) {
            if (m->auto_play) m->auto_ghosts_eaten++;
            /* Overlay */
            m->bonus_points = col;
            m->bonus_timer  = 6;
            m->bonus_x      = m->pacman.x;
            m->bonus_y      = m->pacman.y;
        }
    }

    model_move_ghosts(m);
    int col2 = model_check_collisions(m);
    if (m->state == STATE_DYING || m->state == STATE_GAMEOVER) return;
    if (col2 > 0) col = col2;

    /* Decrementa power timer */
    if (m->power_timer > 0) {
        m->power_timer--;
        if (m->power_timer == 0) {
            for (int i = 0; i < GHOSTS; i++) m->ghosts[i].vulnerable = 0;
            m->ghost_eat_combo = 0;
        }
    }

    /* Atualiza pellets e pimenta */
    for (int y = 0; y < MAP_H; y++)
        for (int x = 0; x < MAP_W; x++)
            if (m->grid[y][x] == TILE_POWER || (m->pepper_active && x == m->pepper_x && y == m->pepper_y))
                view_draw_cell(m, x, y);

    view_draw_entities(m);
    view_draw_hud(m);
    view_draw_bonus(m);
    view_flush();

    if (m->bonus_timer > 0) m->bonus_timer--;

    /* Vitoria */
    if (m->pellets_left <= 0) {
        m->state = STATE_WIN;
        m->score_tree = bst_insert(m->score_tree, m->score, "YOU");
        /* ... (rest of sorting demo) ... */

        /* Demonstra todos os 7 algoritmos de sorting */
        if (m->score_history_count > 1) {
            int *tmp = (int *)malloc(m->score_history_count * sizeof(int));

            memcpy(tmp, m->score_history, m->score_history_count * sizeof(int));
            clock_t start = clock();
            bubble_sort(tmp, m->score_history_count);
            m->sort_times[0] = (clock() - start) * 1000000LL / CLOCKS_PER_SEC;

            memcpy(tmp, m->score_history, m->score_history_count * sizeof(int));
            start = clock();
            selection_sort(tmp, m->score_history_count);
            m->sort_times[1] = (clock() - start) * 1000000LL / CLOCKS_PER_SEC;

            memcpy(tmp, m->score_history, m->score_history_count * sizeof(int));
            start = clock();
            insertion_sort(tmp, m->score_history_count);
            m->sort_times[2] = (clock() - start) * 1000000LL / CLOCKS_PER_SEC;

            memcpy(tmp, m->score_history, m->score_history_count * sizeof(int));
            start = clock();
            shell_sort(tmp, m->score_history_count);
            m->sort_times[3] = (clock() - start) * 1000000LL / CLOCKS_PER_SEC;

            memcpy(tmp, m->score_history, m->score_history_count * sizeof(int));
            start = clock();
            merge_sort(tmp, m->score_history_count);
            m->sort_times[4] = (clock() - start) * 1000000LL / CLOCKS_PER_SEC;

            memcpy(tmp, m->score_history, m->score_history_count * sizeof(int));
            start = clock();
            quick_sort(tmp, 0, m->score_history_count - 1);
            m->sort_times[5] = (clock() - start) * 1000000LL / CLOCKS_PER_SEC;

            memcpy(tmp, m->score_history, m->score_history_count * sizeof(int));
            start = clock();
            heap_sort(tmp, m->score_history_count);
            m->sort_times[6] = (clock() - start) * 1000000LL / CLOCKS_PER_SEC;

            free(tmp);
        }
    }

    m->frame_count++;
}

/* ======================== LOOP PRINCIPAL ======================== */

void controller_run(GameModel *m) {
    while (m->running) {
        switch (m->state) {

        /* ── MENU ── */
        case STATE_MENU:
            view_draw_menu(m);
            while (m->state == STATE_MENU && m->running) {
                controller_menu_input(m);
                sleep_ms(60);
                /* Anima menu (pisca ultima linha) */
                if (m->state == STATE_MENU) view_draw_menu(m);
            }
            if (m->state == STATE_PLAYING) {
                m->score = 0;
                m->lives = START_LIVES;
                m->level = 1;
                m->bonus_lives_awarded = 0;
                m->pending_extra_power = 0;
                m->score_history_count = 0;
                model_load_map(m);
                view_clear();
                view_draw_map(m);
                view_draw_hud(m);
                view_draw_ready(m);
                view_draw_entities(m);
                view_flush();
            } else if (m->state == STATE_SCORES) {
                view_draw_scores(m);
                while (m->state == STATE_SCORES && m->running) {
                    if (kbhit_custom()) {
                        int ch = getch_custom();
                        if (ch == '\r' || ch == '\n' || ch == ' ' || ch == 27)
                            m->state = STATE_MENU;
                        if (ch == 'q' || ch == 'Q') {
                            m->running = 0; m->state = STATE_QUIT;
                        }
                    }
                    sleep_ms(50);
                }
            } else if (m->state == STATE_HELP) {
                view_draw_help(m);
                while (m->state == STATE_HELP && m->running) {
                    if (kbhit_custom()) {
                        int ch = getch_custom();
                        if (ch == '\r' || ch == '\n' || ch == ' ' || ch == 27)
                            m->state = STATE_MENU;
                        if (ch == 'q' || ch == 'Q') {
                            m->running = 0; m->state = STATE_QUIT;
                        }
                    }
                    sleep_ms(50);
                }
            }
            break;

        /* ── JOGANDO ── */
        case STATE_PLAYING:
            if (!m->auto_play) controller_handle_input(m);
            else {
                /* No modo auto, ainda permite Q para sair */
                while (kbhit_custom()) {
                    int ch = getch_custom();
                    if (ch == 'q' || ch == 'Q') { m->running = 0; m->state = STATE_QUIT; }
                    /* M = volta para modo manual */
                    if (ch == 'm' || ch == 'M') {
                        m->auto_play = 0;
                        m->desired_dx = 0;
                        m->desired_dy = 0;
                    }
                    /* P = pausa */
                    if (ch == 'p' || ch == 'P') m->state = STATE_PAUSED;
                }
            }
            controller_update(m);
            sleep_ms(FRAME_MS);
            break;

        /* ── PAUSADO ── */
        case STATE_PAUSED: {
            int px = OFFSET_X + MAP_W * CELL_W / 2 - 5;
            int py = OFFSET_Y + 15;
            printf("\033[%d;%dH%s PAUSED — P continuar %s", py + 1, px + 1, CLR_TITLE, CLR_RESET);
            view_flush();
            while (m->state == STATE_PAUSED && m->running) {
                controller_handle_input(m);
                sleep_ms(50);
            }
            if (m->state == STATE_PLAYING) {
                printf("\033[%d;%dH                     ", py + 1, px + 1);
                view_draw_entities(m);
                view_draw_hud(m);
                view_flush();
            }
            break;
        }

        /* ── MORRENDO ── */
        case STATE_DYING:
            for (int f = 0; f < 14; f++) {
                view_draw_death_anim(m, f);
                view_flush();
                sleep_ms(90);
            }
            model_reset_positions(m);
            view_draw_map(m);
            view_draw_hud(m);
            view_draw_ready(m);
            view_draw_entities(m);
            view_flush();
            m->state = STATE_PLAYING;
            break;

        /* ── VITORIA ── */
        case STATE_WIN:
            view_draw_win(m);
            sleep_ms(2000);
            while (kbhit_custom()) getch_custom();
            while (1) {
                if (kbhit_custom()) {
                    int ch = getch_custom();
                    if (ch == '\r' || ch == '\n' || ch == ' ') break;
                    if (ch == 'q' || ch == 'Q') { m->running = 0; m->state = STATE_QUIT; break; }
                }
                sleep_ms(50);
            }
            if (m->running) {
                if (m->bonus_lives_awarded < 2) {
                    m->lives++;
                    m->bonus_lives_awarded++;
                }
                m->pending_extra_power = 1;
                m->level++;
                model_load_map(m);
                view_clear();
                view_draw_map(m);
                view_draw_hud(m);
                view_draw_ready(m);
                view_draw_entities(m);
                view_flush();
                m->state = STATE_PLAYING;
            }
            break;

        /* ── GAME OVER ── */
        case STATE_GAMEOVER:
            view_draw_gameover(m);
            sleep_ms(1000);
            while (kbhit_custom()) getch_custom();
            while (1) {
                if (kbhit_custom()) {
                    int ch = getch_custom();
                    if (ch == '\r' || ch == '\n' || ch == ' ') {
                        view_clear();
                        m->state = STATE_MENU; break;
                    }
                    if (ch == 'h' || ch == 'H') {
                        m->state = STATE_SCORES;
                        view_draw_scores(m);
                        while (m->state == STATE_SCORES) {
                            if (kbhit_custom()) {
                                int c2 = getch_custom();
                                if (c2 == '\r' || c2 == '\n' || c2 == ' ' || c2 == 27) {
                                    view_clear();
                                    m->state = STATE_MENU;
                                }
                            }
                            sleep_ms(50);
                        }
                        break;
                    }
                    if (ch == 'q' || ch == 'Q') {
                        m->running = 0; m->state = STATE_QUIT; break;
                    }
                }
                sleep_ms(50);
            }
            break;

        case STATE_SCORES:
            m->state = STATE_MENU;
            break;

        case STATE_QUIT:
        default:
            m->running = 0;
            break;
        }
    }
}

/* ======================== MAIN ======================== */

int main(void) {
    srand((unsigned)time(NULL));

    GameModel model;
    model_init(&model);

    view_init();
    controller_run(&model);

    /* Tela de saida */
    view_clear();
    printf("\n");
    printf("  %s╔══════════════════════════════════════╗%s\n", CLR_WALL, CLR_RESET);
    printf("  %s║%s  %sObrigado por jogar PAC-MAN!%s        %s║%s\n",
           CLR_WALL, CLR_RESET, CLR_TITLE, CLR_RESET, CLR_WALL, CLR_RESET);
    printf("  %s║%s  Score final : %s%-8d%s               %s║%s\n",
           CLR_WALL, CLR_RESET, CLR_SCORE, model.score, CLR_RESET, CLR_WALL, CLR_RESET);
    printf("  %s║%s  High Score  : %s%-8d%s               %s║%s\n",
           CLR_WALL, CLR_RESET, CLR_CYAN, model.high_score, CLR_RESET, CLR_WALL, CLR_RESET);
    if (model.auto_play) {
        printf("  %s║%s  %s[Auto-Play]%s Pellets: %-4d  Ghosts: %-2d  %s║%s\n",
               CLR_WALL, CLR_RESET, CLR_AUTO_TAG, CLR_RESET,
               model.auto_pellets_eaten, model.auto_ghosts_eaten,
               CLR_WALL, CLR_RESET);
    }
    printf("  %s╚══════════════════════════════════════╝%s\n\n", CLR_WALL, CLR_RESET);

    model_free(&model);
    view_cleanup();

    return 0;
}

/*
 * ============================================================
 *  MODEL — Logica do jogo e estruturas de dados
 * ============================================================
 */

// #include "pacman.h"

/* ============================================================
 *  MAPA CLASSICO DO PAC-MAN (28x31)
 * ============================================================ */

static const char *raw_map[31] = {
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

/* ============================================================
 *  BST — Arvore Binaria de Busca (High Scores)
 * ============================================================ */

BSTNode *bst_create_node(int score, const char *name) {
    BSTNode *n = (BSTNode *)malloc(sizeof(BSTNode));
    if (!n) return NULL;
    n->score = score;
    strncpy(n->name, name, 15);
    n->name[15] = '\0';
    n->left = n->right = NULL;
    return n;
}

BSTNode *bst_insert(BSTNode *root, int score, const char *name) {
    if (!root) return bst_create_node(score, name);
    if (score < root->score)
        root->left = bst_insert(root->left, score, name);
    else
        root->right = bst_insert(root->right, score, name);
    /* Duplicatas vão para a direita */
    return root;
}

BSTNode *bst_search(BSTNode *root, int score) {
    if (!root || root->score == score) return root;
    if (score < root->score) return bst_search(root->left, score);
    return bst_search(root->right, score);
}

BSTNode *bst_min(BSTNode *root) {
    if (!root) return NULL;
    while (root->left) root = root->left;
    return root;
}

BSTNode *bst_max(BSTNode *root) {
    if (!root) return NULL;
    while (root->right) root = root->right;
    return root;
}

BSTNode *bst_remove(BSTNode *root, int score) {
    if (!root) return NULL;
    if (score < root->score) {
        root->left = bst_remove(root->left, score);
    } else if (score > root->score) {
        root->right = bst_remove(root->right, score);
    } else {
        /* No encontrado */
        if (!root->left) {
            BSTNode *tmp = root->right;
            free(root);
            return tmp;
        }
        if (!root->right) {
            BSTNode *tmp = root->left;
            free(root);
            return tmp;
        }
        /* Dois filhos: pega o sucessor in-order */
        BSTNode *succ = bst_min(root->right);
        root->score = succ->score;
        strncpy(root->name, succ->name, 15);
        root->right = bst_remove(root->right, succ->score);
    }
    return root;
}

int bst_height(BSTNode *root) {
    if (!root) return 0;
    int lh = bst_height(root->left);
    int rh = bst_height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

int bst_count(BSTNode *root) {
    if (!root) return 0;
    return 1 + bst_count(root->left) + bst_count(root->right);
}

/* Travessia in-order reversa (maior para menor) */
void bst_inorder_rev(BSTNode *root, int *arr, char names[][16], int *count, int max) {
    if (!root || *count >= max) return;
    bst_inorder_rev(root->right, arr, names, count, max);
    if (*count < max) {
        arr[*count] = root->score;
        strncpy(names[*count], root->name, 15);
        names[*count][15] = '\0';
        (*count)++;
    }
    bst_inorder_rev(root->left, arr, names, count, max);
}

void bst_inorder(BSTNode *root, int *arr, int *count, int max) {
    if (!root || *count >= max) return;
    bst_inorder(root->left, arr, count, max);
    if (*count < max) {
        arr[*count] = root->score;
        (*count)++;
    }
    bst_inorder(root->right, arr, count, max);
}

void bst_free(BSTNode *root) {
    if (!root) return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}

/* ============================================================
 *  AVL — Arvore Balanceada (Inventario de Power-ups)
 * ============================================================ */

int avl_height(AVLNode *node) {
    return node ? node->height : 0;
}

static int avl_max(int a, int b) { return a > b ? a : b; }

int avl_balance_factor(AVLNode *node) {
    if (!node) return 0;
    return avl_height(node->left) - avl_height(node->right);
}

static void avl_update_height(AVLNode *node) {
    if (node) node->height = 1 + avl_max(avl_height(node->left), avl_height(node->right));
}

/* Rotacao simples a direita */
AVLNode *avl_rotate_right(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;
    x->right = y;
    y->left = T2;
    avl_update_height(y);
    avl_update_height(x);
    return x;
}

/* Rotacao simples a esquerda */
AVLNode *avl_rotate_left(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;
    y->left = x;
    x->right = T2;
    avl_update_height(x);
    avl_update_height(y);
    return y;
}

/* Rotacao dupla esquerda-direita */
AVLNode *avl_rotate_left_right(AVLNode *node) {
    node->left = avl_rotate_left(node->left);
    return avl_rotate_right(node);
}

/* Rotacao dupla direita-esquerda */
AVLNode *avl_rotate_right_left(AVLNode *node) {
    node->right = avl_rotate_right(node->right);
    return avl_rotate_left(node);
}

static AVLNode *avl_balance(AVLNode *node) {
    if (!node) return NULL;
    avl_update_height(node);
    int bf = avl_balance_factor(node);

    if (bf > 1) {
        if (avl_balance_factor(node->left) >= 0)
            return avl_rotate_right(node);          /* Rotacao simples direita */
        else
            return avl_rotate_left_right(node);     /* Rotacao dupla esquerda-direita */
    }
    if (bf < -1) {
        if (avl_balance_factor(node->right) <= 0)
            return avl_rotate_left(node);           /* Rotacao simples esquerda */
        else
            return avl_rotate_right_left(node);     /* Rotacao dupla direita-esquerda */
    }
    return node;
}

AVLNode *avl_insert(AVLNode *root, int key, int value) {
    if (!root) {
        AVLNode *n = (AVLNode *)malloc(sizeof(AVLNode));
        n->key = key; n->value = value; n->height = 1;
        n->left = n->right = NULL;
        return n;
    }
    if (key < root->key)
        root->left = avl_insert(root->left, key, value);
    else if (key > root->key)
        root->right = avl_insert(root->right, key, value);
    else
        root->value += value;  /* Acumula quantidade */

    return avl_balance(root);
}

AVLNode *avl_search(AVLNode *root, int key) {
    if (!root || root->key == key) return root;
    if (key < root->key) return avl_search(root->left, key);
    return avl_search(root->right, key);
}

AVLNode *avl_remove(AVLNode *root, int key) {
    if (!root) return NULL;
    if (key < root->key) {
        root->left = avl_remove(root->left, key);
    } else if (key > root->key) {
        root->right = avl_remove(root->right, key);
    } else {
        if (!root->left || !root->right) {
            AVLNode *tmp = root->left ? root->left : root->right;
            free(root);
            return tmp;
        }
        /* Sucessor in-order */
        AVLNode *succ = root->right;
        while (succ->left) succ = succ->left;
        root->key = succ->key;
        root->value = succ->value;
        root->right = avl_remove(root->right, succ->key);
    }
    return avl_balance(root);
}

void avl_free(AVLNode *root) {
    if (!root) return;
    avl_free(root->left);
    avl_free(root->right);
    free(root);
}

/* ============================================================
 *  GRAFO — Representacao do Labirinto
 * ============================================================ */

int model_coord_to_vertex(GameModel *m, int x, int y) {
    return y * m->curr_w + x;
}

void model_vertex_to_coord(GameModel *m, int v, int *x, int *y) {
    *x = v % m->curr_w;
    *y = v / m->curr_w;
}

Graph *graph_create(int num_vertices) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    if (!g) return NULL;
    g->num_vertices = num_vertices;

    /* Lista de adjacencias */
    g->adj_list = (AdjNode **)calloc(num_vertices, sizeof(AdjNode *));
    if (!g->adj_list) { free(g); return NULL; }

    /* Matriz de adjacencias */
    g->adj_matrix = (int *)calloc(num_vertices * num_vertices, sizeof(int));
    if (!g->adj_matrix) { free(g->adj_list); free(g); return NULL; }
    g->matrix_allocated = 1;

    return g;
}

void graph_add_edge(Graph *g, int u, int v, int weight) {
    /* Lista de adjacencias */
    AdjNode *node = (AdjNode *)malloc(sizeof(AdjNode));
    node->vertex = v;
    node->weight = weight;
    node->next = g->adj_list[u];
    g->adj_list[u] = node;

    /* Matriz de adjacencias (bidirecional) */
    g->adj_matrix[u * g->num_vertices + v] = weight;
    g->adj_matrix[v * g->num_vertices + u] = weight;
}

int graph_has_edge_matrix(Graph *g, int u, int v) {
    return g->adj_matrix[u * g->num_vertices + v] > 0;
}

int graph_has_edge_list(Graph *g, int u, int v) {
    AdjNode *cur = g->adj_list[u];
    while (cur) {
        if (cur->vertex == v) return 1;
        cur = cur->next;
    }
    return 0;
}

void graph_build_from_map(GameModel *m, int grid[MAP_H][MAP_W]) {
    Graph *g = m->maze_graph;
    int dirs[4][2] = {{0,-1},{0,1},{-1,0},{1,0}};
    for (int y = 0; y < m->curr_h; y++) {
        for (int x = 0; x < m->curr_w; x++) {
            if (grid[y][x] == TILE_WALL) continue;
            int u = model_coord_to_vertex(m, x, y);
            for (int d = 0; d < 4; d++) {
                int nx = x + dirs[d][0];
                int ny = y + dirs[d][1];

                /* Tunel wrap */
                if (nx < 0) nx = m->curr_w - 1;
                if (nx >= m->curr_w) nx = 0;

                if (ny < 0 || ny >= m->curr_h) continue;
                if (grid[ny][nx] == TILE_WALL) continue;
                if (grid[ny][nx] == TILE_DOOR) continue;

                int v = model_coord_to_vertex(m, nx, ny);
                int weight = 1;
                if (grid[ny][nx] == TILE_TUNNEL) weight = 2; /* Tunel mais lento */

                /* Evita duplicatas na lista */
                if (!graph_has_edge_list(g, u, v))
                    graph_add_edge(g, u, v, weight);
            }
        }
    }
}

void graph_free(Graph *g) {
    if (!g) return;
    for (int i = 0; i < g->num_vertices; i++) {
        AdjNode *cur = g->adj_list[i];
        while (cur) {
            AdjNode *tmp = cur;
            cur = cur->next;
            free(tmp);
        }
    }
    free(g->adj_list);
    if (g->matrix_allocated) free(g->adj_matrix);
    free(g);
}

/* ============================================================
 *  QUEUE — Fila para BFS
 * ============================================================ */

Queue *queue_create(void) {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    q->size = 0;
    return q;
}

void queue_push(Queue *q, int data) {
    QueueNode *n = (QueueNode *)malloc(sizeof(QueueNode));
    n->data = data;
    n->next = NULL;
    if (q->rear) q->rear->next = n;
    else q->front = n;
    q->rear = n;
    q->size++;
}

int queue_pop(Queue *q) {
    if (!q->front) return -1;
    QueueNode *tmp = q->front;
    int data = tmp->data;
    q->front = tmp->next;
    if (!q->front) q->rear = NULL;
    free(tmp);
    q->size--;
    return data;
}

int queue_empty(Queue *q) { return q->size == 0; }

void queue_free(Queue *q) {
    while (!queue_empty(q)) queue_pop(q);
    free(q);
}

/* ============================================================
 *  MIN-HEAP — Fila de prioridade para Dijkstra
 * ============================================================ */

MinHeap *heap_create(int capacity) {
    MinHeap *h = (MinHeap *)malloc(sizeof(MinHeap));
    h->items = (HeapItem *)malloc(sizeof(HeapItem) * capacity);
    h->size = 0;
    h->capacity = capacity;
    return h;
}

static void heap_swap(HeapItem *a, HeapItem *b) {
    HeapItem tmp = *a; *a = *b; *b = tmp;
}

void heap_push(MinHeap *h, int vertex, int dist) {
    if (h->size >= h->capacity) return;
    h->items[h->size] = (HeapItem){vertex, dist};
    int i = h->size++;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (h->items[parent].dist > h->items[i].dist) {
            heap_swap(&h->items[parent], &h->items[i]);
            i = parent;
        } else break;
    }
}

HeapItem heap_pop(MinHeap *h) {
    HeapItem top = h->items[0];
    h->items[0] = h->items[--h->size];
    int i = 0;
    while (1) {
        int smallest = i;
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < h->size && h->items[l].dist < h->items[smallest].dist) smallest = l;
        if (r < h->size && h->items[r].dist < h->items[smallest].dist) smallest = r;
        if (smallest != i) { heap_swap(&h->items[i], &h->items[smallest]); i = smallest; }
        else break;
    }
    return top;
}

int heap_empty(MinHeap *h) { return h->size == 0; }

void heap_free(MinHeap *h) {
    free(h->items);
    free(h);
}

/* ============================================================
 *  BFS — Busca em Largura (IA do Pinky)
 * ============================================================ */

void bfs(Graph *g, int src, int *dist, int *prev) {
    int n = g->num_vertices;
    for (int i = 0; i < n; i++) { dist[i] = INF; prev[i] = -1; }
    dist[src] = 0;

    Queue *q = queue_create();
    queue_push(q, src);

    while (!queue_empty(q)) {
        int u = queue_pop(q);
        AdjNode *adj = g->adj_list[u];
        while (adj) {
            int v = adj->vertex;
            if (dist[v] == INF) {
                dist[v] = dist[u] + 1;
                prev[v] = u;
                queue_push(q, v);
            }
            adj = adj->next;
        }
    }
    queue_free(q);
}

/* ============================================================
 *  DFS — Busca em Profundidade (IA do Inky)
 * ============================================================ */

static int dfs_found;

static void dfs_helper(Graph *g, int cur, int dst, int *visited, int *path, int *path_len) {
    if (dfs_found) return;
    visited[cur] = 1;
    path[(*path_len)++] = cur;

    if (cur == dst) { dfs_found = 1; return; }

    AdjNode *adj = g->adj_list[cur];
    while (adj && !dfs_found) {
        if (!visited[adj->vertex]) {
            dfs_helper(g, adj->vertex, dst, visited, path, path_len);
        }
        adj = adj->next;
    }

    if (!dfs_found) (*path_len)--;
}

void dfs(Graph *g, int src, int dst, int *visited, int *path, int *path_len) {
    int n = g->num_vertices;
    for (int i = 0; i < n; i++) visited[i] = 0;
    *path_len = 0;
    dfs_found = 0;
    dfs_helper(g, src, dst, visited, path, path_len);
}

/* ============================================================
 *  DIJKSTRA — Caminho mais curto (IA do Blinky)
 * ============================================================ */

void dijkstra(Graph *g, int src, int *dist, int *prev, int *visited) {
    int n = g->num_vertices;
    memset(visited, 0, n * sizeof(int));
    for (int i = 0; i < n; i++) { dist[i] = INF; prev[i] = -1; }
    dist[src] = 0;

    MinHeap *h = heap_create(n);
    heap_push(h, src, 0);

    while (!heap_empty(h)) {
        HeapItem top = heap_pop(h);
        int u = top.vertex;
        if (visited[u]) continue;
        visited[u] = 1;

        AdjNode *adj = g->adj_list[u];
        while (adj) {
            int v = adj->vertex;
            int w = adj->weight;
            if (!visited[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                heap_push(h, v, dist[v]);
            }
            adj = adj->next;
        }
    }

    heap_free(h);
}

/* ============================================================
 *  ALGORITMOS DE ORDENACAO
 * ============================================================ */

void bubble_sort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {  /* Decrescente */
                int tmp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

void selection_sort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] > arr[max_idx]) max_idx = j;
        }
        if (max_idx != i) {
            int tmp = arr[i]; arr[i] = arr[max_idx]; arr[max_idx] = tmp;
        }
    }
}

void insertion_sort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] < key) {  /* Decrescente */
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void shell_sort(int *arr, int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i], j;
            for (j = i; j >= gap && arr[j - gap] < temp; j -= gap)
                arr[j] = arr[j - gap];
            arr[j] = temp;
        }
    }
}

static void merge(int *arr, int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int i = 0; i < n2; i++) R[i] = arr[m + 1 + i];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] >= R[j]) arr[k++] = L[i++];  /* Decrescente */
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    free(L); free(R);
}

static void merge_sort_helper(int *arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort_helper(arr, l, m);
        merge_sort_helper(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

void merge_sort(int *arr, int n) {
    if (n > 1) merge_sort_helper(arr, 0, n - 1);
}

static int qs_partition(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] >= pivot) {  /* Decrescente */
            i++;
            int tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
        }
    }
    int tmp = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = tmp;
    return i + 1;
}

void quick_sort(int *arr, int low, int high) {
    if (low < high) {
        int pi = qs_partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

static void heapify_max(int *arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && arr[l] < arr[largest]) largest = l;  /* Min-heap para decrescente */
    if (r < n && arr[r] < arr[largest]) largest = r;
    if (largest != i) {
        int tmp = arr[i]; arr[i] = arr[largest]; arr[largest] = tmp;
        heapify_max(arr, n, largest);
    }
}

void heap_sort(int *arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify_max(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        int tmp = arr[0]; arr[0] = arr[i]; arr[i] = tmp;
        heapify_max(arr, i, 0);
    }
}

/* ============================================================
 *  MODEL CORE — Inicializacao e logica do jogo
 * ============================================================ */

void model_init(GameModel *m) {
    memset(m, 0, sizeof(GameModel));
    m->lives = START_LIVES;
    m->level = 1;
    m->state = STATE_MENU;
    m->running = 1;
    m->score_tree = NULL;
    m->powerup_tree = NULL;
    m->maze_graph = NULL;
    m->score_history_count = 0;
    m->bonus_timer = 0;
    m->bonus_points = 0;
    m->bonus_x = 0;
    m->bonus_y = 0;
    m->menu_selected = 0;

    /* Pre-carrega alguns high scores na BST */
    m->score_tree = bst_insert(m->score_tree, 10000, "ACE");
    m->score_tree = bst_insert(m->score_tree, 8000,  "BOB");
    m->score_tree = bst_insert(m->score_tree, 6000,  "CAT");
    m->score_tree = bst_insert(m->score_tree, 4000,  "DAN");
    m->score_tree = bst_insert(m->score_tree, 2000,  "EVE");

    /* Power-ups iniciais na AVL */
    m->powerup_tree = avl_insert(m->powerup_tree, 1, 0);  /* Speed boost */
    m->powerup_tree = avl_insert(m->powerup_tree, 2, 0);  /* Double points */
    m->powerup_tree = avl_insert(m->powerup_tree, 3, 0);  /* Extra time */
    m->powerup_tree = avl_insert(m->powerup_tree, 4, 0);  /* Ghost freeze */
}

/* ============================================================
 *  GERADOR DE LABIRINTO ALEATÓRIO
 * ============================================================ */

void model_generate_random_maze(GameModel *m) {
    /* Dimensões crescentes a partir do original (28x31), max 40x40 */
    int min_w = 28, min_h = 31;
    m->curr_w = min_w + (rand() % ((MAP_W - min_w) / 2 + 1)) * 2;
    m->curr_h = min_h + (rand() % ((MAP_H - min_h) / 2 + 1)) * 2;

    if (m->curr_w > MAP_W) m->curr_w = MAP_W;
    if (m->curr_h > MAP_H) m->curr_h = MAP_H;

    /* Inicializa com paredes */
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            m->grid[y][x] = TILE_WALL;
        }
    }

    /* DFS para cavar caminhos (apenas em um lado para manter simetria) */
    int half_w = m->curr_w / 2;
    int *stack_x = malloc(MAP_W * MAP_H * sizeof(int));
    int *stack_y = malloc(MAP_W * MAP_H * sizeof(int));
    int top = 0;

    int start_x = 1, start_y = 1;
    m->grid[start_y][start_x] = TILE_EMPTY;
    stack_x[top] = start_x; stack_y[top] = start_y; top++;

    int dirs[4][2] = {{0,-2},{0,2},{-2,0},{2,0}};

    while (top > 0) {
        int cx = stack_x[top-1], cy = stack_y[top-1];
        int avail[4], n_avail = 0;

        for (int i = 0; i < 4; i++) {
            int nx = cx + dirs[i][0], ny = cy + dirs[i][1];
            /* Permite chegar ate a borda do meio (half_w) para garantir conexao no espelhamento */
            if (nx > 0 && nx <= half_w && ny > 0 && ny < m->curr_h - 1) {
                if (m->grid[ny][nx] == TILE_WALL) {
                    avail[n_avail++] = i;
                }
            }
        }

        if (n_avail > 0) {
            int d = avail[rand() % n_avail];
            int nx = cx + dirs[d][0], ny = cy + dirs[d][1];
            m->grid[cy + dirs[d][1]/2][cx + dirs[d][0]/2] = TILE_EMPTY;
            m->grid[ny][nx] = TILE_EMPTY;
            stack_x[top] = nx; stack_y[top] = ny; top++;
        } else {
            top--;
        }
    }
    free(stack_x); free(stack_y);

    /* Garante que o labirinto chegue na linha de espelhamento em varios pontos */
    for (int y = 1; y < m->curr_h - 1; y += 2) {
        if (m->grid[y][half_w - 1] == TILE_EMPTY || m->grid[y][half_w - 2] == TILE_EMPTY) {
            m->grid[y][half_w] = TILE_EMPTY;
        }
    }
    /* Adiciona conexoes horizontais extras para garantir acessibilidade */
    for (int y = 2; y < m->curr_h - 2; y += 3) {
        for (int x = half_w - 5; x <= half_w + 5; x++) {
            if (x >= 1 && x < m->curr_w - 1 && m->grid[y][x] == TILE_WALL) {
                int neighbors = 0;
                if (x > 0 && m->grid[y][x-1] == TILE_EMPTY) neighbors++;
                if (x < m->curr_w - 1 && m->grid[y][x+1] == TILE_EMPTY) neighbors++;
                if (y > 0 && m->grid[y-1][x] == TILE_EMPTY) neighbors++;
                if (y < m->curr_h - 1 && m->grid[y+1][x] == TILE_EMPTY) neighbors++;
                if (neighbors >= 2) m->grid[y][x] = TILE_EMPTY;
            }
        }
    }

    /* Adiciona caminhos extras para criar loops e garantir acessibilidade */
    for (int i = 0; i < (m->curr_w * m->curr_h) / 15; i++) {
        int rx = 1 + rand() % (half_w);
        int ry = 1 + rand() % (m->curr_h - 2);
        if (m->grid[ry][rx] == TILE_WALL) {
            int neighbors = 0;
            if (ry > 0 && m->grid[ry-1][rx] == TILE_EMPTY) neighbors++;
            if (ry < m->curr_h-1 && m->grid[ry+1][rx] == TILE_EMPTY) neighbors++;
            if (rx > 0 && m->grid[ry][rx-1] == TILE_EMPTY) neighbors++;
            if (rx < m->curr_w-1 && m->grid[ry][rx+1] == TILE_EMPTY) neighbors++;
            if (neighbors >= 2) m->grid[ry][rx] = TILE_EMPTY;
        }
    }

    /* Espelha o labirinto para simetria horizontal */
    for (int y = 1; y < m->curr_h - 1; y++) {
        for (int x = 1; x <= half_w; x++) {
            m->grid[y][m->curr_w - 1 - x] = m->grid[y][x];
        }
    }

    /* Limpa o centro para a Ghost House */
    int mid_x = m->curr_w / 2, mid_y = m->curr_h / 2;
    for (int dy = -2; dy <= 2; dy++) {
        for (int dx = -3; dx <= 3; dx++) {
            m->grid[mid_y + dy][mid_x + dx] = TILE_EMPTY;
        }
    }
    /* Ghost House Paredes */
    for (int dx = -3; dx <= 3; dx++) {
        m->grid[mid_y - 2][mid_x + dx] = TILE_WALL;
        m->grid[mid_y + 2][mid_x + dx] = TILE_WALL;
    }
    for (int dy = -2; dy <= 2; dy++) {
        m->grid[mid_y + dy][mid_x - 3] = TILE_WALL;
        m->grid[mid_y + dy][mid_x + 3] = TILE_WALL;
    }
    m->grid[mid_y - 2][mid_x] = TILE_DOOR;

    /* Conecta Ghost House ao labirinto principal (garante saída) */
    m->grid[mid_y - 3][mid_x] = TILE_EMPTY;
    m->grid[mid_y - 4][mid_x] = TILE_EMPTY;

    /* Posiciona Tunnels */
    int tunnel_y = mid_y;
    m->grid[tunnel_y][0] = TILE_TUNNEL;
    m->grid[tunnel_y][m->curr_w - 1] = TILE_TUNNEL;
    m->grid[tunnel_y][1] = TILE_EMPTY;
    m->grid[tunnel_y][m->curr_w - 2] = TILE_EMPTY;

    /* Preenche com pellets e power-ups */
    m->pellets_left = 0;
    m->total_pellets = 0;
    for (int y = 1; y < m->curr_h - 1; y++) {
        for (int x = 1; x < m->curr_w - 1; x++) {
            if (m->grid[y][x] == TILE_EMPTY) {
                /* Evita pellets na ghost house e arredores imediatos */
                if (abs(y - mid_y) > 3 || abs(x - mid_x) > 4) {
                    m->grid[y][x] = TILE_PELLET;
                    m->pellets_left++; m->total_pellets++;
                }
            }
        }
    }

    /* 4 Power-ups nos cantos */
    int corners[4][2] = {{1,1}, {m->curr_w-2, 1}, {1, m->curr_h-2}, {m->curr_w-2, m->curr_h-2}};
    for (int i = 0; i < 4; i++) {
        int cx = corners[i][0], cy = corners[i][1];
        if (m->grid[cy][cx] != TILE_WALL) {
            m->grid[cy][cx] = TILE_POWER;
        }
    }

    /* Entidades */
    m->pacman.start_x = mid_x;
    m->pacman.start_y = mid_y + 5;
    if (m->pacman.start_y >= m->curr_h - 1) m->pacman.start_y = m->curr_h - 2;

    if (!model_is_walkable(m, m->pacman.start_x, m->pacman.start_y, 0) ||
        is_in_ghost_house(m, m->pacman.start_x, m->pacman.start_y)) {
        int best_x = m->pacman.start_x;
        int best_y = m->pacman.start_y;
        int best_dist = m->curr_w + m->curr_h;
        for (int y = 0; y < m->curr_h; y++) {
            for (int x = 0; x < m->curr_w; x++) {
                if (!model_is_walkable(m, x, y, 0)) continue;
                if (is_in_ghost_house(m, x, y)) continue;
                int dist = abs(x - mid_x) + abs(y - (mid_y + 5));
                if (dist < best_dist) {
                    best_dist = dist;
                    best_x = x;
                    best_y = y;
                }
            }
        }
        m->pacman.start_x = best_x;
        m->pacman.start_y = best_y;
    }

    m->ghosts[0].e.start_x = mid_x;   m->ghosts[0].e.start_y = mid_y - 3;
    m->ghosts[1].e.start_x = mid_x-1; m->ghosts[1].e.start_y = mid_y;
    m->ghosts[2].e.start_x = mid_x;   m->ghosts[2].e.start_y = mid_y;
    m->ghosts[3].e.start_x = mid_x+1; m->ghosts[3].e.start_y = mid_y;

    model_reset_positions(m);
}

static void place_pending_power_fruit(GameModel *m) {
    if (!m->pending_extra_power) return;

    int power_count = 0;
    int pellet_count = 0;
    for (int y = 0; y < m->curr_h; y++) {
        for (int x = 0; x < m->curr_w; x++) {
            if (m->grid[y][x] == TILE_POWER) power_count++;
            else if (m->grid[y][x] == TILE_PELLET) pellet_count++;
        }
    }

    if (power_count >= 10 || pellet_count == 0) {
        m->pending_extra_power = 0;
        return;
    }

    int target = rand() % pellet_count;
    for (int y = 0; y < m->curr_h; y++) {
        for (int x = 0; x < m->curr_w; x++) {
            if (m->grid[y][x] != TILE_PELLET) continue;
            if (target == 0) {
                m->grid[y][x] = TILE_POWER;
                m->pending_extra_power = 0;
                return;
            }
            target--;
        }
    }

    m->pending_extra_power = 0;
}

void model_load_map(GameModel *m) {
    if (m->level > 1) {
        model_generate_random_maze(m);
    } else {
        m->curr_w = 28; /* Original W */
        m->curr_h = 31; /* Original H */
        m->pellets_left = 0;
        m->total_pellets = 0;

        /* Limpa o grid primeiro */
        for (int y = 0; y < MAP_H; y++)
            for (int x = 0; x < MAP_W; x++)
                m->grid[y][x] = TILE_EMPTY;

        for (int y = 0; y < 31; y++) {
            for (int x = 0; x < 28; x++) {
                char c = raw_map[y][x];
                switch (c) {
                    case '#': m->grid[y][x] = TILE_WALL; break;
                    case '.': m->grid[y][x] = TILE_PELLET; m->pellets_left++; m->total_pellets++; break;
                    case 'o': m->grid[y][x] = TILE_POWER; m->pellets_left++; m->total_pellets++; break;
                    case '-': m->grid[y][x] = TILE_DOOR; break;
                    case 'T': m->grid[y][x] = TILE_TUNNEL; break;
                    case 'G': m->grid[y][x] = TILE_EMPTY; break;
                    default:  m->grid[y][x] = TILE_EMPTY; break;
                }
            }
        }

        /* Pac-Man */
        m->pacman = (Entity){14, 23, 0, 0, 14, 23};

        /* Fantasmas */
        m->ghosts[0].e = (Entity){14, 11, -1, 0, 14, 11};
        m->ghosts[0].symbol = 'B'; m->ghosts[0].vulnerable = 0;
        m->ghosts[0].eaten = 0; m->ghosts[0].in_house = 0; m->ghosts[0].release_timer = 0;

        m->ghosts[1].e = (Entity){13, 14, 0, -1, 13, 14};
        m->ghosts[1].symbol = 'P'; m->ghosts[1].vulnerable = 0;
        m->ghosts[1].eaten = 0; m->ghosts[1].in_house = 1; m->ghosts[1].release_timer = 30;

        m->ghosts[2].e = (Entity){14, 14, 0, -1, 14, 14};
        m->ghosts[2].symbol = 'I'; m->ghosts[2].vulnerable = 0;
        m->ghosts[2].eaten = 0; m->ghosts[2].in_house = 1; m->ghosts[2].release_timer = 60;

        m->ghosts[3].e = (Entity){15, 14, 0, -1, 15, 14};
        m->ghosts[3].symbol = 'C'; m->ghosts[3].vulnerable = 0;
        m->ghosts[3].eaten = 0; m->ghosts[3].in_house = 1; m->ghosts[3].release_timer = 90;

        m->desired_dx = m->desired_dy = 0;
        m->current_dx = m->current_dy = 0;
        m->power_timer = 0;
        m->ghost_eat_combo = 0;
        m->frame_count = 0;
        m->ready_timer = 25;

        m->pepper_active = 0;
        m->pepper_spawn_timer = 0;
        m->pepper_effect_timer = 0;
        m->ice_active = 0;
        m->ice_spawn_timer = 0;
        m->freeze_timer = 0;
    }

    /* Constroi o grafo do labirinto */
    if (m->pending_extra_power) place_pending_power_fruit(m);

    if (m->maze_graph) graph_free(m->maze_graph);
    m->maze_graph = graph_create(MAP_W * MAP_H);
    graph_build_from_map(m, m->grid);
}

int model_is_walkable(GameModel *m, int x, int y, int for_ghost) {
    if (x < 0 || x >= m->curr_w) {
        if (y == m->curr_h / 2) return 1; /* Tunnel row assumes center row */
        return 0;
    }
    if (y < 0 || y >= m->curr_h) return 0;
    if (m->grid[y][x] == TILE_WALL) return 0;
    if (!for_ghost && m->grid[y][x] == TILE_DOOR) return 0;
    return 1;
}

static void wrap_entity(GameModel *m, Entity *e) {
    if (e->x < 0) e->x = m->curr_w - 1;
    if (e->x >= m->curr_w) e->x = 0;
}

void model_reset_positions(GameModel *m) {
    m->pacman.x = m->pacman.start_x;
    m->pacman.y = m->pacman.start_y;
    m->current_dx = m->current_dy = 0;
    m->desired_dx = m->desired_dy = 0;

    int mid_x = m->curr_w / 2;
    int mid_y = m->curr_h / 2;

    m->ghosts[0].e = (Entity){mid_x,   mid_y - 3, -1, 0, mid_x,   mid_y - 3};
    m->ghosts[1].e = (Entity){mid_x-1, mid_y,      0, -1, mid_x-1, mid_y};
    m->ghosts[2].e = (Entity){mid_x,   mid_y,      0, -1, mid_x,   mid_y};
    m->ghosts[3].e = (Entity){mid_x+1, mid_y,      0, -1, mid_x+1, mid_y};

    for (int i = 0; i < GHOSTS; i++) {
        m->ghosts[i].vulnerable = 0;
        m->ghosts[i].eaten = 0;
        m->ghosts[i].in_house = (i > 0);
        m->ghosts[i].release_timer = i * 30;
    }
    m->ghosts[0].release_timer = 0;
    m->ghosts[0].in_house = 0;

    m->power_timer = 0;
    m->ghost_eat_combo = 0;
    m->ready_timer = 25;
}

void model_move_pacman(GameModel *m) {
    if (model_is_walkable(m, m->pacman.x + m->desired_dx, m->pacman.y + m->desired_dy, 0)) {
        m->current_dx = m->desired_dx;
        m->current_dy = m->desired_dy;
    }

    if (model_is_walkable(m, m->pacman.x + m->current_dx, m->pacman.y + m->current_dy, 0)) {
        m->pacman.x += m->current_dx;
        m->pacman.y += m->current_dy;
        wrap_entity(m, &m->pacman);
    }

    if (m->grid[m->pacman.y][m->pacman.x] == TILE_PELLET) {
        m->grid[m->pacman.y][m->pacman.x] = TILE_EMPTY;
        m->score += 10;
        m->pellets_left--;

        /* Registra score no historico para sorting demos */
        if (m->score_history_count < MAX_SCORES)
            m->score_history[m->score_history_count++] = m->score;

    } else if (m->grid[m->pacman.y][m->pacman.x] == TILE_POWER) {
        m->grid[m->pacman.y][m->pacman.x] = TILE_EMPTY;
        m->score += 50;
        m->pellets_left--;
        /* Retorna o tempo para 10 segundos (88 frames a 113ms) */
        m->power_timer = 88; 
        m->ghost_eat_combo = 0;

        for (int i = 0; i < GHOSTS; i++) {
            /* Todos os fantasmas ficam vulneráveis novamente */
            m->ghosts[i].vulnerable = 1;
            m->ghosts[i].eaten = 0;
        }

        /* Coleta power-up na AVL */
        int pu_type = (rand() % 4) + 1;
        m->powerup_tree = avl_insert(m->powerup_tree, pu_type, 1);
    }

    if (m->score > m->high_score) m->high_score = m->score;
}

/* Usa os algoritmos de grafo para decidir a direcao dos fantasmas */
static void ghost_get_next_dir(GameModel *m, int ghost_idx, int tx, int ty, int *out_dx, int *out_dy) {
    Ghost *g = &m->ghosts[ghost_idx];
    int src = model_coord_to_vertex(m, g->e.x, g->e.y);
    int dst = model_coord_to_vertex(m, tx, ty);
    int next_vertex = -1;

    if (src == dst) { *out_dx = 0; *out_dy = 0; return; }

    if (ghost_idx == 0 && !g->vulnerable) {
        /* BLINKY: usa Dijkstra */
        dijkstra(m->maze_graph, src, m->dijkstra_dist, m->dijkstra_prev, m->search_visited);
        int cur = dst;
        while (cur != -1 && m->dijkstra_prev[cur] != src && m->dijkstra_prev[cur] != -1)
            cur = m->dijkstra_prev[cur];
        if (cur != -1 && m->dijkstra_prev[cur] == src)
            next_vertex = cur;

    } else if (ghost_idx == 1 && !g->vulnerable) {
        /* PINKY: usa BFS */
        bfs(m->maze_graph, src, m->bfs_dist, m->bfs_prev);
        int cur = dst;
        while (cur != -1 && m->bfs_prev[cur] != src && m->bfs_prev[cur] != -1)
            cur = m->bfs_prev[cur];
        if (cur != -1 && m->bfs_prev[cur] == src)
            next_vertex = cur;

    } else if (ghost_idx == 2 && !g->vulnerable) {
        /* INKY: usa DFS — dá um caminho válido qualquer, propositalmente menos eficiente que BFS/Dijkstra para comparar algoritmos */
        int *visited = calloc(MAP_W * MAP_H, sizeof(int));
        dfs(m->maze_graph, src, dst, visited, m->dfs_path, &m->dfs_path_len);
        free(visited);
        if (m->dfs_path_len >= 2)
            next_vertex = m->dfs_path[1];
    }

    if (next_vertex >= 0) {
        int nx, ny;
        model_vertex_to_coord(m, next_vertex, &nx, &ny);
        *out_dx = nx - g->e.x;
        *out_dy = ny - g->e.y;

        /* Corrige wrap do tunel */
        if (*out_dx > 1) *out_dx = -1;
        if (*out_dx < -1) *out_dx = 1;
        return;
    }

    /* Fallback: Manhattan simples (Clyde e vulneraveis) */
    int dirs[4][2] = {{0,-1},{-1,0},{0,1},{1,0}};
    int best_d = g->vulnerable ? -1 : INF;
    *out_dx = g->e.dx; *out_dy = g->e.dy;

    for (int i = 0; i < 4; i++) {
        int dx = dirs[i][0], dy = dirs[i][1];
        if (dx == -g->e.dx && dy == -g->e.dy) continue;
        int nx = g->e.x + dx, ny = g->e.y + dy;
        if (!model_is_walkable(m, nx, ny, 1)) continue;
        int dist = manhattan((nx + MAP_W) % MAP_W, ny, tx, ty);

        if (!g->vulnerable && dist < best_d) {
            best_d = dist; *out_dx = dx; *out_dy = dy;
        } else if (g->vulnerable && dist > best_d) {
            best_d = dist; *out_dx = dx; *out_dy = dy;
        }
    }

    /* Fallback final */
    if (!model_is_walkable(m, g->e.x + *out_dx, g->e.y + *out_dy, 1)) {
        for (int i = 0; i < 4; i++) {
            if (model_is_walkable(m, g->e.x + dirs[i][0], g->e.y + dirs[i][1], 1)) {
                *out_dx = dirs[i][0]; *out_dy = dirs[i][1]; break;
            }
        }
    }
}

void model_move_ghosts(GameModel *m) {
    /* Shell sort nos fantasmas por distancia ao Pac-Man (para prioridade de update) */
    int order[GHOSTS] = {0, 1, 2, 3};
    int dists[GHOSTS];
    for (int i = 0; i < GHOSTS; i++)
        dists[i] = manhattan(m->ghosts[i].e.x, m->ghosts[i].e.y, m->pacman.x, m->pacman.y);

    /* Shell sort por distancia */
    for (int gap = GHOSTS / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < GHOSTS; i++) {
            int tmp_o = order[i], tmp_d = dists[i], j;
            for (j = i; j >= gap && dists[j - gap] > tmp_d; j -= gap) {
                order[j] = order[j - gap];
                dists[j] = dists[j - gap];
            }
            order[j] = tmp_o;
            dists[j] = tmp_d;
        }
    }

    /* Identifica o fantasma mais proximo da pimenta se ela estiver ativa */
    int closest_to_pepper = -1;
    if (m->pepper_active) {
        int min_d = 9999;
        for (int i = 0; i < GHOSTS; i++) {
            if (m->ghosts[i].in_house) continue;
            int d = manhattan(m->ghosts[i].e.x, m->ghosts[i].e.y, m->pepper_x, m->pepper_y);
            if (d < min_d) { min_d = d; closest_to_pepper = i; }
        }
    }

    for (int idx = 0; idx < GHOSTS; idx++) {
        int i = order[idx];
        Ghost *g = &m->ghosts[i];

        /* Em modo Facil, fantasmas sao 25% mais lentos (pulam 1 a cada 4 frames) */
        if (m->difficulty == 0 && (m->frame_count % 4 == 0)) continue;

        /* Se o gelo estiver ativo (freeze_timer > 0), fantasmas nao se movem */
        if (m->freeze_timer > 0) continue;

        /* Fantasma na ghost house: espera timer */
        if (g->in_house) {
            if (g->release_timer > 0) { g->release_timer--; continue; }
            /* Sai da ghost house */
            g->e.x = 14; g->e.y = 11;
            g->e.dx = (rand() % 2) ? 1 : -1;
            g->e.dy = 0;
            g->in_house = 0;
            continue;
        }

        /* Efeito da pimenta (ativo enquanto presente no mapa): fantasmas 10% mais rápidos */
        int extra_move = 0;
        if (m->pepper_active && (m->frame_count % 10 == 0)) extra_move = 1;

        for (int step = 0; step < 1 + extra_move; step++) {
            /* Vulneraveis se movem mais devagar */
            if (g->vulnerable && (m->frame_count + step) % 2 != 0) continue;

            int tx = m->pacman.x, ty = m->pacman.y;

            /* Se for o escolhido para pegar a pimenta, ignora Pac-Man */
            if (i == closest_to_pepper && m->pepper_active) {
                tx = m->pepper_x; ty = m->pepper_y;
            } else {
                /* Targeting diferenciado normal */
                switch (i) {
                    case 0: break; /* Blinky: direto */
                    case 1: /* Pinky: 4 tiles a frente */
                        tx += m->current_dx * 4;
                        ty += m->current_dy * 4;
                        break;
                    case 2: /* Inky: reflexo de Blinky */
                        tx = m->pacman.x + m->current_dx * 2;
                        ty = m->pacman.y + m->current_dy * 2;
                        tx = 2 * tx - m->ghosts[0].e.x;
                        ty = 2 * ty - m->ghosts[0].e.y;
                        break;
                    case 3: /* Clyde: foge se perto */
                        if (manhattan(g->e.x, g->e.y, m->pacman.x, m->pacman.y) < 8) {
                            tx = 0; ty = MAP_H - 1;
                        }
                        break;
                }
            }

            if (tx < 0) tx = 0;
            if (tx >= MAP_W) tx = MAP_W - 1;
            if (ty < 0) ty = 0;
            if (ty >= MAP_H) ty = MAP_H - 1;

            int ndx, ndy;
            ghost_get_next_dir(m, i, tx, ty, &ndx, &ndy);
            g->e.dx = ndx; g->e.dy = ndy;

            if (model_is_walkable(m, g->e.x + g->e.dx, g->e.y + g->e.dy, 1)) {
                g->e.x += g->e.dx;
                g->e.y += g->e.dy;
                wrap_entity(m, &g->e);
            }

            /* Verifica se pegou a pimenta: COLETA ENCERRA O EFEITO */
            if (m->pepper_active && g->e.x == m->pepper_x && g->e.y == m->pepper_y) {
                m->pepper_active = 0;
                m->pepper_spawn_timer = 0; /* Começa contagem para o próximo spawn */
                view_draw_cell(m, m->pepper_x, m->pepper_y);
            }
        }
    }
}

int model_check_collisions(GameModel *m) {
    for (int i = 0; i < GHOSTS; i++) {
        if (m->ghosts[i].e.x == m->pacman.x && m->ghosts[i].e.y == m->pacman.y) {
            if (m->ghosts[i].vulnerable) {
                m->ghost_eat_combo++;
                m->score += 200 * m->ghost_eat_combo;
                if (m->score > m->high_score) m->high_score = m->score;

                m->ghosts[i].e.x = m->ghosts[i].e.start_x;
                m->ghosts[i].e.y = m->ghosts[i].e.start_y;
                m->ghosts[i].vulnerable = 0;
                m->ghosts[i].eaten = 1;
                m->ghosts[i].in_house = 1;
                m->ghosts[i].release_timer = 15;
                return 200 * m->ghost_eat_combo;  /* Retorna bonus para exibir */
            } else {
                m->lives--;
                if (m->lives <= 0) {
                    m->state = STATE_GAMEOVER;

                    /* Insere score final na BST */
                    m->score_tree = bst_insert(m->score_tree, m->score, "YOU");

                    /* Remove score mais baixo se BST ficou grande */
                    if (bst_count(m->score_tree) > 10) {
                        BSTNode *mn = bst_min(m->score_tree);
                        if (mn) m->score_tree = bst_remove(m->score_tree, mn->score);
                    }
                } else {
                    m->state = STATE_DYING;
                    m->death_anim = 0;
                }
                return -1;
            }
        }
    }
    return 0;
}

void model_free(GameModel *m) {
    bst_free(m->score_tree);
    avl_free(m->powerup_tree);
    if (m->maze_graph) graph_free(m->maze_graph);
    m->score_tree = NULL;
    m->powerup_tree = NULL;
    m->maze_graph = NULL;
}

/*
 * ============================================================
 *  VIEW — Interface visual com ncurses
 * ============================================================
 *  Melhorias:
 *  - Usando ncurses para interface gráfica
 *  - Paleta de cores
 *  - Borda decorativa ao redor do mapa
 *  - Painel lateral com info de estruturas em tempo real
 *  - Menu reformulado com opcao auto-play
 *  - HUD mais limpo com separadores visuais
 *  - Tela de scores com exibicao da BST
 *  - Animacoes mais suaves
 * ============================================================
 */

// #include "pacman.h"

/* ======================== PLATAFORMA ======================== */

#ifndef _WIN32
static struct termios orig_termios;
#endif

/* Sprites opcionais em emoji (podem variar largura por terminal) */
static int g_use_emoji = 0;

void sleep_ms(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

void enable_ansi(void) {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, mode);
    SetConsoleOutputCP(65001);
#endif
}

int kbhit_custom(void) {
#ifdef _WIN32
    return _kbhit();
#else
    int ch = getchar();
    if (ch != EOF) { ungetc(ch, stdin); return 1; }
    return 0;
#endif
}

int getch_custom(void) {
#ifdef _WIN32
    return _getch();
#else
    return getchar();
#endif
}

int manhattan(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

/* ======================== TERMINAL ======================== */

static void move_cursor(int x, int y) { printf("\033[%d;%dH", y + 1, x + 1); }
static void hide_cursor(void)  { printf("\033[?25l"); }
static void show_cursor(void)  { printf("\033[?25h"); }

void view_clear(void) { printf("\033[2J\033[H"); }
void view_flush(void) { fflush(stdout); }

void view_init(void) {
    enable_ansi();

    /*
     * Reduz flicker no console (especialmente no Windows Terminal):
     * acumula os vários printf do frame em buffer e dá flush 1x/frame.
     */
    setvbuf(stdout, NULL, _IOFBF, 1 << 20);

    /* Ativa modo emoji via variável de ambiente: PACMAN_EMOJI=1 */
    {
        const char *e = getenv("PACMAN_EMOJI");
        if (e && e[0] == '1') g_use_emoji = 1;
    }
#ifndef _WIN32
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
#endif
    hide_cursor();
    /* Fundo preto total */
    printf("\033[40m");
}

void view_cleanup(void) {
    show_cursor();
    printf(CLR_RESET "\033[49m");
#ifndef _WIN32
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
#endif
}

/* ======================== PRIMITIVAS ======================== */

static void print_abs(int col, int row, const char *color, const char *str) {
    move_cursor(col, row);
    printf("%s%s%s", color, str, CLR_RESET);
}

/* ======================== BORDA DO MAPA ======================== */

static void view_draw_map_border(GameModel *m) {
    /* Calcula posicoes da borda ao redor do mapa */
    int left   = OFFSET_X - 1;
    int top    = OFFSET_Y - 1;
    int right  = OFFSET_X + m->curr_w * CELL_W;
    int bottom = OFFSET_Y + m->curr_h;

    /* Linha superior com titulo */
    move_cursor(left, top);
    printf("%s╔", CLR_WALL);
    for (int i = 0; i < m->curr_w * CELL_W; i++) printf("═");
    printf("╗%s", CLR_RESET);

    /* Linhas laterais */
    for (int row = top + 1; row < bottom; row++) {
        move_cursor(left, row);
        printf("%s║%s", CLR_WALL, CLR_RESET);
        move_cursor(right, row);
        printf("%s║%s", CLR_WALL, CLR_RESET);
    }

    /* Linha inferior */
    move_cursor(left, bottom);
    printf("%s╚", CLR_WALL);
    for (int i = 0; i < m->curr_w * CELL_W; i++) printf("═");
    printf("╝%s", CLR_RESET);
}

/* ======================== HEADER TOP ======================== */

static void view_draw_header(GameModel *m) {
    /* Linha 1: titulo e scores */
    move_cursor(OFFSET_X, 1);
    printf("%s 1UP %s", CLR_DIM, CLR_RESET);
    move_cursor(OFFSET_X + 4, 1);
    printf("%s%8d%s", CLR_SCORE, m->score, CLR_RESET);

    /* Titulo centralizado */
    int title_col = OFFSET_X + m->curr_w * CELL_W / 2 - 5;
    move_cursor(title_col, 1);
    printf("%sPAC-MAN%s", CLR_TITLE, CLR_RESET);

    move_cursor(OFFSET_X + m->curr_w * CELL_W - 18, 1);
    printf("%sHI-SCORE%s", CLR_DIM, CLR_RESET);
    move_cursor(OFFSET_X + m->curr_w * CELL_W - 8, 1);
    printf("%s%8d%s", CLR_SCORE, m->high_score, CLR_RESET);

    /* Linha 2: separador + info de nivel */
    move_cursor(OFFSET_X, 2);
    printf("%s", CLR_DIM);
    for (int i = 0; i < m->curr_w * CELL_W; i++) printf("─");
    printf("%s", CLR_RESET);

    /* Linha 3: vidas e nivel */
    move_cursor(OFFSET_X, 3);
    printf("                                                                ");
    move_cursor(OFFSET_X, 3);
    printf("%sVIDAS:%s ", CLR_DIM, CLR_RESET);
    for (int i = 0; i < m->lives - 1 && i < 5; i++)
        printf("%sᗧ %s", CLR_PACMAN, CLR_RESET);

    /* Auto-play badge */
    if (m->auto_play) {
        move_cursor(OFFSET_X + m->curr_w * CELL_W / 2 - 6, 3);
        printf("%s[ AUTO-PLAY ]%s", CLR_AUTO_TAG, CLR_RESET);
    }

    move_cursor(OFFSET_X + m->curr_w * CELL_W - 8, 3);
    printf("%sLV %2d%s", CLR_CYAN, m->level, CLR_RESET);
}

/* ======================== MAPA ======================== */

void view_draw_cell(GameModel *m, int x, int y) {
    /* Pimenta tem prioridade visual */
    if (m->pepper_active && x == m->pepper_x && y == m->pepper_y) {
        move_cursor(OFFSET_X + x * CELL_W, OFFSET_Y + y);
        if (g_use_emoji) printf("🌶️ ");
        else            printf("%s P%s", CLR_BLINKY, CLR_RESET);
        return;
    }

    /* Gelo tem prioridade visual */
    if (m->ice_active && x == m->ice_x && y == m->ice_y) {
        move_cursor(OFFSET_X + x * CELL_W, OFFSET_Y + y);
        if (g_use_emoji) printf("🧊 ");
        else            printf("%s █%s", CLR_CYAN, CLR_RESET);
        return;
    }

    int tile = m->grid[y][x];
    switch (tile) {
        case TILE_WALL:
            move_cursor(OFFSET_X + x * CELL_W, OFFSET_Y + y);
            if (g_use_emoji) printf("%s🟦 %s", CLR_WALL, CLR_RESET);
            else            printf("%s▓▓%s", CLR_WALL, CLR_RESET);
            break;
        case TILE_PELLET:
            move_cursor(OFFSET_X + x * CELL_W, OFFSET_Y + y);
            if (g_use_emoji) printf("%s• %s", CLR_PELLET, CLR_RESET);
            else            printf("%s ·%s", CLR_PELLET, CLR_RESET);
            break;
        case TILE_POWER:
            move_cursor(OFFSET_X + x * CELL_W, OFFSET_Y + y);
            if (m->frame_count % 20 < 10)
                if (g_use_emoji) printf("%s🍒 %s", CLR_POWER, CLR_RESET);
                else            printf("%s ●%s", CLR_POWER, CLR_RESET);
            else
                printf("  ");
            break;
        case TILE_DOOR:
            move_cursor(OFFSET_X + x * CELL_W, OFFSET_Y + y);
            if (g_use_emoji) printf("%s⬜ %s", CLR_DOOR, CLR_RESET);
            else            printf("%s──%s", CLR_DOOR, CLR_RESET);
            break;
        default:
            move_cursor(OFFSET_X + x * CELL_W, OFFSET_Y + y);
            printf("  ");
            break;
    }
}

void view_draw_map(GameModel *m) {
    for (int y = 0; y < m->curr_h; y++)
        for (int x = 0; x < m->curr_w; x++)
            view_draw_cell(m, x, y);
    view_draw_map_border(m);
}

/* ======================== ENTIDADES ======================== */

static const char *pacman_sprite(GameModel *m) {
    if (g_use_emoji) {
        /* Emoji costuma ser maior e já “vende” a ideia, sem direção */
        return ((m->frame_count / 3) % 2 == 0) ? "😋 " : "⚪ ";
    }
    int anim = (m->frame_count / 3) % 4;
    int dx = m->current_dx, dy = m->current_dy;
    if (dx == 0 && dy == 0) dx = 1;
    if (anim == 0 || anim == 2) {
        if (dx > 0) return "ᗧ ";
        if (dx < 0) return " ᗤ";
        if (dy < 0) return "ᗢ ";
        return "ᗣ ";
    }
    return "● ";
}

static const char *ghost_sprite(Ghost *g, int frame) {
    if (g_use_emoji) {
        if (g->vulnerable) return (frame % 6 < 3) ? "🥶 " : "👻 ";
        return "👻 ";
    }
    if (g->vulnerable) {
        /* Pisca quando prestes a acabar o poder */
        return (frame % 6 < 3) ? "ᗣ " : "◌ ";
    }
    return "ᗣ ";
}

static const char *ghost_color(int i, Ghost *g, int frame) {
    if (g->vulnerable) {
        return (frame % 8 < 4) ? CLR_VULN : CLR_VULN2;
    }
    switch (i) {
        case 0: return CLR_BLINKY;
        case 1: return CLR_PINKY;
        case 2: return CLR_INKY;
        case 3: return CLR_CLYDE;
    }
    return CLR_RESET;
}

void view_draw_entities(GameModel *m) {
    for (int i = 0; i < GHOSTS; i++) {
        if (m->ghosts[i].in_house && m->ghosts[i].release_timer > 0) continue;
        Ghost *g = &m->ghosts[i];
        move_cursor(OFFSET_X + g->e.x * CELL_W, OFFSET_Y + g->e.y);
        printf("%s%s%s", ghost_color(i, g, m->frame_count),
               ghost_sprite(g, m->frame_count), CLR_RESET);
    }
    /* Pac-Man por cima */
    move_cursor(OFFSET_X + m->pacman.x * CELL_W, OFFSET_Y + m->pacman.y);
    printf("%s%s%s", CLR_PACMAN, pacman_sprite(m), CLR_RESET);
}

void view_erase_entities(GameModel *m) {
    view_draw_cell(m, m->pacman.x, m->pacman.y);
    for (int i = 0; i < GHOSTS; i++) {
        if (m->ghosts[i].in_house && m->ghosts[i].release_timer > 0) continue;
        view_draw_cell(m, m->ghosts[i].e.x, m->ghosts[i].e.y);
    }
}

/* ======================== PAINEL LATERAL ======================== */

/* Coluna X do painel lateral */
#define PANEL_X  (OFFSET_X + MAP_W * CELL_W + 3)
#define PANEL_W  18

static void panel_line(int row, const char *label, const char *val_color, const char *val) {
    int px = PANEL_X;
    int py = row;
    move_cursor(px, py);
    printf("%s│%s %-9s %s%-6s%s %s│%s",
           CLR_PANEL_BORDER, CLR_RESET,
           label,
           val_color, val, CLR_RESET,
           CLR_PANEL_BORDER, CLR_RESET);
}

static void panel_separator(int row) {
    move_cursor(PANEL_X, row);
    printf("%s├──────────────────┤%s", CLR_PANEL_BORDER, CLR_RESET);
}

static void panel_header(int row, const char *text) {
    move_cursor(PANEL_X, row);
    printf("%s│%s %s%-16s%s %s│%s",
           CLR_PANEL_BORDER, CLR_RESET,
           CLR_PANEL_HDR, text, CLR_RESET,
           CLR_PANEL_BORDER, CLR_RESET);
}

void view_draw_side_panel(GameModel *m) {
    int r = OFFSET_Y;

    /* Topo */
    move_cursor(PANEL_X, r++);
    printf("%s╭──────────────────╮%s", CLR_PANEL_BORDER, CLR_RESET);

    panel_header(r++, "  ESTRUTURAS");
    panel_separator(r++);

    /* BST */
    {
        char buf[12];
        snprintf(buf, sizeof(buf), "h=%d n=%d",
                 bst_height(m->score_tree),
                 bst_count(m->score_tree));
        panel_line(r++, "BST", CLR_CYAN, buf);
    }

    /* AVL */
    {
        char buf[12];
        snprintf(buf, sizeof(buf), "h=%d b=%d",
                 avl_height(m->powerup_tree),
                 avl_balance_factor(m->powerup_tree));
        panel_line(r++, "AVL", CLR_CYAN, buf);
    }

    /* Grafo */
    {
        int edges = 0;
        if (m->maze_graph) {
            for (int i = 0; i < m->maze_graph->num_vertices; i++) {
                AdjNode *cur = m->maze_graph->adj_list[i];
                while (cur) { edges++; cur = cur->next; }
            }
        }
        char buf[12];
        snprintf(buf, sizeof(buf), "E=%d", edges);
        panel_line(r++, "Grafo", CLR_CYAN, buf);
    }

    panel_separator(r++);
    panel_header(r++, "  GHOST  AI");
    panel_separator(r++);

    {
        char b[10];
        snprintf(b, sizeof(b), "Dijkstra");
        panel_line(r++, "Blinky", CLR_BLINKY, b);
        snprintf(b, sizeof(b), "BFS");
        panel_line(r++, "Pinky", CLR_PINKY, b);
        snprintf(b, sizeof(b), "DFS");
        panel_line(r++, "Inky", CLR_INKY, b);
        snprintf(b, sizeof(b), "Manhatt.");
        panel_line(r++, "Clyde", CLR_CLYDE, b);
    }

    panel_separator(r++);
    panel_header(r++, "  JOGO");
    panel_separator(r++);

    /* Power timer */
    {
        char buf[12];
        if (m->power_timer > 0)
            snprintf(buf, sizeof(buf), "%3ds", m->power_timer / 12);
        else
            snprintf(buf, sizeof(buf), "--");
        panel_line(r++, "POWER", CLR_POWER, buf);
    }

    /* Pellets */
    {
        char buf[12];
        snprintf(buf, sizeof(buf), "%d", m->pellets_left);
        panel_line(r++, "Dots", CLR_PELLET, buf);
    }

    /* Combo */
    {
        char buf[12];
        snprintf(buf, sizeof(buf), "x%d", m->ghost_eat_combo);
        panel_line(r++, "Combo", CLR_ORANGE, buf);
    }

    panel_separator(r++);

    /* Auto-play status */
    if (m->auto_play) {
        panel_header(r++, "  AUTO-PLAY");
        panel_separator(r++);
        {
            char buf[12];
            snprintf(buf, sizeof(buf), "%d", m->auto_pellets_eaten);
            panel_line(r++, "Pellets", CLR_AUTO_TAG, buf);
        }
        {
            char buf[12];
            snprintf(buf, sizeof(buf), "%d", m->auto_ghosts_eaten);
            panel_line(r++, "Ghosts", CLR_AUTO_TAG, buf);
        }
        /* Status resumido (até 8 chars) */
        {
            char status_short[10];
            strncpy(status_short, m->auto_status, 8);
            status_short[8] = '\0';
            panel_line(r++, "Modo", CLR_GREEN, status_short);
        }
        panel_separator(r++);
    }

    /* Fundo */
    move_cursor(PANEL_X, r);
    printf("%s╰──────────────────╯%s", CLR_PANEL_BORDER, CLR_RESET);
}

/* ======================== HUD COMPLETO ======================== */

void view_draw_hud(GameModel *m) {
    view_draw_header(m);
    view_draw_side_panel(m);
}

/* ======================== MENSAGENS NO MAPA ======================== */

void view_draw_ready(GameModel *m) {
    /* Centralizado na linha mid_y + 2 do mapa */
    int col = OFFSET_X + (m->curr_w * CELL_W / 2) - 4;
    move_cursor(col, OFFSET_Y + m->curr_h / 2 + 2);
    printf("%s READY! %s", CLR_READY, CLR_RESET);
}

void view_clear_ready(GameModel *m) {
    int col = OFFSET_X + (m->curr_w * CELL_W / 2) - 4;
    move_cursor(col, OFFSET_Y + m->curr_h / 2 + 2);
    printf("        ");
}

void view_draw_death_anim(GameModel *m, int frame) {
    const char *frames[] = {"ᗧ ", "◔ ", "◑ ", "◕ ", "● ", "· ", "  "};
    int idx = frame / 2;
    if (idx >= 7) idx = 6;
    move_cursor(OFFSET_X + m->pacman.x * CELL_W, OFFSET_Y + m->pacman.y);
    printf("%s%s%s", CLR_PACMAN, frames[idx], CLR_RESET);
}

void view_draw_bonus(GameModel *m) {
    if (m->bonus_timer <= 0 || m->bonus_points <= 0) return;
    int sx = OFFSET_X + m->bonus_x * CELL_W;
    int sy = OFFSET_Y + m->bonus_y;
    move_cursor(sx, sy);
    printf("%s+%d%s", CLR_CYAN, m->bonus_points, CLR_RESET);
}

/* ======================== TELA COMPLETA DO JOGO ======================== */

void view_draw_game(GameModel *m) {
    view_clear();
    view_draw_map(m);
    view_draw_hud(m);
    view_draw_entities(m);
    view_flush();
}

/* ======================== MENU PRINCIPAL ======================== */

/* Desenha uma caixa centrada na tela */
static void draw_box(int col, int row, int w, int h) {
    move_cursor(col, row);
    printf("%s╔", CLR_WALL);
    for (int i = 0; i < w - 2; i++) printf("═");
    printf("╗%s", CLR_RESET);

    for (int r = row + 1; r < row + h - 1; r++) {
        move_cursor(col, r);
        printf("%s║%s", CLR_WALL, CLR_RESET);
        move_cursor(col + w - 1, r);
        printf("%s║%s", CLR_WALL, CLR_RESET);
    }

    move_cursor(col, row + h - 1);
    printf("%s╚", CLR_WALL);
    for (int i = 0; i < w - 2; i++) printf("═");
    printf("╝%s", CLR_RESET);
}

/* Caixa "grossa": borda dupla (externa + interna) */
static void draw_box_thick(int col, int row, int w, int h) {
    /* externa */
    move_cursor(col, row);
    printf("%s╔", CLR_WALL);
    for (int i = 0; i < w - 2; i++) printf("═");
    printf("╗%s", CLR_RESET);

    for (int r = row + 1; r < row + h - 1; r++) {
        move_cursor(col, r);
        printf("%s║%s", CLR_WALL, CLR_RESET);
        move_cursor(col + w - 1, r);
        printf("%s║%s", CLR_WALL, CLR_RESET);
    }

    move_cursor(col, row + h - 1);
    printf("%s╚", CLR_WALL);
    for (int i = 0; i < w - 2; i++) printf("═");
    printf("╝%s", CLR_RESET);

    /* interna (1 char pra dentro) */
    if (w < 6 || h < 6) return;
    int ic = col + 1, ir = row + 1, iw = w - 2, ih = h - 2;
    move_cursor(ic, ir);
    printf("%s╔", CLR_PANEL_BORDER);
    for (int i = 0; i < iw - 2; i++) printf("═");
    printf("╗%s", CLR_RESET);
    for (int r = ir + 1; r < ir + ih - 1; r++) {
        move_cursor(ic, r);
        printf("%s║%s", CLR_PANEL_BORDER, CLR_RESET);
        move_cursor(ic + iw - 1, r);
        printf("%s║%s", CLR_PANEL_BORDER, CLR_RESET);
    }
    move_cursor(ic, ir + ih - 1);
    printf("%s╚", CLR_PANEL_BORDER);
    for (int i = 0; i < iw - 2; i++) printf("═");
    printf("╝%s", CLR_RESET);
}

static void draw_divider(int col, int row, int w) {
    move_cursor(col, row);
    printf("%s╠", CLR_WALL);
    for (int i = 0; i < w - 2; i++) printf("═");
    printf("╣%s", CLR_RESET);
}

static void menu_item(int x, int y, int selected, const char *text, const char *hotkey) {
    move_cursor(x, y);
    if (selected) {
        printf("%s▶ %s%s%s", CLR_TITLE, text, CLR_DIM, hotkey ? hotkey : "");
        printf("%s", CLR_RESET);
    } else {
        printf("%s  %s%s%s", CLR_DIM, text, CLR_DIM, hotkey ? hotkey : "");
        printf("%s", CLR_RESET);
    }
}

void view_draw_menu(GameModel *m) {
    static int drawn = 0;
    static int last_sel = -1;
    static int last_blink = -1;
    static int last_anim = -1;
    static int last_auto = -1;
    static int last_diff = -1;
    static GameState last_state = STATE_QUIT;

    /* Força redesenho total se o estado mudou (ex: voltou do jogo) */
    if (m->state != last_state) {
        drawn = 0;
        last_state = m->state;
    }

    int bx = 3, by = 1;
    int bw = 62, bh = 38;
    if (!drawn) {
        view_clear();
        draw_box_thick(bx, by, bw, bh);
    }

    /* ── Banner ASCII art ── */
    int cy = by + 2;
    if (!drawn) {
        print_abs(bx + 6, cy,   CLR_TITLE, "██████╗  █████╗  ██████╗      ███╗   ███╗ █████╗ ███╗   ██╗");
        print_abs(bx + 6, cy+1, CLR_TITLE, "██╔══██╗██╔══██╗██╔════╝      ████╗ ████║██╔══██╗████╗  ██║");
        print_abs(bx + 6, cy+2, CLR_TITLE, "██████╔╝███████║██║  ███╗     ██╔████╔██║███████║██╔██╗ ██║");
        print_abs(bx + 6, cy+3, CLR_TITLE, "██╔═══╝ ██╔══██║██║   ██║     ██║╚██╔╝██║██╔══██║██║╚██╗██║");
        print_abs(bx + 6, cy+4, CLR_TITLE, "██║     ██║  ██║╚██████╔╝     ██║ ╚═╝ ██║██║  ██║██║ ╚████║");
        print_abs(bx + 6, cy+5, CLR_TITLE, "╚═╝     ╚═╝  ╚═╝ ╚═════╝      ╚═╝     ╚═╝╚═╝  ╚═╝╚═╝  ╚═══╝");
    }

    cy += 7;
    if (!drawn) print_abs(bx + 13, cy, CLR_DIM, "Console Edition — Estruturas de Dados (UniCesumar)");

    /* Linha de "status" (versao/mode) */
    cy += 2;
    if (!drawn) draw_divider(bx, cy, bw);

    /* Pequena animação (sem reposicionar o layout) */
    {
        int ax = bx + 6;
        int ay = cy + 1;
        int w = bw - 12;
        int t = (m->frame_count / 2) % (w - 8);
        if (t != last_anim || !drawn) {
            last_anim = t;
            move_cursor(ax, ay);
            printf("%s", CLR_DIM);
            for (int i = 0; i < w; i++) printf(" ");
            printf("%s", CLR_RESET);
            move_cursor(ax + t, ay);
            if (g_use_emoji) printf("%s😋 %s", CLR_PACMAN, CLR_RESET);
            else printf("%sᗧ %s", CLR_PACMAN, CLR_RESET);
            move_cursor(ax + w - 4, ay);
            if (g_use_emoji) printf("%s👻%s", CLR_DIM, CLR_RESET);
            else printf("%sᗣ%s", CLR_DIM, CLR_RESET);
        }
    }

    /* ── Fantasmas ── */
    cy += 3;
    if (!drawn) print_abs(bx + 4, cy, CLR_GREEN, "PERSONAGENS & IA");

    cy += 1;
    if (!drawn) {
        if (g_use_emoji) {
            print_abs(bx + 4,  cy, CLR_BLINKY, "  👻  BLINKY");
            print_abs(bx + 20, cy, CLR_BLINKY, "Dijkstra");
            print_abs(bx + 33, cy, CLR_PINKY,  "  👻  PINKY");
            print_abs(bx + 49, cy, CLR_PINKY,  "BFS");
        } else {
            print_abs(bx + 4,  cy, CLR_BLINKY, "  ᗣ  BLINKY");
            print_abs(bx + 19, cy, CLR_BLINKY, "Dijkstra");
            print_abs(bx + 33, cy, CLR_PINKY,  "  ᗣ  PINKY");
            print_abs(bx + 47, cy, CLR_PINKY,  "BFS");
        }
    }

    cy += 1;
    if (g_use_emoji) {
        print_abs(bx + 4,  cy, CLR_INKY,  "  👻  INKY");
        print_abs(bx + 20, cy, CLR_INKY,  "DFS");
        print_abs(bx + 33, cy, CLR_CLYDE, "  👻  CLYDE");
        print_abs(bx + 49, cy, CLR_CLYDE, "Manhattan");
    } else {
        print_abs(bx + 4,  cy, CLR_INKY,  "  ᗣ  INKY");
        print_abs(bx + 19, cy, CLR_INKY,  "DFS");
        print_abs(bx + 33, cy, CLR_CLYDE, "  ᗣ  CLYDE");
        print_abs(bx + 47, cy, CLR_CLYDE, "Manhattan");
    }

    cy += 2;
    if (!drawn) draw_divider(bx, cy, bw);

    /* ── Pontuacao ── */
    cy += 1;
    if (g_use_emoji) {
        print_abs(bx + 4, cy, CLR_PELLET, " •");
        print_abs(bx + 7, cy, CLR_DIM,    "= 10 pts");
        print_abs(bx + 20, cy, CLR_POWER, " 🍒");
        print_abs(bx + 24, cy, CLR_DIM,   "= 50 pts  power mode");
    } else {
        print_abs(bx + 4, cy, CLR_PELLET, " ·");
        print_abs(bx + 7, cy, CLR_DIM,    "= 10 pts");
        print_abs(bx + 20, cy, CLR_POWER, " ●");
        print_abs(bx + 23, cy, CLR_DIM,   "= 50 pts  power mode");
    }
    print_abs(bx + 46, cy, CLR_DIM,   "HIGH:");
    print_abs(bx + 52, cy, CLR_TITLE, "");
    move_cursor(bx + 52, cy);
    printf("%s%d%s", CLR_TITLE, m->high_score, CLR_RESET);

    cy += 2;
    if (!drawn) draw_divider(bx, cy, bw);

    /* ── Controles ── */
    cy += 1;
    print_abs(bx + 4, cy, CLR_CYAN, "CONTROLES");

    cy += 1;
    print_abs(bx + 4,  cy, CLR_CYAN, "W A S D");
    print_abs(bx + 13, cy, CLR_DIM,  "ou  ← ↑ ↓ →   mover");
    print_abs(bx + 4,  cy+1, CLR_CYAN, "P");
    print_abs(bx + 13, cy+1, CLR_DIM,  "pausar / continuar");
    print_abs(bx + 4,  cy+2, CLR_CYAN, "Q");
    print_abs(bx + 13, cy+2, CLR_DIM,  "sair");

    cy += 4;
    if (!drawn) draw_divider(bx, cy, bw);

    /* ── Menu de opcoes ── */
    cy += 1;
    if (!drawn) print_abs(bx + 4, cy, CLR_GREEN, "INICIAR");

    cy += 2;
    if (!drawn || m->menu_selected != last_sel || m->auto_play != last_auto || m->difficulty != last_diff) {
        last_sel = m->menu_selected;
        last_auto = m->auto_play;
        last_diff = m->difficulty;

        /* Limpa área das opções para redesenho limpo */
        for (int i = 0; i < 6; i++) {
            move_cursor(bx + 12, cy + i);
            printf("                                                ");
        }

        char start_text[64], diff_text[64];
        const char *diff_names[] = {"FACIL", "NORMAL", "DIFICIL"};
        snprintf(start_text, sizeof(start_text), "INICIAR JOGO  Modo: < %s >", 
                 m->auto_play ? "AUTO" : "MANUAL");
        snprintf(diff_text, sizeof(diff_text), "Dificuldade:  < %s >",
                 diff_names[m->difficulty]);
        
        menu_item(bx + 12, cy + 0, m->menu_selected == 0, start_text, "   [Setas/AD]");
        menu_item(bx + 12, cy + 1, m->menu_selected == 1, diff_text, "   [Setas/AD]");
        menu_item(bx + 12, cy + 2, m->menu_selected == 2, "Modo explicacao (como ganhar)", "   [E]");
        menu_item(bx + 12, cy + 3, m->menu_selected == 3, "High Scores", "   [H]");
        menu_item(bx + 12, cy + 4, m->menu_selected == 4, "Sair", "   [Q]");
    }

    cy += 7;
    /* Piscando */
    {
        int blink = (m->frame_count / 15) % 2;
        if (!drawn || blink != last_blink) {
            last_blink = blink;
            if (blink == 0)
                print_abs(bx + 14, cy, CLR_SUBTITLE, "[ Use ↑/↓ e ENTER — ou WASD ]");
            else
                print_abs(bx + 14, cy, "", "                              ");
        }
    }

    cy += 2;
    if (g_use_emoji)
        print_abs(bx + 12, cy, CLR_DIM, "Modo emoji ativo. Desative com: PACMAN_EMOJI=0");
    else
        print_abs(bx + 8, cy, CLR_DIM, "Dica: PACMAN_EMOJI=1 ativa sprites em emoji (maiores).");

    view_flush();
    m->frame_count++;
    drawn = 1;
}

/* ======================== GAME OVER ======================== */

void view_draw_gameover(GameModel *m) {
    /* Caixa sobreposta ao centro do mapa */
    int cx = OFFSET_X + (m->curr_w * CELL_W / 2) - 23;
    int cy = OFFSET_Y + (m->curr_h / 2) - 5;
    int w = 46, h = 10;
    draw_box_thick(cx, cy, w, h);

    /* Titulo */
    move_cursor(cx + 3, cy + 2);
    if (g_use_emoji) printf("%s☠  GAME OVER%s", CLR_GAMEOVER, CLR_RESET);
    else printf("%sGAME  OVER%s", CLR_GAMEOVER, CLR_RESET);

    move_cursor(cx + 4, cy + 4);
    printf("%sSCORE:%s  %s%d%s", CLR_DIM, CLR_RESET, CLR_SCORE, m->score, CLR_RESET);

    move_cursor(cx + 4, cy + 5);
    printf("%sHI:   %s  %s%d%s", CLR_DIM, CLR_RESET, CLR_CYAN, m->high_score, CLR_RESET);

    /* Linha de feedback */
    move_cursor(cx + 4, cy + 6);
    printf("%sDica:%s %sH%s para ver ranking, ou %sENTER%s para menu.",
           CLR_DIM, CLR_RESET, CLR_CYAN, CLR_RESET, CLR_CYAN, CLR_RESET);

    move_cursor(cx + 4, cy + 7);
    printf("%sENTER=Menu   H=Scores   Q=Sair%s", CLR_DIM, CLR_RESET);

    view_flush();
}

/* ======================== VITORIA ======================== */

void view_draw_win(GameModel *m) {
    /* Flash das paredes */
    for (int f = 0; f < 8; f++) {
        const char *clr = (f % 2) ? CLR_TITLE : CLR_WALL;
        for (int y = 0; y < m->curr_h; y++)
            for (int x = 0; x < m->curr_w; x++)
                if (m->grid[y][x] == TILE_WALL) {
                    move_cursor(OFFSET_X + x * CELL_W, OFFSET_Y + y);
                    printf("%s▓▓%s", clr, CLR_RESET);
                }
        view_flush();
        sleep_ms(200);
    }

    int cx = OFFSET_X + (m->curr_w * CELL_W / 2) - 23;
    int cy = OFFSET_Y + (m->curr_h / 2) - 8;
    int w = 46, h = 16;
    draw_box(cx, cy, w, h);

    move_cursor(cx + w/2 - 9, cy + 2);
    printf("%sLABIRINTO COMPLETO!%s", CLR_WIN_CLR, CLR_RESET);

    move_cursor(cx + 4, cy + 4);
    printf("%sSCORE:%s %s%d%s", CLR_DIM, CLR_RESET, CLR_TITLE, m->score, CLR_RESET);

    move_cursor(cx + 4, cy + 5);
    printf("%sTempos de Sorting (μs):%s", CLR_DIM, CLR_RESET);

    const char *sort_names[7] = {"Bubble", "Selection", "Insertion", "Shell", "Merge", "Quick", "Heap"};
    for (int i = 0; i < 7; i++) {
        move_cursor(cx + 6, cy + 6 + i);
        printf("%s%-10s: %s%lld%s", CLR_CYAN, sort_names[i], CLR_RESET, m->sort_times[i], CLR_RESET);
    }

    move_cursor(cx + 4, cy + 14);
    printf("%sENTER para continuar%s", CLR_DIM, CLR_RESET);

    view_flush();
}

/* ======================== HIGH SCORES ======================== */

void view_draw_scores(GameModel *m) {
    view_clear();

    int cx = 6, cy = 1;
    int w = 54, h = 30;
    draw_box_thick(cx, cy, w, h);

    /* Titulo */
    move_cursor(cx + w/2 - 12, cy + 1);
    printf("%s  HIGH SCORES — BST RANKING  %s", CLR_TITLE, CLR_RESET);

    draw_divider(cx, cy + 2, w);

    /* Cabecalho da tabela */
    move_cursor(cx + 2, cy + 3);
    printf("%s  #    NOME      PONTOS      GRADE%s", CLR_DIM, CLR_RESET);

    draw_divider(cx, cy + 4, w);

    /* Extrai scores da BST em ordem decrescente */
    int scores[20];
    char names[20][16];
    int count = 0;
    bst_inorder_rev(m->score_tree, scores, names, &count, 10);

    /* Demonstra Quick Sort */
    int sorted[20];
    memcpy(sorted, scores, count * sizeof(int));
    if (count > 1) quick_sort(sorted, 0, count - 1);

    /* Grades estilosas */
    const char *grades[] = {"S+", "S", "A+", "A", "B+", "B", "C+", "C", "D", "F"};
    const char *grade_colors[] = {
        CLR_TITLE, CLR_TITLE, CLR_GREEN, CLR_GREEN,
        CLR_CYAN, CLR_CYAN, CLR_MAGENTA, CLR_MAGENTA,
        CLR_ORANGE, CLR_GAMEOVER
    };

    for (int i = 0; i < 10; i++) {
        move_cursor(cx + 2, cy + 5 + i);
        if (i < count) {
            const char *num_clr = CLR_DIM;
            if (i == 0) num_clr = CLR_TITLE;
            else if (i == 1) num_clr = CLR_CYAN;
            else if (i == 2) num_clr = CLR_GREEN;

            const char *medal = "  ";
            if (i == 0) medal = "🥇";
            else if (i == 1) medal = "🥈";
            else if (i == 2) medal = "🥉";

            printf("%s║%s %s%s%2d.%s  %-8s  %s%8d%s pts  %s%2s%s  %s║%s",
                   CLR_WALL, CLR_RESET,
                   medal,
                   num_clr, i + 1, CLR_RESET,
                   names[i],
                   num_clr, scores[i], CLR_RESET,
                   grade_colors[i], grades[i], CLR_RESET,
                   CLR_WALL, CLR_RESET);
        } else {
            printf("%s║%s     %2d.  %-8s       ----        -   %s║%s",
                   CLR_WALL, CLR_RESET,
                   i + 1, "---",
                   CLR_WALL, CLR_RESET);
        }
    }

    draw_divider(cx, cy + 15, w);

    /* Info das estruturas */
    move_cursor(cx + 2, cy + 16);
    printf("%s║%s  %sBST%s h=%-2d n=%-2d    %sAVL%s h=%-2d fator=%d%s    %s║%s",
           CLR_WALL, CLR_RESET,
           CLR_CYAN, CLR_RESET,
           bst_height(m->score_tree), bst_count(m->score_tree),
           CLR_CYAN, CLR_RESET,
           avl_height(m->powerup_tree),
           avl_balance_factor(m->powerup_tree),
           CLR_RESET,
           CLR_WALL, CLR_RESET);

    move_cursor(cx + 2, cy + 17);
    printf("%s║%s  %sOrdenacao usada:%s Quick Sort (O n log n)%s            %s║%s",
           CLR_WALL, CLR_RESET, CLR_CYAN, CLR_RESET, CLR_RESET, CLR_WALL, CLR_RESET);

    draw_divider(cx, cy + 18, w);

    /* Todos os sorts */
    move_cursor(cx + 2, cy + 19);
    printf("%s║%s  %s7 Algoritmos disponíveis:%s%s                         %s║%s",
           CLR_WALL, CLR_RESET, CLR_GREEN, CLR_RESET, CLR_RESET, CLR_WALL, CLR_RESET);

    move_cursor(cx + 2, cy + 20);
    printf("%s║%s  Bubble  Selection  Insertion  Shell%s               %s║%s",
           CLR_WALL, CLR_RESET, CLR_RESET, CLR_WALL, CLR_RESET);

    move_cursor(cx + 2, cy + 21);
    printf("%s║%s  Merge   Quick      Heap%s                           %s║%s",
           CLR_WALL, CLR_RESET, CLR_RESET, CLR_WALL, CLR_RESET);

    draw_divider(cx, cy + 22, w);

    move_cursor(cx + 2, cy + 23);
    printf("%s║%s       %sPressione ENTER para voltar ao menu%s     %s║%s",
           CLR_WALL, CLR_RESET, CLR_DIM, CLR_RESET, CLR_WALL, CLR_RESET);

    view_flush();
}

/* ======================== MODO EXPLICACAO ======================== */

void view_draw_help(GameModel *m) {
    (void)m;
    view_clear();

    int bx = 4, by = 2;
    int bw = 60, bh = 28;
    draw_box_thick(bx, by, bw, bh);

    move_cursor(bx + 2, by + 1);
    printf("%sMODO EXPLICACAO%s", CLR_TITLE, CLR_RESET);

    draw_divider(bx, by + 2, bw);

    int r = by + 4;
    move_cursor(bx + 2, r++);
    printf("%sOBJETIVO%s", CLR_GREEN, CLR_RESET);
    move_cursor(bx + 2, r++);
    printf("%s- Coma todos os pontos (.%s/%s•%s) do labirinto.%s",
           CLR_DIM, CLR_RESET, CLR_PELLET, CLR_DIM, CLR_RESET);
    move_cursor(bx + 2, r++);
    printf("%s- Ao zerar os pontos, voce vence o nivel e passa para o proximo.%s", CLR_DIM, CLR_RESET);

    r++;
    move_cursor(bx + 2, r++);
    printf("%sFRUTA/POWER (o / 🍒)%s", CLR_GREEN, CLR_RESET);
    move_cursor(bx + 2, r++);
    printf("%s- Vale 50 pontos e ativa POWER por alguns segundos.%s", CLR_DIM, CLR_RESET);
    move_cursor(bx + 2, r++);
    printf("%s- Durante POWER, os fantasmas ficam vulneraveis e voce pode come-los.%s", CLR_DIM, CLR_RESET);

    r++;
    move_cursor(bx + 2, r++);
    printf("%sCONTROLES%s", CLR_GREEN, CLR_RESET);
    move_cursor(bx + 2, r++);
    printf("%s- Movimento: setas ou WASD%s", CLR_DIM, CLR_RESET);
    move_cursor(bx + 2, r++);
    printf("%s- P: pausa   Q: sair%s", CLR_DIM, CLR_RESET);

    r++;
    move_cursor(bx + 2, r++);
    printf("%sAUTO-PLAY%s", CLR_GREEN, CLR_RESET);
    move_cursor(bx + 2, r++);
    printf("%s- Usa Simulated Annealing (SA): planeja varios passos e evita riscos.%s", CLR_DIM, CLR_RESET);
    move_cursor(bx + 2, r++);
    printf("%s- Em POWER, muda para HUNT para priorizar comer fantasmas vulneraveis.%s", CLR_DIM, CLR_RESET);

    draw_divider(bx, by + bh - 3, bw);
    move_cursor(bx + 2, by + bh - 2);
    printf("%sENTER/Esc: voltar ao menu%s", CLR_DIM, CLR_RESET);

    view_flush();
}