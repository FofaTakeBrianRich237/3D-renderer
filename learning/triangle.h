#ifndef __TRIANGLE_H__
#define __TRIANGLE_H__

#include "point.h"
#include "renderer.h"
#include "string.h"

class triangle
{
    public:
        vector<point3D,3> points;
        vector<point3D*,3> normals;
        vector<point4D,3> projPoints;
        point3D faceNormal;
        point4D lightPosition = point4D(0,4,4,1);

    public:
        triangle(){}
        triangle(vector<point3D,3>& p) : points(p) {}

        triangle(point3D&& p1, point3D&& p2, point3D&& p3,point3D* n1, point3D* n2, point3D* n3)
        {
            points[0] = p1;
            points[1] = p2;
            points[2] = p3;

            normals[0] = n1;
            normals[1] = n2;
            normals[2] = n3;
        }

        triangle(point3D&& p1, point3D&& p2, point3D&& p3)
        {
            points[0] = p1;
            points[1] = p2;
            points[2] = p3;
        }

        triangle(triangle& tri)
        { 
            points = tri.points; 
            normals = tri.normals;
            projPoints = tri.projPoints;
            faceNormal = tri.faceNormal;
        }
        triangle(triangle&& tri)
        { 
            points = tri.points; 
            normals = tri.normals;
            projPoints = tri.projPoints;
            faceNormal = tri.faceNormal;
        }

    public:
        void operator=(triangle&);
        void operator=(triangle&&);

    public:
        void draw(vector<vector<float>> *,vector<unsigned>*,SDL_Surface*,Color&);
        void renderTriangle(point3D&,point3D&,point3D&,vector<vector<float>> *,vector<unsigned>*,SDL_Surface*,Color&);
        bool BackFaceCulling ();
        void VerticesNormalsCaculation();
        void Transform(matrix4x4&&,matrix4x4&&);
        void faceNormalCalculation();
        void clip(vector<point3D>*,vector<point3D*>*,vector<triangle>*);
        void Project(matrix4x4&&);
};

#endif
