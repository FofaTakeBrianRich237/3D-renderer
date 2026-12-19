#include "renderer.h"

void Draw_line(point2D&& first,point2D&& second,SDL_Renderer * renderer)
 {
    int start  = (first[1] > second[1]) ? second[1] : first[1];
    int end    = (start == first[1]) ? second[1] : first[1];

    SDL_SetRenderDrawColor(renderer,255,0,0,255);

    if((first[0] != second[0]) && (first[1] != second[1]))
    {
        float Grad = (first[1] - second[1]) / (first[0] - second[0]);
        float Cst  = first[1] - (Grad*first[0]);
    
        auto Xpos = [&Grad,&Cst](const int& y) { return int((y-Cst)/Grad);};
        // std::cout << first.X << " " << first.Y << "/" << second.X << " " << second.Y << " Grad " << Grad << " Cst " << Cst << std::endl;

        for(int i = start,j = Xpos(i); i < end+1; i++,j=Xpos(i))
        { 
            SDL_RenderPoint(renderer,j,i);
            // std::cout << "merde" << std::endl;
            // colors[i][j] = color; 
        }
    }
    else if(first[0] == second[0]) 
    {
        // std::cout << " yo" << std::endl;
        for(int i = start; i < end+1; i++) 
        {   
            // colors[i][(int)first[0]] = color; 
            SDL_RenderPoint(renderer,(int)first[0],i);
        }
    }
    else
    {
        // std::cout << "yoya" << std::endl;
        int start1  = (first[0] > second[0]) ? second[0] : first[0];
        int end1    = (start == first[0]) ? second[0] : first[0];

        for(int i = start1; i < end1+1; i++) 
        {
            // colors[(int)first[1]][i] = color;
            SDL_RenderPoint(renderer,i,(int)first[1]);
        }
    }

 }

 void Draw_line(point2D& first,point2D& second,SDL_Renderer * renderer)
 {
    int start  = (first[1] > second[1]) ? second[1] : first[1];
    int end    = (start == first[1]) ? second[1] : first[1];

    SDL_SetRenderDrawColor(renderer,255,0,0,255);

    if((first[0] != second[0]) && (first[1] != second[1]))
    {
        float Grad = (first[1] - second[1]) / (first[0] - second[0]);
        float Cst  = first[1] - (Grad*first[0]);
    
        auto Xpos = [&Grad,&Cst](const int& y) { return int((y-Cst)/Grad);};
        // std::cout << first.X << " " << first.Y << "/" << second.X << " " << second.Y << " Grad " << Grad << " Cst " << Cst << std::endl;

        for(int i = start,j = Xpos(i); i < end+1; i++,j=Xpos(i))
        { 
            SDL_RenderPoint(renderer,j,i);
            // colors[i][j] = color; 

        }
    }
    else if(first[0] == second[0]) 
    {
        for(int i = start; i < end+1; i++) 
        {  SDL_RenderPoint(renderer,(int)first[0],i); }
    }
    else
    {
        int start1  = (first[0] > second[0]) ? second[0] : first[0];
        int end1    = (start == first[0]) ? second[0] : first[0];

        for(int i = start1; i < end1+1; i++) 
        { SDL_RenderPoint(renderer,i,(int)first[1]); }
    }
 }



Color::operator unsigned int ()
{ return color; }

void FillFrameBuffer(vector<unsigned int> * colorBuffer,SDL_Renderer* renderer)
{
    for(int i = 0; i < 1536; i++)
    {
        for(int j = 0; j < 864; j++)
        {
            SDL_SetRenderDrawColor(renderer, ((*colorBuffer)[(j*1536)+i] >> 24) & 0xFF, ((*colorBuffer)[(j*1536)+i] >> 16) & 0xFF,((*colorBuffer)[(j*1536)+i] >> 8) & 0xFF,(*colorBuffer)[(j*1536)+i] & 0xFF);
            SDL_RenderPoint(renderer,i,j);
        }
    }
}

/*
void SMAA(vector<unsigned int> *colorBuffer)
{
    vector<point2D> edgeMap;
    edgeMap.allocate(colorBuffer->size);

    auto FillEdgeMAp = [&edgeMap,&colorBuffer] ()
    {
        unsigned char temp[3];
        unsigned char temp1;
        unsigned char temp2;
        for(int i = 0; i < 1535; i ++)
        {
            for(int j = 0; j < 863; j++)
            {
                // color difference for x+1
                temp1 = ((*colorBuffer)[(j*1536)+i] >> 24 & 0xFF);
                temp2 = ((*colorBuffer)[(j*1536)+i+1] >> 24 & 0xFF);

                temp[0] = (temp1 > temp2) ? temp2 - temp1 : temp1 - temp2;

                temp1 = ((*colorBuffer)[(j*1536)+i] >> 16 & 0xFF);
                temp2 = ((*colorBuffer)[(j*1536)+i+1] >> 16 & 0xFF);

                temp[1] = (temp1 > temp2) ? temp2 - temp1 : temp1 - temp2;

                temp1 = ((*colorBuffer)[(j*1536)+i] >> 8 & 0xFF);
                temp2 = ((*colorBuffer)[(j*1536)+i+1] >> 8 & 0xFF);

                temp[2] = (temp1 > temp2) ? temp2 - temp1 : temp1 - temp2;

                temp[0] = (temp[0] > temp[1]) ? temp[0] : temp[1];
                temp[0] = (temp[0] > temp[2]) ? temp[0] : temp[2];

                // threshold checking , threshold is 25.5
                edgeMap[(j*1536)+i][0] = (temp[0] >= 26) ? 1 : 0;


                // color difference for y+1
                temp1 = ((*colorBuffer)[(j*1536)+i] >> 24 & 0xFF);
                temp2 = ((*colorBuffer)[((j+1)*1536)+i] >> 24 & 0xFF);

                temp[0] = (temp1 > temp2) ? temp2 - temp1 : temp1 - temp2;

                temp1 = ((*colorBuffer)[(j*1536)+i] >> 16 & 0xFF);
                temp2 = ((*colorBuffer)[((j+1)*1536)+i] >> 16 & 0xFF);

                temp[1] = (temp1 > temp2) ? temp2 - temp1 : temp1 - temp2;

                temp1 = ((*colorBuffer)[(j*1536)+i] >> 8 & 0xFF);
                temp2 = ((*colorBuffer)[((j+1)*1536)+i] >> 8 & 0xFF);

                temp[2] = (temp1 > temp2) ? temp2 - temp1 : temp1 - temp2;

                temp[0] = (temp[0] > temp[1]) ? temp[0] : temp[1];
                temp[0] = (temp[0] > temp[2]) ? temp[0] : temp[2];

                // threshold checking , threshold is 25.5
                edgeMap[(j*1536)+i][1] = (temp[0] >= 26) ? 1 : 0;

            }
        }
    };

    
} */

void Camera::update(point3D& P,point3D& U,point3D& lookat,const float& width, const float& height)
{
    position = P;
    upOrientation = U;
    lookAt = lookat;
    aspectRation = width/height;
    position[0] = -position[0];
}