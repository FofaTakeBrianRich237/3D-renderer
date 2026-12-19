#ifndef __POINT_H__
#define __POINT_H__

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "matrix.h"
#include "cmath"


class point : public matrix
{
    public:
        point() : matrix() {}
        point(const int& x) : matrix(x,1) {}
        // point(std::initialiser_list<float> val) : 
        // matrix(val.size(),1) 
        // {

        // }

    public:
        float& operator[] (const int& val);

    public:
        template<typename Point>
        float dotProduct(Point&& p)
        {
            if(p.columns == 1)
            {
                if(rows == p.rows)
                {
                    float temp = 0;
                    for(int i = 0; i < rows; i++)
                    { temp += (p[i]*(*this)[i]); }
                    return temp;
                }
                else
                {
                    error("Points of different dimensions can't have a dot product");
                    return 0.0f;
                }
            }
            else
            {
                error("Dot products not availale for matrices");
                return 0.0f;
            }
        }

        float sum();

        float Magnitude();
    public:
        template<typename Point>
        bool operator== (Point&& p)
        {
            if(p.columns == 1)
            {
                if(p.rows == rows)
                {
                    for(int i = 0; i < rows; i++)
                    {
                        if(p[i] != (*this)[i]) return false;
                    }
                    return true;
                }
                else return false;
            }
            else return false;
        }


    public:
        virtual void notInstanciable () = 0;
};

class point2D : public point
{
    public:
        point2D() : point(2) {}
        point2D(point2D& p) : point(2)
        {
            (*this)[0] = p[0];
            (*this)[1] = p[1];
        }
        point2D(point2D&& p) :point(2) 
        {
            (*this)[0] = p[0];
            (*this)[1] = p[1];
        }
        point2D(const float& x, const float& y) :point(2)
        {
            (*this)[0] = x;
            (*this)[1] = y;
        }

    public:
        void operator= (point2D& p)
        {
            (*this)[0] = p[0];
            (*this)[1] = p[1];
        }
        void operator= (point2D&& p)
        {
            (*this)[0] = p[0];
            (*this)[1] = p[1];
        }

    public:
        void draw(SDL_Renderer*);
        void notInstanciable () override {};
};

class point4D : public point
{
    public:
        point4D() : point(4) {}
        point4D (point4D& p) : point4D()
        {
            for(int i = 0; i < 4; i++)
            { (*this)[i] = p[i]; }
        }
        point4D (point4D&& p)
        {
            array = new float*[4];

            for(int i = 0; i < 4; i++)
            { (*this).array[i] = p.array[i]; }  
        }

        point4D(const float& x,const float& y,const float& z,const float& w) : point(4) 
        {
            (*this)[0] = x;
            (*this)[1] = y;
            (*this)[2] = z;
            (*this)[3] = w;
        }
    public:
        void operator= (point4D&);
        void operator= (point4D&&);

        point4D operator+ (point4D&);
        point4D operator+ (point4D&&);

        point4D operator- (point4D&);
        point4D operator- (point4D&&);

    public:
        void notInstanciable () override {};
};

class point3D : public point
{
    public:
        point3D() : point(3) {}
        point3D(point3D& p) : point3D()
        {
            for(int i = 0; i < 3; i++)
            { (*this)[i] = p[i]; }
        }
        point3D(point3D&& p) : point3D()
        {
            for(int i = 0; i < 3; i++)
            { (*this)[i] = p[i]; }
        }
        point3D(point4D& p) : point3D()
        {
            for(int i = 0; i < 3; i++)
            { (*this)[i] = p[i]; }
        }
        point3D(const float& x,const float& y,const float& z) : point(3)
        {
            (*this)[0] = x;
            (*this)[1] = y;
            (*this)[2] = z;
        }

    public:
        void operator= (point3D&);
        void operator= (point3D&&);
        point3D operator-(point3D&);
        point3D operator* (const float&);
    public:
        point4D p4D();
        point2D p2D();
        operator point2D ();
    public:
        point3D cross(point3D&);
        point3D cross(point3D&&);
        point3D scalarDivision(const float&);
        void notInstanciable () override {};
    public:
        point3D operator/(const float&);
};

point4D operator* (const float&,point4D&);
point4D operator* (const float&,point4D&&);


template<typename mat>
point4D operator* (mat&& mat1,point4D& mat2)
{
    if(mat1.columns == mat2.rows)
    {
        point4D result;
        result.fill(0);

        for(int i = 0; i < result.rows; i++)
        {
            for(int k = 0; k < result.rows; k++)
            { result[i] += mat1[i][k] * mat2[k]; }

        } 

        return result;
    }
    else
    {
        error("Matrix orders don't match for multiplication");
        return mat2;
    }
}

template<typename mat>
point3D operator* (mat&& mat1,point3D& mat2)
{
    if(mat1.columns == mat2.rows)
    {
        point3D result;
        result.fill(0);

        for(int i = 0; i < result.rows; i++)
        {
            for(int k = 0; k < result.rows; k++)
            { result[i] += mat1[i][k] * mat2[k]; }
        }

        return result;
    }
    else
    {
        error("Matrix orders don't match for multiplication");
        return mat2;
    }
}

#endif
