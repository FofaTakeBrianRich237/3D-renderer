#include "mesh.h"

matrix4x4 meshObject::rotationMatrix()
{
    matrix4x4 X,Y,Z;
    X.fill(0);
    Y.fill(0);
    Z.fill(0);

    X[0][0] = 1;
    X[3][3] = 1;
    X[1][1] = cos(this->rotation[0] * (M_PI/180));
    X[1][2] = -sin(this->rotation[0] * (M_PI/180));
    X[2][1] = sin(this->rotation[0] * (M_PI/180));
    X[2][2] = cos(this->rotation[0] * (M_PI/180));

    Y[0][0] = cos(this->rotation[1] * (M_PI/180));
    Y[0][2] = sin(this->rotation[1] * (M_PI/180));
    Y[2][0] = -sin(this->rotation[1] * (M_PI/180));
    Y[2][2] = cos(this->rotation[1] * (M_PI/180));
    Y[1][1] = 1;
    Y[3][3] = 1;

    Z[0][0] = cos(this->rotation[2] * (M_PI/180));
    Z[0][1] = -sin(this->rotation[2] * (M_PI/180));
    Z[1][0] = sin(this->rotation[2] * (M_PI/180));
    Z[1][1] = cos(this->rotation[2] * (M_PI/180));
    Z[2][2] = 1;
    Z[3][3] = 1;

    return Z*(Y*X);
}

matrix4x4 meshObject::scaleMatrix()
{
    matrix4x4 temp;
    temp.fill(0);

    for(int i = 0; i < 3; i++)
    { temp[i][i] = this->scale[i]; }

    temp[3][3] = 1;

    return temp;
}

matrix4x4 meshObject::translationMatrix()
{
    matrix4x4 temp;
    temp.fill(0);

    for(int i = 0; i < 3; i++)
    { 
        temp[i][3] = this->translation[i]; 
        temp[i][i] = 1;
    }

    temp[3][3] = 1;

    return temp;
}

matrix4x4 meshObject::modelTransformationMatrix()
{
    return (translationMatrix() * (rotationMatrix() * scaleMatrix()));
}

matrix4x4 meshObject::viewMatrix()
{
    matrix4x4 temp;
    temp.fill(0);

    camera->forwardOrientation = (camera->lookAt - camera->position) / (camera->lookAt - camera->position).Magnitude(); 

    // if((camera->forwardOrientation.dotProduct(camera->upOrientation) * camera->forwardOrientation.dotProduct(camera->upOrientation)) > 0.99)
    // {
    //     if((camera->forwardOrientation[0]*camera->forwardOrientation[0]) > (camera->forwardOrientation[2]*camera->forwardOrientation[2]))
    //     { camera->upOrientation = point3D(1,0,0); }
    //     else
    //     { camera->upOrientation = point3D(0,0,1); }
    // }

    if((camera->forwardOrientation.dotProduct(camera->upOrientation) * camera->forwardOrientation.dotProduct(camera->upOrientation)) > 0.99)
    {
        if((camera->forwardOrientation[0]*camera->forwardOrientation[0]) > (camera->forwardOrientation[1]*camera->forwardOrientation[1]))
        { 
            camera->upOrientation = point3D(0,1,0); 
            if((camera->forwardOrientation[1]*camera->forwardOrientation[1]) > (camera->forwardOrientation[2]*camera->forwardOrientation[2]))
            { camera->upOrientation = point3D(1,0,0); }
        }
        else if((camera->forwardOrientation[0]*camera->forwardOrientation[0]) > (camera->forwardOrientation[2]*camera->forwardOrientation[2]))
        { 
            camera->upOrientation = point3D(1,0,0); 
            if((camera->forwardOrientation[2]*camera->forwardOrientation[2]) > (camera->forwardOrientation[1]*camera->forwardOrientation[1]))
            { camera->upOrientation = point3D(0,1,0); }
        }
        else camera->upOrientation = point3D(0,0,1); 
    }

    camera->rightOrientation = camera->upOrientation.cross(camera->forwardOrientation) / camera->upOrientation.cross(camera->forwardOrientation).Magnitude();
    camera->upOrientation = camera->forwardOrientation.cross(camera->rightOrientation);

    temp[0][3] = (camera->rightOrientation.dotProduct(camera->position));
    temp[1][3] = -(camera->upOrientation.dotProduct(camera->position));
    temp[2][3] = -(camera->forwardOrientation.dotProduct(camera->position));
    temp[3][3] = 1;

    for(int i = 0; i < 3; i++)
    { temp[0][i] =  -camera->rightOrientation[i]; }

    for(int i = 0; i < 3; i++)
    { temp[1][i] =  camera->upOrientation[i]; }

    for(int i = 0; i < 3; i++)
    { temp[2][i] =  camera->forwardOrientation[i]; }


    return temp;
}

void meshObject::draw()
{
    vector<point3D> Points;
    vector<point3D*> Normals;
    vector<triangle> Triangles;

    for(int i = 0; i < triangles.size; i++)
    {
        triangles[i].Transform(modelTransformationMatrix(),viewMatrix());
        if(triangles[i].BackFaceCulling())
        {
            triangles[i].Project(camera->projectionMatrix());
            triangles[i].clip(&Points,&Normals,&Triangles);
        }
    }

    Points.Empty();
    Normals.Fill(nullptr);

    for(int i = 0; i < Triangles.size; i++)
    {
        Triangles[i].faceNormalCalculation();
        Triangles[i].VerticesNormalsCaculation();
        Triangles[i].draw(depthBuffer,colorBuffer,surface,color);
    }

    //free Normals
    for(int i = 0; i < Normals.size; i++)
    { delete [] Normals[i]; }
}

void meshObject::update(point3D& trans,point3D& scaling,vector<float,3>& rotate)
{
    translation = trans;
    scale = scaling; 
    rotation = rotate;
    translation[0] = -translation[0];
}
