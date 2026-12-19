#ifndef __RENDERER_H__
#define __RENDERER_H__

#include "point.h"

class Camera
{
    public:
        point3D position;
        point3D rightOrientation;
        point3D upOrientation;
        point3D forwardOrientation;
        point3D lookAt;
        float FOV = 90;
        float near = 0.1;
        float far = 1000;
        float aspectRation;
    
    public:
        Camera(point3D& P,point3D& U,point3D& lookat, \
            const float& width, const float& height )
        : position(P),upOrientation(U), \
        lookAt(lookat) ,aspectRation(width/height) 
        {
            position[0] = -position[0];
        }

    public:
            matrix4x4 projectionMatrix()
            {
                matrix4x4 temp;
                temp.fill(0);

                temp[0][0] = (1 / (aspectRation * tan((FOV/2)*(M_PI/180)) ));
                temp[1][1] = (1 / tan((FOV/2)*(M_PI/180)));
                temp[2][2] = ((far+near)/(far-near));
                temp[2][3] = -((2*far*near)/(far-near));
                temp[3][2] = 1;

                return temp;
            }
    
    public:
        void update(point3D&,point3D&,point3D&,const float&,const float&);
};


class Color
{
    private:
        unsigned color = 0;
    
    public:
        Color() {}
        Color(const unsigned char& r,const unsigned char& g,const unsigned char& b,const unsigned char& a)
        { color = color | (r << 24) | (g << 16) | (b << 8) | a; }

    public:
        operator unsigned int ();
};


// class Light

// void SMAA(vector<unsigned int> *);

void FillFrameBuffer(vector<unsigned int> *,SDL_Renderer*);

void Draw_line(point2D&,point2D&,SDL_Renderer *);

void Draw_line(point2D&&,point2D&&,SDL_Renderer *);

template<typename Point>
float Cross(Point&& first,Point&& second,Point&& third)
{
    return (((second[0] - first[0]) * (third[1] - first[1])) - ((second[1] - first[1]) * (third[0] - first[0])));
}




#endif