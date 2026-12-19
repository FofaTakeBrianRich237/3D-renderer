#include <iostream>
#include <SDL3/SDL.h>

#include "matrix.h"
#include "point.h"
#include "mesh.h"
#include "renderer.h"

int main()
{
    point3D scale;

    scale.fill(0.3f);

    point3D scale2;

    scale2.fill(1.0f);

    point3D translation;

    translation[0] = 1;
    translation[1] = 1.5;
    translation[2] = 0;

    point3D translation2;

    translation2[0] = 0;
    translation2[1] = 1.5;
    translation2[2] = 0;

    point3D translation3;

    translation3[0] = -1;
    translation3[1] = 1.5;
    translation3[2] = 0;

    point3D scale1;
    scale1[0] = 6;
    scale1[1]= 0.0f;
    scale1[2] = 5;
    

    point3D translation1;

    translation1[0] = 0;
    translation1[1] = 0;
    translation1[2] = 0;

    vector<float,3> rotation;
    
    rotation.Fill(0.0f);

    vector<float,3> rotation1;
    rotation1.Fill(0.0f);

    point3D right,up,forward,position,lookAt;

    right[0] = 1;  
    right[1] = 0;
    right[2] = 0;
    up[0] = 0;
    up[1] = 1;
    up[2] = 0;
    forward[0] = 0;
    forward[1] = 0;
    forward[2] = 1;

    position[0] = 0.0f; //x
    position[1] = 6.5f; //y
    position[2] = -5.5f; //z

    lookAt.fill(0.0f);

    Camera camera(position,up,lookAt, 1536.0f,864.0f);

    vector<vector<float>> depthBuffer;
    
    depthBuffer.allocate(1536);
    for(int i = 0; i < depthBuffer.size; i++)
    {
        depthBuffer[i].allocate(864);
        for (int j = 0; j < depthBuffer[0].size; j++)
        { depthBuffer[i][j] = 1.0f; }
    }


    vector<unsigned> colorBuffer;

    colorBuffer.allocate(1536*864);
    for(int i = 0; i < 1536*864; i++)
    { colorBuffer[i] = (255 << 24) | (255 << 16) | (255 << 8) | 255; }


    Cube cube(translation,scale,rotation,&camera,&depthBuffer,&colorBuffer,Color(100,0,0,255));
    Cube cube1(translation2,scale,rotation,&camera,&depthBuffer,&colorBuffer,Color(0,0,100,255));
    Cube cube2(translation3,scale,rotation,&camera,&depthBuffer,&colorBuffer,Color(0,100,0,255));

    Sphere sphere(translation,scale2,rotation,&camera,&depthBuffer,&colorBuffer,Color(100,100,100,255));

    Plane plane(translation1,scale1,rotation1,&camera,&depthBuffer,&colorBuffer,Color(100,100,100,255));

    // bool positive = true;
    // auto circleCoordinate = [&positive] (const float& y,const float& radius)
    // { return (positive) ? sqrt((radius*radius)-(y*y)) : -sqrt((radius*radius)-(y*y)); };

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow("3d pipeline", 1536, 864, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    
    bool running = true;
    SDL_Event event;

    while (running) {

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }

        // Rendu
        SDL_SetRenderDrawColor(renderer, 255, 255,255, 50); 
        SDL_RenderClear(renderer);

        if(rotation[0] == 360) rotation[0] = 0;
        else rotation[0] += 5.0f;

        if(rotation[1] == 360) rotation[1] = 0;
        else rotation[1] += 5.0f;

        if(rotation[2] == 360) rotation[2] = 0;
        else rotation[2] += 5.0f;

        // if(positive && position[2] >= 8.0f ) positive = false;
        // else if(!positive && position[2] <= -8.0f) positive = true;

        // if(positive) position[2] += 0.5f;
        // else position[2] -= 0.5f;

        // position[0] = circleCoordinate(position[2],8);


        camera.update(position,up,lookAt,1536.0f,864.0f);

        cube.update(translation,scale,rotation);
        cube.draw(); 

        // sphere.update(translation,scale2,rotation);
        // sphere.draw();

        cube1.update(translation2,scale,rotation);
        cube1.draw();

        cube2.update(translation3,scale,rotation);
        cube2.draw();

        plane.update(translation1,scale1,rotation1);
        plane.draw();


        FillFrameBuffer(&colorBuffer,renderer);

        for(int i = 0; i < depthBuffer.size; i++)
        {
            for (int j = 0; j < depthBuffer[0].size; j++)
            { depthBuffer[i][j] = 1.0f; }
        }

        for(int i = 0; i < 1536*864; i++)
        { colorBuffer[i] = (255 << 24) | (255 << 16) | (255 << 8) | 255; }

        SDL_RenderPresent(renderer);
    }

    // Nettoyage
    SDL_Quit();

    
    
    return 0;
}
