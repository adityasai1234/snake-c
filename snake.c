#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define CELL_SIZE 20
#define GRID_WIDTH 40
#define GRID_HEIGHT 20
#define WINDOW_WIDTH (GRID_WIDTH * CELL_SIZE)
#define WINDOW_HEIGHT (GRID_HEIGHT * CELL_SIZE + 60) 
#define MAX_LENGTH 100
#define GAME_SPEED 100 

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point body[MAX_LENGTH];
    int length;
    int direction; 
} Snake;

Point food;
int score = 0;
bool game_over = false;
bool quit_game = false;

Snake snake;
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;

void init_game() {
    snake.length = 3;
    snake.direction = 1; 
    snake.body[0].x = GRID_WIDTH / 2;
    snake.body[0].y = GRID_HEIGHT / 2;
    snake.body[1].x = GRID_WIDTH / 2 - 1;
    snake.body[1].y = GRID_HEIGHT / 2;
    snake.body[2].x = GRID_WIDTH / 2 - 2;
    snake.body[2].y = GRID_HEIGHT / 2;
    
    food.x = rand() % GRID_WIDTH;
    food.y = rand() % GRID_HEIGHT;
    
    score = 0;
    game_over = false;
}

void draw_rect(int x, int y, int w, int h, SDL_Color color) {
    SDL_Rect rect = {x, y, w, h};
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(renderer, &rect);
}

void draw_game() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_Color border_color = {255, 255, 255, 255};
    draw_rect(0, 0, WINDOW_WIDTH, CELL_SIZE, border_color); 
    draw_rect(0, GRID_HEIGHT * CELL_SIZE, WINDOW_WIDTH, CELL_SIZE, border_color); 
    draw_rect(0, 0, CELL_SIZE, GRID_HEIGHT * CELL_SIZE, border_color); 
    draw_rect(GRID_WIDTH * CELL_SIZE, 0, CELL_SIZE, GRID_HEIGHT * CELL_SIZE, border_color); 
    
    SDL_Color bg_color = {20, 20, 20, 255};
    draw_rect(CELL_SIZE, CELL_SIZE, GRID_WIDTH * CELL_SIZE - CELL_SIZE, 
              GRID_HEIGHT * CELL_SIZE - CELL_SIZE, bg_color);
    
    SDL_Color head_color = {0, 255, 0, 255};
    SDL_Color body_color = {0, 200, 0, 255};
    
    for (int i = 0; i < snake.length; i++) {
        int x = (snake.body[i].x * CELL_SIZE) + CELL_SIZE;
        int y = (snake.body[i].y * CELL_SIZE) + CELL_SIZE;
        
        if (i == 0) {
            draw_rect(x + 2, y + 2, CELL_SIZE - 4, CELL_SIZE - 4, head_color);
        } else {
            draw_rect(x + 3, y + 3, CELL_SIZE - 6, CELL_SIZE - 6, body_color);
        }
    }
    
    SDL_Color food_color = {255, 0, 0, 255};
    int food_x = (food.x * CELL_SIZE) + CELL_SIZE;
    int food_y = (food.y * CELL_SIZE) + CELL_SIZE;
    draw_rect(food_x + 4, food_y + 4, CELL_SIZE - 8, CELL_SIZE - 8, food_color);
    
    SDL_Color ui_bg = {30, 30, 30, 255};
    draw_rect(0, GRID_HEIGHT * CELL_SIZE + CELL_SIZE, WINDOW_WIDTH, 60, ui_bg);
    
    SDL_Color text_bg = {40, 40, 40, 255};
    draw_rect(CELL_SIZE, GRID_HEIGHT * CELL_SIZE + CELL_SIZE + 10, 
              WINDOW_WIDTH - 2 * CELL_SIZE, 40, text_bg);
    
    if (game_over) {
        SDL_Color game_over_bg = {100, 0, 0, 200};
        draw_rect(WINDOW_WIDTH / 2 - 100, GRID_HEIGHT * CELL_SIZE / 2 - 30, 
                  200, 60, game_over_bg);
    }
    
    SDL_RenderPresent(renderer);
}

void move_snake() {
    Point new_head = snake.body[0];
    
    switch (snake.direction) {
        case 0: 
            new_head.y--;
            break;
        case 1: 
            new_head.x++;
            break;
                        case 2: 
            new_head.y++;
            break;
        case 3: 
            new_head.x--;
            break;
    }
    
    if (new_head.x < 0 || new_head.x >= GRID_WIDTH || 
        new_head.y < 0 || new_head.y >= GRID_HEIGHT) {
        game_over = true;
        return;
    }
    
    for (int i = 0; i < snake.length; i++) {
        if (new_head.x == snake.body[i].x && new_head.y == snake.body[i].y) {
            game_over = true;
            return;
        }
    }
    
    if (new_head.x == food.x && new_head.y == food.y) {
        snake.length++;
        score += 10;
        
        do {
            food.x = rand() % GRID_WIDTH;
            food.y = rand() % GRID_HEIGHT;
            
            bool on_snake = false;
            for (int i = 0; i < snake.length; i++) {
                if (food.x == snake.body[i].x && food.y == snake.body[i].y) {
                    on_snake = true;
                    break;
                }
            }
            if (!on_snake) break;
        } while (true);
    } else {
        for (int i = snake.length - 1; i > 0; i--) {
            snake.body[i] = snake.body[i - 1];
        }
    }
    
    snake.body[0] = new_head;
}

void handle_input() {
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quit_game = true;
            return;
        }
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_q:
                case SDLK_ESCAPE:
                    quit_game = true;
                    break;
                    
                case SDLK_r:
                    if (game_over) {
                        init_game();
                    }
                    break;
                    
                case SDLK_UP:
                    if (!game_over && snake.direction != 2) {
                        snake.direction = 0;
                    }
                    break;
                    
                case SDLK_RIGHT:
                    if (!game_over && snake.direction != 3) {
                        snake.direction = 1;
                    }
                    break;
                    
                case SDLK_DOWN:
                    if (!game_over && snake.direction != 0) {
                        snake.direction = 2;
                    }
                    break;
                    
                case SDLK_LEFT:
                    if (!game_over && snake.direction != 1) {
                        snake.direction = 3;
                    }
                    break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }
    
    window = SDL_CreateWindow("Snake Game",
                              SDL_WINDOWPOS_UNDEFINED,
                              SDL_WINDOWPOS_UNDEFINED,
                              WINDOW_WIDTH,
                              WINDOW_HEIGHT,
                              SDL_WINDOW_SHOWN);
    
    if (window == NULL) {
        fprintf(stderr, "Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        fprintf(stderr, "Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    init_game();
    
    Uint32 last_time = SDL_GetTicks();
    
    while (!quit_game) {
        handle_input();
        
        if (quit_game) break;
        
        Uint32 current_time = SDL_GetTicks();
        
        if (!game_over && (current_time - last_time) >= GAME_SPEED) {
            move_snake();
            last_time = current_time;
        }
        
        draw_game();
        
        SDL_Delay(10);
    }
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}
