#include <stdio.h>
#include "main.h"
#include <stdlib.h>   
#include <time.h> 
void wrap(int* x, int* y);
void GRID(SDL_Surface* surface);
void fillc(SDL_Surface* surface, int x,int y,Uint32 color );
void grow(snakebody *head);
void freesnake(snakebody *head);
void movesnake(snakebody *head, int dx, int dy);
void Bonus(snakebody *head,bonus *gld,Apple *apple);
void drawletter(SDL_Surface *surface, char c,char v, int x, int y, int size, Uint32 color){
    const char *letters = "SNAKEPRT!"; //snake! press enter
    const char *shapes[9][5] = {
        {"#####", "#....", "#####", "....#", "#####"},  // S
        {"#...#", "##..#", "#.#.#", "#..##", "#...#"},  // N
        {".###.", "#...#", "#####", "#...#", "#...#"},  // A
        {"#..#.", "#.#..", "##...", "#.#..", "#..#."},  // K
        {"#####", "#....", "####.", "#....", "#####"},  // E
        {"####.", "#...#", "####.", "#....", "#...."},  // P
        {"####.", "#...#", "####.", "#.#..", "#..#."},  // R
        {"#####", "..#..", "..#..", "..#..", "..#.."},  // T
        {"..#..", "..#..", "..#..", ".....", "..#.."}   // !
    };//in hinsight i couldve just added ! to "SNAKEPRT" without making "symbol[i]"

    for (int i = 0; letters[i] != '\0'; i++){
        if (letters[i] != c)
            continue;
        for (int row = 0; row < 5; row++)
            for (int col = 0; col < 5; col++)
                if (shapes[i][row][col] == '#'){
                    SDL_Rect r = {x + col * size, y + row * size, size, size};
                    SDL_FillRect(surface, &r, color);
                }
    }
}

void drawtext(SDL_Surface *surface,const char *text, const char *symbol,int x, int y, int size, Uint32 color){
    for (int i = 0; text[i] != '\0'; i++)
        drawletter(surface,text[i],symbol[i] , x + i * 6 * size, y, size, color);
}

int startmenu(SDL_Window *window, SDL_Surface *surface){
    SDL_Event event;

    while (1){
        SDL_FillRect(surface, NULL, 0);
        drawtext(surface, "SNAKE!","!",160, 150, 20, trq);
        drawtext(surface, "PRESS ENTER","!",190, 350, 8, red);
        SDL_UpdateWindowSurface(window);

        if (!SDL_WaitEvent(&event) || event.type == SDL_QUIT)
            return 0;
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_RETURN)
            return 1;
    }
}
void movefood(snakebody *head, Apple *apple){
    int onsnake;
    do
    {
        
        apple->x=rand()%COL;
        apple->y=rand()%ROW;
        onsnake=0;

        for (snakebody *p=head;p!=NULL;p=p->next){
        
            if (p->x == apple->x && p->y == apple->y)
            onsnake=1;
        }
        


    } while (onsnake);
    
}
void touchapple(snakebody *head, Apple *apple){
    if (head->x == apple->x && head->y == apple->y){
        for (int i = 0; i < apple->value; i++)
           grow(head);
        movefood(head, apple);
    }
}
void draw_snake(SDL_Surface* surface, snakebody* head){
    for (snakebody* p = head; p != NULL; p = p->next)
        fillc(surface, p->x, p->y, trq);
}
int main(){
    printf("snake!!!!\n");
    srand(time(NULL));

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("snake", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    if (window == NULL){
        printf("Window Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_Surface* surface = SDL_GetWindowSurface(window);

    SDL_Event event;
    snakebody snake = {5, 5, NULL};
    Apple food = {16, 20, 1};
    bonus gold = {0, 0, 0};
    int dx = 1, dy = 0;
    int lastdx = 1, lastdy = 0;
    int eaten = 0;
    int game = startmenu(window, surface);

    while (game)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                game = 0;

            if (event.type == SDL_KEYDOWN)
            {
                SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_RIGHT && lastdx != -1) { dx = 1;  dy = 0;  }
                if (key == SDLK_LEFT  && lastdx != 1)  { dx = -1; dy = 0;  }
                if (key == SDLK_UP    && lastdy != 1)  { dx = 0;  dy = -1; }
                if (key == SDLK_DOWN  && lastdy != -1) { dx = 0;  dy = 1;  }
            }
        }
        if (!game)
            break;                       // window closed

        movesnake(&snake, dx, dy);
        lastdx = dx;
        lastdy = dy;

        int dead = 0;                    
        for (snakebody *p = snake.next; p != NULL; p = p->next)
            if (p->x == snake.x && p->y == snake.y)
                dead = 1;

        if (dead){
            freesnake(&snake);
            snake.x = 5;
            snake.y = 5;
            dx = 1;  dy = 0;
            lastdx = 1;  lastdy = 0;
            eaten = 0;
            gold.active = 0;
            movefood(&snake, &food);
            game = startmenu(window, surface);
            continue;
        }

        if (snake.x == food.x && snake.y == food.y){
            eaten++;
            if (eaten % 4 == 0){
                Apple spot;
                do {
                    movefood(&snake, &spot);
                } while (spot.x == food.x && spot.y == food.y);
                gold.x = spot.x;
                gold.y = spot.y;
                gold.active = 1;
            }
        }
        touchapple(&snake, &food);
        Bonus(&snake, &gold, &food);

        SDL_FillRect(surface, NULL, 0);
        draw_snake(surface, &snake);
        draw_apple(food.x, food.y);
        if (gold.active)
            fillc(surface, gold.x, gold.y, gold_c);
        SDL_UpdateWindowSurface(window);
        SDL_Delay(150);
    }

    freesnake(&snake);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
void GRID(SDL_Surface* surface){
    SDL_Rect rlines={0,0,WIDTH,line_W};
    for (rlines.y = 0; rlines.y < HEIGHT; rlines.y = rlines.y +  Csize){
        SDL_FillRect(surface,&rlines,GRIDS_COLOR);
    }
    rlines.w = line_W;
    rlines.h = HEIGHT;
    SDL_Rect vlines={0,0,line_W,HEIGHT};
    for (vlines.x = 0; vlines.x < WIDTH; vlines.x = vlines.x +  Csize){
        SDL_FillRect(surface,&vlines,GRIDS_COLOR);
    }
       
    
}
void fillc(SDL_Surface* surface, int x,int y,Uint32 color ){
    SDL_Rect rectan = {x*Csize,y*Csize,Csize,Csize};
    SDL_FillRect(surface,&rectan,color);

}
void wrap(int* x, int* y){
    *x = (*x + COL) % COL;
    *y = (*y + ROW) % ROW;
}
void grow(snakebody *head){
    snakebody *tail=head;
    while (tail->next!=NULL)
    tail=tail->next;
    snakebody *part=calloc(1,sizeof(snakebody));
    if (part==NULL)
    return;

    part->x=tail->x;
    part->y=tail->y;
    tail->next = part;

}
void freesnake(snakebody *head){
    snakebody *p =head->next;
    while (p!=NULL)
    {
        snakebody *next=p->next;
        free (p);
        p = next;
    }
    head->next=NULL;
}
void movesnake(snakebody *head, int dx, int dy){
    int prevX=head->x,prevY=head->y;
    head->x+=dx;
    head->y+=dy;
    wrap(&head->x, &head->y);

    for (snakebody *p=head->next;p!=NULL;p=p->next)
    {
        int oldx = p->x, oldy = p->y;      
        p->x = prevX;                      
        p->y = prevY;
        prevX = oldx;                      
        prevY = oldy;
    }
    
    
}
void Bonus(snakebody *head,bonus *gld,Apple *apple){
    if (gld->active && head->x == gld->x && head->y == gld->y){
        for (int i=0; i<apple->value*4;i++)
        {
              grow(head);
            gld->active = 0;
        }
        
    }
    
}