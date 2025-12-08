#include <stdio.h>
#include <SDL2/SDL.h>
#include <math.h>
#define WINDOW_WIDTH 1200
#define WINDOW_LENGTH 900
#define WHITE_COLOR 0XFFFFFFFF
#define BLACK_COLOR 0X00000000

typedef struct circle
{
    double center_x, center_y;
    double radius;
    Uint32 color;
} circle_t;

void ClearSurface(SDL_Surface * surface){
    SDL_Rect rect = {0,0,WINDOW_WIDTH,WINDOW_LENGTH};
    SDL_FillRect(surface,&rect,BLACK_COLOR);
}

void FillCircle(SDL_Surface * surface, const circle_t * circle){
    double center_x = circle->center_x;
    double center_y= circle->center_y;
    double radius = circle->radius;
    Uint32 color = circle->color;

    for(double x = center_x - radius; x <= center_x + radius; x++){
        for(double y = center_y - radius; y <= center_y + radius; y++){
            
            SDL_Rect pixel = {x,y,1,1};
            double distance_from_center_sqaured = pow((x - center_x),2) + pow((y - center_y),2);
            if(distance_from_center_sqaured <= pow(radius,2)){
                SDL_FillRect(surface,&pixel,color);
            }
        }
    }
}

int main() {

    SDL_Window * pwindow = SDL_CreateWindow("RayTracing", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_LENGTH, 0);
    SDL_Surface * psurface = SDL_GetWindowSurface(pwindow);
    circle_t circle = {.center_x = 300, .center_y = 300, .radius = 50, .color = WHITE_COLOR};

    circle_t circle2 = {.center_x = 600, .center_y = 600, .radius = 50, .color = WHITE_COLOR};

    SDL_Event event;
    int simulation_on = 1;
    while(simulation_on){
        
        while(SDL_PollEvent(&event)){
            switch(event.type){
                case SDL_QUIT:
                    simulation_on = 0;
                case SDL_MOUSEMOTION:
                    circle.center_x = event.button.x;
                    circle.center_y = event.button.y;
                    ClearSurface(psurface);
                    FillCircle(psurface, &circle);
            }
        }
        FillCircle(psurface, &circle2);
        SDL_UpdateWindowSurface(pwindow);

    }

    return 0;
}