#include <stdio.h>
#include <SDL2/SDL.h>
#include <math.h>
#define WINDOW_WIDTH 1200
#define WINDOW_LENGTH 600
#define WHITE_COLOR 0XFFFFFFFF
#define BLACK_COLOR 0X00000000
#define YELLOW_COLOR 0XFFFF00
#define MAX_RAYS 3000

typedef struct circle
{
    double center_x, center_y;
    double radius;
    Uint32 color;
} circle_t;

typedef struct ray
{
    double x, y;
    double angle;
    Uint32 color;
} ray_t;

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

void GenerateRays(const circle_t * circle, ray_t rays[MAX_RAYS]){
    double x = circle->center_x;
    double y= circle->center_y;
    Uint32 color = circle->color;

    for(int i = 0; i < MAX_RAYS; i++){
        ray_t ray = {.x = x, .y = y, .angle = (i * 2 * M_PI)/MAX_RAYS, .color = color};
        rays[i] = ray;
    }
}

void FillRays(SDL_Surface * surface, const ray_t rays[MAX_RAYS], const circle_t circle2){
    int end_of_screen;
    double draw_x, draw_y;
    ray_t ray;

    double x2 = circle2.center_x;
    double y2 = circle2.center_y;
    double r2 = circle2.radius;
    double distance_from_center_sqaured;

    for(int i = 0; i < MAX_RAYS; i++){
        ray = rays[i];
        draw_x = ray.x;
        draw_y = ray.y;
       
        while(1){
            draw_x += cos(ray.angle);
            draw_y += sin(ray.angle);

            if(draw_x < 0 || draw_x >= WINDOW_WIDTH || draw_y < 0 || draw_y >= WINDOW_LENGTH){
                break;
            }

            if(draw_x >= (x2-r2) && draw_x <= (x2+r2)){
                if(draw_y >= (y2-r2) && draw_y <= (y2+r2)){
                
                    distance_from_center_sqaured = pow((draw_x - x2),2) + pow((draw_y - y2),2);
                    if(distance_from_center_sqaured <= pow(r2,2)){
                        // ray to be drawn is inside circle2
                        break;
                    }
                }
            }

            SDL_Rect rect = {draw_x,draw_y,1,1};
            SDL_FillRect(surface,&rect,ray.color);

        }
    }
    
}

int main() {

    SDL_Window * pwindow = SDL_CreateWindow("RayTracing", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_LENGTH, 0);
    SDL_Surface * psurface = SDL_GetWindowSurface(pwindow);
    circle_t circle = {.center_x = floor(WINDOW_WIDTH/2), .center_y = floor(WINDOW_LENGTH/2), .radius = 50, .color = YELLOW_COLOR};

    circle_t circle2 = {.center_x = 300, .center_y = 300, .radius = 80, .color = WHITE_COLOR};

    ray_t * rays = (ray_t *)calloc(MAX_RAYS,sizeof(ray_t));
    GenerateRays(&circle, rays);

    SDL_Event event;
    int simulation_on = 1;
    int toggle_circle1_movement = 0;
    while(simulation_on){
        
        while(SDL_PollEvent(&event)){
            switch(event.type){
                case SDL_QUIT:
                    simulation_on = 0;
                case SDL_MOUSEBUTTONDOWN:
                    toggle_circle1_movement ^= 1;
                case SDL_MOUSEMOTION:
                    if(toggle_circle1_movement){
                        SDL_Delay(50);
                        circle.center_x = event.button.x;
                        circle.center_y = event.button.y;
                        ClearSurface(psurface);
                        GenerateRays(&circle, rays);
                        FillCircle(psurface, &circle);
                        FillRays(psurface,rays, circle2);
                    }
                    
            }
        }
        FillCircle(psurface, &circle);
        FillRays(psurface,rays, circle2);
        FillCircle(psurface, &circle2);
        SDL_UpdateWindowSurface(pwindow);

    }

    return 0;
}