#include <stdio.h>
#include <SDL2/SDL.h>
#include <math.h>
#define WINDOW_WIDTH 1600
#define WINDOW_LENGTH 900
#define WHITE_COLOR 0XFFFFFFFF
#define BLACK_COLOR 0X00000000
#define YELLOW_COLOR 0XFFFF00
#define MAX_RAYS 150
#define RAY_THICKNESS 1
#define ORBIT 100

typedef struct circle
{
    double center_x, center_y;
    double radius;
    double orbit_radius;
    int orbit_speed;
    Uint32 color;
} circle_t;

typedef struct ray
{
    double x, y;
    double angle;
    double length_inside_source;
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
    double y = circle->center_y;
    double r = circle->radius;
    Uint32 color = circle->color;

    for(int i = 0; i < MAX_RAYS; i++){
        ray_t ray = {.x = x, .y = y, .angle = (i * 2 * M_PI)/MAX_RAYS, .length_inside_source = r, .color = color};
        rays[i] = ray;
    }
}

void FillRays(SDL_Surface * surface, const ray_t rays[MAX_RAYS], const circle_t *circles, int circle_nums){
    int end_of_screen;
    double draw_x, draw_y;
    ray_t ray;

    
    double x;
    double y;
    double r;
    double distance_from_center;

    for(int i = 0; i < MAX_RAYS; i++){
        ray = rays[i];
        draw_x = ray.x + ray.length_inside_source * cos(ray.angle);
        draw_y = ray.y + ray.length_inside_source * sin(ray.angle);
    
        while(1){

            if(draw_x < 0 || draw_x >= WINDOW_WIDTH || draw_y < 0 || draw_y >= WINDOW_LENGTH){
                break;
            }
            int next_ray = 0;
            for(int c = 0; c < circle_nums; c++){
                
                x = circles[c].center_x;
                y = circles[c].center_y;
                r = circles[c].radius;
            
                if(draw_x >= (x-r) && draw_x <= (x+r)){
                    if(draw_y >= (y-r) && draw_y <= (y+r)){
                        distance_from_center = pow(pow((draw_x - x),2) + pow((draw_y - y),2),0.5);
                        if(distance_from_center < r + RAY_THICKNESS){
                            // ray to be drawn is inside circle
                            next_ray = 1;
                            break;
                        }
                    }
                }
            }
            if(next_ray){break;}
            
            
        /*
            if(draw_x >= (x2-r2) && draw_x <= (x2+r2)){
                if(draw_y >= (y2-r2) && draw_y <= (y2+r2)){
                    
                    distance_from_center = pow(pow((draw_x - x2),2) + pow((draw_y - y2),2),0.5);
                    
                    
                    if(distance_from_center = r2 + RAY_THICKNESS){
                        printf("Ray %d: draw_x=%f   draw_y=%f   distance_from_center=%f  r2=%f\n\n",i,draw_x,draw_y,distance_from_center,r2);
                        SDL_Rect rect = {draw_x,draw_y,RAY_THICKNESS,RAY_THICKNESS};
                        SDL_FillRect(surface,&rect,ray.color);
                        break;
                    }
                }
            */
            
            SDL_Rect rect = {draw_x,draw_y, RAY_THICKNESS, RAY_THICKNESS};
            SDL_FillRect(surface,&rect,ray.color);

            draw_x += cos(ray.angle);
            draw_y += sin(ray.angle);
        }
        
    }   
}

void OrbitCircles(circle_t const * circle_source, circle_t * circles, int circle_nums){
    double center_x = circle_source->center_x;
    double center_y = circle_source->center_y;
    double orbit_radius;
    double theta;
    double step = (M_PI/180);
    

    for(int c = 0; c < circle_nums; c++){
        orbit_radius = pow(((pow(circles[c].center_x-center_x,2))+((pow(circles[c].center_y-center_y,2)))),0.5);
        theta = atan2((circles[c].center_y-center_y),(circles[c].center_x-center_x));
        step *= circles[c].orbit_speed;
        circles[c].center_x = center_x + orbit_radius * cos(theta+step);
        circles[c].center_y = center_y + orbit_radius * sin(theta+step);
    }
}
void add_orbiting_circle(circle_t const * source_circle, circle_t * circles, Uint8 ind , double orbit_radius, int orbit_speed, double radius, Uint32 color){
    double source_center_x = source_circle->center_x;
    double source_center_y = source_circle->center_y;

    circles[ind] = (circle_t){  .center_x = source_center_x + orbit_radius,
                                .center_y = source_center_y,
                                .color = color,
                                .radius = radius,
                                .orbit_speed = orbit_speed};

    
}
int main() {

    SDL_Window * pwindow = SDL_CreateWindow("RayTracing", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_LENGTH, 0);
    SDL_Surface * psurface = SDL_GetWindowSurface(pwindow);

    circle_t circle_source = {.center_x = floor(WINDOW_WIDTH/2), .center_y = floor(WINDOW_LENGTH/2), .radius = 50, .color = YELLOW_COLOR};

    
    circle_t circles[4];
    add_orbiting_circle(&circle_source, circles, 0, ORBIT, 20, 10, WHITE_COLOR);
    add_orbiting_circle(&circle_source, circles, 1, ORBIT*1.5, 10, 20, WHITE_COLOR);
    add_orbiting_circle(&circle_source, circles, 2, ORBIT*3, 5, 30, WHITE_COLOR);
    add_orbiting_circle(&circle_source, circles, 3, ORBIT*4, 1, 40, WHITE_COLOR);

    ray_t rays[MAX_RAYS];
    GenerateRays(&circle_source, rays);

    SDL_Event event;
    int simulation_on = 1;
    int toggle_circle_source_movement = 0;
    int toggle_circles_orbit = 0;
    Uint32 last_ticks = SDL_GetTicks();
    while(simulation_on){
        while(SDL_PollEvent(&event)){
            switch(event.type){
                case SDL_QUIT:
                    simulation_on = 0;
                case SDL_MOUSEBUTTONDOWN:
                    toggle_circle_source_movement ^= 1;
                    if(toggle_circle_source_movement){
                        toggle_circle_source_movement == 0;
                    }
                case SDL_MOUSEMOTION:
                    if(toggle_circle_source_movement){
                        circle_source.center_x = event.button.x;
                        circle_source.center_y = event.button.y;
                        ClearSurface(psurface);
                        GenerateRays(&circle_source, rays);
                        FillCircle(psurface, &circle_source);
                        FillRays(psurface, rays, circles, 4);
                    }
                case SDL_KEYDOWN:
                    if(event.key.keysym.scancode == SDL_SCANCODE_SPACE && event.key.repeat == 0){ 
                        
                        toggle_circles_orbit ^= 1;
                        if(toggle_circles_orbit){
                            toggle_circle_source_movement == 0;
                        }
                    }
            }
        }
        FillCircle(psurface, &circle_source);

        if(toggle_circles_orbit) {
            Uint32 now_ticks = SDL_GetTicks();
            Uint32 delta_ticks = now_ticks - last_ticks;
            last_ticks = now_ticks;
            if(delta_ticks > 1000){
                ClearSurface(psurface);
                OrbitCircles(&circle_source, circles, 4);
                FillCircle(psurface, &circles[0]);
                FillCircle(psurface, &circles[1]);
                FillCircle(psurface, &circles[2]);
                FillCircle(psurface, &circles[3]);
                FillRays(psurface, rays, circles, 4);
                SDL_UpdateWindowSurface(pwindow);
            }
        
        }
        else {         
            FillRays(psurface, rays, circles, 4);

            FillCircle(psurface, &circles[0]);
            FillCircle(psurface, &circles[1]);
            FillCircle(psurface, &circles[2]);
            FillCircle(psurface, &circles[3]);
            SDL_UpdateWindowSurface(pwindow);
        }
    }
    return 0;
}