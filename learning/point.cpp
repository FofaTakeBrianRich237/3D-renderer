#include "point.h"

float& point::operator[](const int& val)
{ return array[val][0]; }

void point2D::draw(SDL_Renderer* renderer)
{
    // std::cout << *this << std::endl;
    auto CalPos   = [this] (const int& y,const int& AddSub = 0)
    {
        float b   = (-2) * (*this)[0];
        float c   = ( ((*this)[0]*(*this)[0]) + ((y-(*this)[1]) * (y-(*this)[1]))  - (5 *5) );
        float Det = (b*b) - (4*c);

        if(AddSub == 0) return  ((-b)+ sqrt(Det))/2;
        else return ((-b)- sqrt(Det))/2;
    };


    for(int i = (*this)[1] - 5; i < (*this)[1]+5+1; i++)
    {
        SDL_SetRenderDrawColor(renderer,255,0,0,255);
        // SDL_RenderPoint(renderer,i,(int)CalPos(i,1));
        // SDL_RenderPoint(renderer,i,(int)CalPos(i));

        int temp =CalPos(i); 
        for(int j = CalPos(i,1); j < temp+1; j++ )
        { SDL_RenderPoint(renderer,j,i); }
    }
}

point4D point3D::p4D()
{
    point4D temp;

    for(int i = 0; i < 3; i++)
    { temp[i] = (*this)[i]; }

    temp[3] = 1;
    return temp;
}

point2D point3D::p2D()
{
    point2D temp;

    temp[0] = (*this)[0];
    temp[1] = (*this)[1];

    return temp;
}

void point3D::operator= (point3D& p)
{
    for(int i = 0; i < 3; i++)
    { (*this)[i] = p[i]; }
}

void point3D::operator= (point3D&& p)
{
    for(int i = 0; i < 3; i++)
    { (*this)[i] = p[i]; }
}

void point4D::operator= (point4D& p)
{
    if(this->rows == 0)
    { (*this).allocate(4,1); }

    for(int i = 0; i < 4; i++)
    { (*this)[i] = p[i]; }
}

void point4D::operator= (point4D&& p)
{
    if(this->rows != 0)
    {
        disAllocate();
        rows = p.rows;
        columns = p.columns;
        allocate();
    }

    for(int i = 0; i < 4; i++)
    {
        (*this)[i] = p[i]; 
    }
}

point4D point4D::operator+(point4D& p)
{
    point4D temp;

    for(int i = 0; i < 4; i++)
    { temp[i] = (*this)[i] + p[i]; }

    return temp;
}

point4D point4D::operator+(point4D&& p)
{
    point4D temp;

    for(int i = 0; i < 4; i++)
    { temp[i] = (*this)[i] + p[i]; }

    return temp;
}

point4D point4D::operator-(point4D& p)
{
    point4D temp;

    for(int i = 0; i < 4; i++)
    { temp[i] = (*this)[i] - p[i]; }

    return temp;
}

point4D point4D::operator-(point4D&& p)
{
    point4D temp;

    for(int i = 0; i < 4; i++)
    { temp[i] = (*this)[i] - p[i]; }

    return temp;
}

point4D operator* (const float& val,point4D& point)
{
    point4D temp;

    for(int i = 0; i < 4; i++)
    { temp[i] = val * point[i]; }

    return temp;
}

point4D operator* (const float& val,point4D&& point)
{
    point4D temp;

    for(int i = 0; i < 4; i++)
    { temp[i] = val * point[i]; }

    return temp;
}

point3D point3D::cross(point3D& p)
{
    point3D temp;

    temp[0] = ((*this)[1]*p[2]) - ((*this)[2]*p[1]);
    temp[1] = ((*this)[2]*p[0]) - ((*this)[0]*p[2]);
    temp[2] = ((*this)[0]*p[1]) - ((*this)[1]*p[0]);

    return temp;   
}

point3D::operator point2D ()
{ return point2D((*this)[0],(*this)[1]); }

float point::Magnitude()
{
    float temp = 0.0f;
    for(int i = 0; i < rows; i++)
    { temp += (*this)[i] * (*this)[i]; }

    return sqrt(temp);
}

point3D point3D::operator/(const float& val)
{
    for(int i = 0; i < rows; i++)
    { (*this)[i] /= val; }

    return (*this);
}

point3D point3D::scalarDivision(const float& val)
{
    for(int i = 0; i < rows; i++)
    { (*this)[i] /= val; }

    return (*this);
}

point3D point3D::operator-(point3D& p)
{
    point3D temp;
    
    for(int i = 0; i < rows; i++)
    { temp[i] = (*this)[i] - p[i]; }

    return temp;
}

float point::sum()
{
    float Sum = 0;
    for(int i = 0; i < rows; i++)
    { Sum += (*this)[i]; }

    return Sum;   
}

point3D point3D::operator* (const float& val)
{
    point3D temp;
    temp[0] = (*this)[0] * val;
    temp[1] = (*this)[1] * val;
    temp[2] = (*this)[2] * val;
    return temp;
}