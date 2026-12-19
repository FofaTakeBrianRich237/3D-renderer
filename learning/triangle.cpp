#include "triangle.h"

void triangle::operator=(triangle& tri)
{   points = tri.points; 
    normals = tri.normals;
    projPoints = tri.projPoints;
    faceNormal = tri.faceNormal;
}

void triangle::operator=(triangle&& tri)
{ 
    points = tri.points; 
    normals = tri.normals;
    projPoints = tri.projPoints;
    faceNormal = tri.faceNormal;
}

void triangle::draw(vector<vector<float>> * depthB,vector<unsigned>* colorB,SDL_Surface* surface,Color& color)
{
    // points[0][0] = ((points[0][0]+1)/2) * 1536.0f;
    // points[0][1] = ((1-points[0][1])/2) * 864.0f;

    // points[1][0] = ((points[1][0]+1)/2) * 1536.0f;
    // points[1][1] = ((1-points[1][1])/2) * 864.0f;

    // points[2][0] = ((points[2][0]+1)/2) * 1536.0f;
    // points[2][1] = ((1-points[2][1])/2) * 864.0f;

    renderTriangle(points[0],points[1],points[2],depthB,colorB,surface,color);
}

void triangle::renderTriangle(point3D& point1,point3D& point2,point3D& point3,vector<vector<float>> * depthB,vector<unsigned>* colorB,SDL_Surface* surface,Color& color)
{
    
    point3D Point1 = point1,Point2 = point2,Point3 = point3;

    point1[0] = ((point1[0]+1)/2) * 1536.0f;
    point1[1] = ((1-point1[1])/2) * 864.0f;

    point2[0] = ((point2[0]+1)/2) * 1536.0f;
    point2[1] = ((1-point2[1])/2) * 864.0f;

    point3[0] = ((point3[0]+1)/2) * 1536.0f;
    point3[1] = ((1-point3[1])/2) * 864.0f;
    

    float D = Cross(point1,point2,point3);
    int startX,startY,endX,endY;

    startX = (point1[0] > point2[0]) ? point2[0] : point1[0];
    startX = (startX > point3[0]) ? point3[0] : startX;

    endX = (point1[0] < point2[0]) ? point2[0] : point1[0];
    endX = (endX < point3[0]) ? point3[0] : endX;
    endX++;

    startY = (point1[1] > point2[1]) ? point2[1] : point1[1];
    startY = (startY > point3[1]) ? point3[1] : startY;

    endY = (point1[1] < point2[1]) ? point2[1] : point1[1];
    endY = (endY < point3[1]) ? point3[1] : endY;
    endY++;



    startX = (startX < 0) ? 0 : startX;
    startY = (startY < 0) ? 0 : startY;

    endX = (endX > 1535) ? 1535 : endX;
    endY = (endY > 863) ? 863 : endY;

    auto PointDept = [&point1,&point2,&point3]<typename Point3> (Point3&& baryCoordinates)
    {
        return ((baryCoordinates[0] * point1[2]) + (baryCoordinates[1] * point2[2]) + (baryCoordinates[2] * point3[2]));
    };
    


    point3D temp,BaryCoordinates,Norm;;
    float depth;
    // float u,v,mat;
    // vector<point2D,3> VerticesUV;

    // auto GetVerticesUV = [&point1,&point2,&point3,&BaryCoordinates,&D,&Norm,&mat,this] (point3D& Point,point2D& UV)
    // {
    //     BaryCoordinates[0] = (Cross(Point,point2,point3)/D);
    //     BaryCoordinates[1] = (Cross(Point,point3,point1)/D);
    //     BaryCoordinates[2] = 1-BaryCoordinates[0]-BaryCoordinates[1];

    //     // Norm = ((*normals[0])*BaryCoordinates[0]) + ((*normals[1])*BaryCoordinates[1]) + ((*normals[2])*BaryCoordinates[2]);
    //     // Norm = Norm/Norm.Magnitude();
    //     // mat = sqrt( (Norm[0]*Norm[0]) + (Norm[1]*Norm[1]) + ((Norm[2]+1)*(Norm[2]+1)));

    //     // UV[0] = (((((Norm[0])/mat)+0.5)/Point[2]) * 5999);
    //     // UV[1] = (((0.5-((Norm[0])/mat))/Point[2]) * 5999);

    //     Norm = ((*normals[0])*BaryCoordinates[0]) + ((*normals[1])*BaryCoordinates[1]) + ((*normals[2])*BaryCoordinates[2]) / (1/Point[2]);
    //     Norm = Norm/Norm.Magnitude();
    //     mat = 2.0f * sqrt( (Norm[0]*Norm[0]) + (Norm[1]*Norm[1]) + ((Norm[2]+1)*(Norm[2]+1)));

    //     UV[0] = ((((Norm[0])/mat)+0.5) * 511);
    //     UV[1] = ((0.5-((Norm[0])/mat)) * 511);
    // };

    // GetVerticesUV(point1,VerticesUV[0]);
    // GetVerticesUV(point2,VerticesUV[1]);
    // GetVerticesUV(point3,VerticesUV[2]);

    // unsigned char r, g, b, a;
    // const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(surface->format);
    // unsigned char* pixels = static_cast<unsigned char*>(surface->pixels);
    // int bpp = SDL_BYTESPERPIXEL(surface->format);

    // unsigned char* pixelPtr;
    // unsigned rawPixel;

    // point3D position,direction,lightP= point3D(3,4,4);
    // position = Point1+Point2;
    // position = position + Point3;
    // position = position * (1/3);
    for(int i  = startY; i < endY; i++)
    {
        for(int j = startX; j < endX; j++)
        {
            temp[0] = j; temp[1] = i;
            if( (BaryCoordinates[0] = (Cross(temp,point2,point3)/D)) >= 0 )
            {
                if( (BaryCoordinates[1] = (Cross(temp,point3,point1)/D)) >= 0 )
                {
                    if( (BaryCoordinates[2] = 1-BaryCoordinates[0]-BaryCoordinates[1]) >= 0) 
                    {
                        if((depth = PointDept(BaryCoordinates)) < (*depthB)[j][i])
                        { 
                            // // u = (VerticesUV[0][0]*BaryCoordinates[0]) + (VerticesUV[1][0]*BaryCoordinates[1]) + (VerticesUV[2][0]*BaryCoordinates[2]);
                            // // v = (VerticesUV[0][1]*BaryCoordinates[0]) + (VerticesUV[1][1]*BaryCoordinates[1]) + (VerticesUV[2][1]*BaryCoordinates[2]);

                            // // pixelPtr = pixels + int(v) * surface->pitch + int(u) * bpp;
                            // // rawPixel = *reinterpret_cast<unsigned*>(pixelPtr);
                            // // SDL_GetRGBA(rawPixel, details, nullptr, &r, &g, &b, &a);

                            // // float r,g,b;

                            // // r = ((color >> 24) & 0xFF)/255;
                            // // b = ((color >> 16) & 0xFF)/255;
                            // // r = ((color >> 8) & 0xFF)/255;

                            // BaryCoordinates = BaryCoordinates/BaryCoordinates.Magnitude();
                            // position = (Point1*BaryCoordinates[0]) + (Point2*BaryCoordinates[1]) + (Point3*BaryCoordinates[2]);


                            // // direction = lightP-position;
                            // direction = point3D(lightPosition)-position;
                            // float attenuation = 1 / ( (sqrt( (direction[0]*direction[0]) + (direction[1]*direction[1]) + (direction[2]*direction[2]) )) * (sqrt( (direction[0]*direction[0]) + (direction[1]*direction[1]) + (direction[2]*direction[2]))) );
                            // direction = direction/direction.Magnitude();
                            // float brightness = -faceNormal.dotProduct(direction);
                            // if (brightness <= 0.0f) 
                            // {
                            //     brightness = 0.1f;
                            //     // std::cout<< "1" << std::endl;
                            // }
                            // else
                            // {
                            //     brightness += 0.1f;
                            //     // std::cout<< "2" << std::endl;
                            // }
                            // float intensity = 400.0f;
                            (*depthB)[j][i] = depth;

                            // (*colorB)[(i * 1536) + j] = (unsigned(((color >> 24) & 0xFF) * brightness * intensity * atteplsnuation) << 24) | (unsigned(((color >> 16) & 0xFF) * brightness * intensity * attenuation) << 16) | (unsigned(((color >> 8) & 0xFF) * brightness * intensity * attenuation) << 8) | color;
                            // // // r *= (brightness * intensity * attenuation);
                            // // // g *= (brightness * intensity * attenuation);
                            // // // b *= (brightness * intensity * attenuation);

                            // // // r *= 255;
                            // // // g *= 255;
                            // // // b *= 255;

                            // (*colorB)[(i * 1536) + j] = (((unsigned)r<<24) & 0xFF) | (((unsigned)g<<16) & 0xFF )| (((unsigned)b<<8) & 0xFF) | color;

                            (*colorB)[(i * 1536) + j] = color;
                        }
                    }
                }
            
            }
        }
    }
}

void triangle::faceNormalCalculation()
{
    point3D Edge1,Edge2;
    Edge1[0] = points[1][0] - points[0][0];
    Edge1[1] = points[1][1] - points[0][1];
    Edge1[2] = points[1][2] - points[0][2];

    Edge2[0] = points[2][0] - points[0][0];
    Edge2[1] = points[2][1] - points[0][1];
    Edge2[2] = points[2][2] - points[0][2];
    faceNormal = Edge1.cross(Edge2);
    faceNormal = faceNormal/faceNormal.Magnitude();
}

bool triangle::BackFaceCulling ()
{
    point3D vision,Edge1,Edge2,Normal;

    vision[0] = -projPoints[0][0];
    vision[1] = -projPoints[0][1];
    vision[2] = -projPoints[0][2];
    
    Edge1[0] = projPoints[1][0] - projPoints[0][0];
    Edge1[1] = projPoints[1][1] - projPoints[0][1];
    Edge1[2] = projPoints[1][2] - projPoints[0][2];

    Edge2[0] = projPoints[2][0] - projPoints[0][0];
    Edge2[1] = projPoints[2][1] - projPoints[0][1];
    Edge2[2] = projPoints[2][2] - projPoints[0][2];
    Normal = Edge1.cross(Edge2);

    return Normal.dotProduct(vision) <= 0.0f;
}

void triangle::Transform(matrix4x4&& model,matrix4x4&& view)
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {  projPoints[i][j] = points[i][j];  }
        projPoints[i][3] = 1;
    }
            
    //modeling
    for(int i = 0; i < projPoints.size; i++)
    { projPoints[i] = model * projPoints[i]; }

    //view
    for(int i = 0; i < projPoints.size; i++)
    { projPoints[i] = view * projPoints[i]; }

    lightPosition = view * lightPosition;
}

void triangle::Project(matrix4x4&& proj)
{
    //projecting
    for(int i = 0; i < projPoints.size; i++)
    { projPoints[i] = proj * projPoints[i]; }   

    lightPosition = proj * lightPosition;
}

void triangle::clip(vector<point3D>* Points,vector<point3D*>* normals,vector<triangle>* Triangles)
{
    vector<point4D> clipped1, clipped2;

        // clipping left

        for(int i = 0; i < projPoints.size; i++)
        {
            if(i != projPoints.size-1)
            {
                if((projPoints[i][0] < (-projPoints[i][3])) && \
                    (projPoints[i+1][0] < (-projPoints[i+1][3]))) {}
                else if((projPoints[i][0] < (-projPoints[i][3])) || \
                    (projPoints[i+1][0] < (-projPoints[i+1][3])))
                {
                    point4D temp = (projPoints[i] + (((projPoints[i][0] + projPoints[i][3])/((projPoints[i][0] + projPoints[i][3]) - (projPoints[i+1][0] + projPoints[i+1][3])))*(projPoints[i+1] - projPoints[i])));
                    
                    clipped1.add(temp);
                    if(projPoints[i+1][0] >= (-projPoints[i+1][3]))
                    { clipped1.add(projPoints[i+1]); }
                }
                else 
                { clipped1.add(projPoints[i+1]); }
            }
            else
            {
                if((projPoints[i][0] < (-projPoints[i][3])) && 
                    (projPoints[0][0] < (-projPoints[0][3]))) {}
                else if((projPoints[i][0] < (-projPoints[i][3])) || 
                    (projPoints[0][0] < (-projPoints[0][3])))
                {
                    point4D temp = (projPoints[i] + (((projPoints[i][0] + projPoints[i][3])/((projPoints[i][0] + projPoints[i][3]) - (projPoints[0][0] + projPoints[0][3])))*(projPoints[0] - projPoints[i])));
                    
                    clipped1.add(temp);
                    
                    if(projPoints[0][0] >= (-projPoints[0][3]))
                    { clipped1.add(projPoints[0]); }
                }
                else 
                { clipped1.add(projPoints[0]); }
            }
        }    

        //clipping right
        
        for(int i = 0; i < clipped1.size; i++)
        {
            if(i != clipped1.size-1)
            {
                if((clipped1[i][0] > clipped1[i][3]) && 
                    (clipped1[i+1][0] > clipped1[i+1][3])) {}
                else if((clipped1[i][0] > clipped1[i][3]) || 
                    (clipped1[i+1][0] > clipped1[i+1][3]))
                {
                    point4D temp = (clipped1[i] + (((clipped1[i][3] - clipped1[i][0])/((clipped1[i][3] - clipped1[i][0]) - (clipped1[i+1][3] - clipped1[i+1][0])))*(clipped1[i+1] - clipped1[i])));
                    
                    clipped2.add(temp);
                    if(clipped1[i+1][0] <= clipped1[i+1][3])
                    { clipped2.add(clipped1[i+1]); }
                }
                else 
                { clipped2.add(clipped1[i+1]); }
            }
            else
            {
                if((clipped1[i][0] > clipped1[i][3]) && 
                    (clipped1[0][0] > clipped1[0][3])) {}
                else if((clipped1[i][0] > clipped1[i][3]) || 
                    (clipped1[0][0] > clipped1[0][3]))
                {
                    point4D temp = (clipped1[i] + (((clipped1[i][3] - clipped1[i][0])/((clipped1[i][3] - clipped1[i][0]) - (clipped1[0][3] - clipped1[0][0])))*(clipped1[0] - clipped1[i])));
                    
                    clipped2.add(temp);
                    if(clipped1[0][0] <= clipped1[0][3])
                    { clipped2.add(clipped1[0]); }
                }
                else 
                { clipped2.add(clipped1[0]); }
            }
        }


        clipped1.Empty();

        //clipping top
        for(int i = 0; i < clipped2.size; i++)
        {
            if(i != clipped2.size-1)
            {
                if((clipped2[i][1] > clipped2[i][3]) && 
                    (clipped2[i+1][1] > clipped2[i+1][3])) {}
                else if((clipped2[i][1] > clipped2[i][3]) || 
                    (clipped2[i+1][1] > clipped2[i+1][3]))
                {
                    point4D temp = (clipped2[i] + (((clipped2[i][3] - clipped2[i][1])/((clipped2[i][3] - clipped2[i][1]) - (clipped2[i+1][3] - clipped2[i+1][1])))*(clipped2[i+1] - clipped2[i])));
                    
                    clipped1.add(temp);
                    if(clipped2[i+1][1] <= clipped2[i+1][3])
                    { clipped1.add(clipped2[i+1]); }
                }
                else 
                { clipped1.add(clipped2[i+1]); }
            }
            else
            {
                if((clipped2[i][1] > clipped2[i][3]) && 
                    (clipped2[0][1] > clipped2[0][3])) {}
                else if((clipped2[i][1] > clipped2[i][3]) || 
                    (clipped2[0][1] > clipped2[0][3]))
                {
                    point4D temp = (clipped2[i] + (((clipped2[i][3] - clipped2[i][1])/((clipped2[i][3] - clipped2[i][1]) - (clipped2[0][3] - clipped2[0][1])))*(clipped2[0] - clipped2[i])));
                    
                    clipped1.add(temp);
                    if(clipped2[0][1] <= clipped2[0][3])
                    { clipped1.add(clipped2[0]); }
                }
                else 
                { clipped1.add(clipped2[0]); }
            }
        }

        clipped2.Empty();

        // clipping bottom

        for(int i = 0; i < clipped1.size; i++)
        {
            if(i != clipped1.size-1)
            {
                if((clipped1[i][1] < (-clipped1[i][3])) && \
                    (clipped1[i+1][1] < (-clipped1[i+1][3]))) {}
                else if((clipped1[i][1] < (-clipped1[i][3])) || \
                    (clipped1[i+1][1] < (-clipped1[i+1][3])))
                {
                    point4D temp = (clipped1[i] + (((clipped1[i][1] + clipped1[i][3])/((clipped1[i][1] + clipped1[i][3]) - (clipped1[i+1][1] + clipped1[i+1][3])))*(clipped1[i+1] - clipped1[i])));
                    
                    clipped2.add(temp);
                    if(clipped1[i+1][1] >= (-clipped1[i+1][3]))
                    { clipped2.add(clipped1[i+1]); }
                }
                else 
                { clipped2.add(clipped1[i+1]); }
            }
            else
            {
                if((clipped1[i][1] < (-clipped1[i][3])) && 
                    (clipped1[0][1] < (-clipped1[0][3]))) {}
                else if((clipped1[i][1] < (-clipped1[i][3])) || 
                    (clipped1[0][1] < (-clipped1[0][3])))
                {
                    point4D temp = (clipped1[i] + (((clipped1[i][1] + clipped1[i][3])/((clipped1[i][1] + clipped1[i][3]) - (clipped1[0][1] + clipped1[0][3])))*(clipped1[0] - clipped1[i])));
                    
                    clipped2.add(temp);
                    if(clipped1[0][1] >= (-clipped1[0][3]))
                    { clipped2.add(clipped1[0]); }
                }
                else 
                { clipped2.add(clipped1[0]); }
            }
        } 
        

        clipped1.Empty();

        //clipping near

        for(int i = 0; i < clipped2.size; i++)
        {
            if(i != clipped2.size-1)
            {
                if((clipped2[i][2] < (0) && \
                    (clipped2[i+1][2] < 0))) {}
                else if((clipped2[i][2] < 0) || \
                    (clipped2[i+1][2] < 0))
                {
                    point4D temp = (clipped2[i] + (((clipped2[i][2])/((clipped2[i][2]) - (clipped2[i+1][2])))*(clipped2[i+1] - clipped2[i])));
                    
                    clipped1.add(temp);
                    if(clipped2[i+1][2] >= 0)
                    { clipped1.add(clipped2[i+1]); }
                }
                else 
                { clipped1.add(clipped2[i+1]); }
            }
            else
            {

                if((clipped2[i][2] < (0) && 
                    (clipped2[0][2] < 0))) {}
                else if((clipped2[i][2] < 0) || 
                    (clipped2[0][2] < 0))
                {
                    point4D temp = (clipped2[i] + (((clipped2[i][2])/((clipped2[i][2]) - (clipped2[0][2])))*(clipped2[0] - clipped2[i])));
                        
                    clipped1.add(temp);
                    if(clipped2[0][2] >= 0)
                    { clipped1.add(clipped2[0]); }
                }
                else 
                { clipped1.add(clipped2[0]); }
            }    

        }
        

        clipped2.Empty();

        for(int i = 0; i < clipped1.size; i++)
        {
            if(i != clipped1.size-1)
            {
                if((clipped1[i][2] > clipped1[i][3]) && \
                    (clipped1[i+1][2] > clipped1[i+1][3])) {}
                else if((clipped1[i][2] > clipped1[i][3]) || \
                    (clipped1[i+1][2] > clipped1[i+1][3]))
                {
                    point4D temp = (clipped1[i] + (((clipped1[i][3] - clipped1[i][2])/((clipped1[i][3] - clipped1[i][2]) - (clipped1[i+1][3] - clipped1[i+1][2])))*(clipped1[i+1] - clipped1[i])));
                    
                    clipped2.add(temp);
                    if(clipped1[i+1][2] <= clipped1[i+1][3])
                    { clipped2.add(clipped1[i+1]); }
                }
                else 
                { clipped2.add(clipped1[i+1]); }
            }
            else
            {
                if((clipped1[i][2] > clipped1[i][3]) && 
                    (clipped1[0][2] > clipped1[0][3])) {}
                else if((clipped1[i][2] > clipped1[i][3]) || 
                    (clipped1[0][2] > clipped1[0][3]))
                {
                    point4D temp = (clipped1[i] + (((clipped1[i][3] - clipped1[i][2])/((clipped1[i][3] - clipped1[i][2]) - (clipped1[0][3] - clipped1[0][2])))*(clipped1[0] - clipped1[i])));
                    
                    clipped2.add(temp);
                    if(clipped1[0][2] <= clipped1[0][3])
                    { clipped2.add(clipped1[0]); }
                }
                else 
                { clipped2.add(clipped1[0]); }
            }
        }

        clipped1.Empty();

        for(int i = 0; i < clipped2.size; i++)
        {
            for(int j = 0; j < 3; j++)
            { clipped2[i][j] = clipped2[i][j]/clipped2[i][3]; }
        }

        lightPosition[0] /=  lightPosition[3];
        lightPosition[1] /=  lightPosition[3];
        lightPosition[3] /=  lightPosition[3];

        vector<point3D*> n;
        n.allocate(clipped2.size);

        for(int i = 0; i < clipped2.size; i++)
        {
            bool found = false;
            for(int j = 0; j < (*Points).size; j++)
            {
                if( point3D(clipped2[i]) == (*Points)[j] )
                {
                    n[i] = (*normals)[j];
                    found = true;
                }
            }
            if(!found)
            {
                (*Points).add(clipped2[i]);
                (*normals).add(new point3D(0.0f,0.0f,0.0f));
                n[i] = (*normals)[(*normals).size-1];
            }
        }


        if(clipped2.size > 0)
        {
            if(clipped2.size > 3)
            {
                for(int i = 0; i < clipped2.size-1;)
                {
                    if(i != clipped2.size-2)
                    {
                        (*Triangles).add(triangle(point3D(clipped2[i]),point3D(clipped2[i+1]),point3D(clipped2[i+2]),n[i],n[i+1],n[i+2]));
                        i += 2;
                    }
                    else
                    {
                        (*Triangles).add(triangle(point3D(clipped2[i]),point3D(clipped2[i+1]),point3D(clipped2[0]),n[i],n[i+1],n[0]));
                        i+=1;
                    }
                }
            }
            else
            {
                (*Triangles).add(triangle(point3D(clipped2[0]),point3D(clipped2[1]),point3D(clipped2[2]),n[0],n[1],n[2]));
            }
        }

        n.Fill(nullptr);
    
}

void triangle::VerticesNormalsCaculation()
{
    (*normals[0])[0] = (*normals[0])[0] + faceNormal[0];
    (*normals[0])[1] = (*normals[0])[1] + faceNormal[1];
    (*normals[0])[2] = (*normals[0])[2] + faceNormal[2];

    (*normals[1])[0] = (*normals[1])[0] + faceNormal[0];
    (*normals[1])[1] = (*normals[1])[1] + faceNormal[1];
    (*normals[1])[2] = (*normals[1])[2] + faceNormal[2];

    (*normals[2])[0] = (*normals[2])[0] + faceNormal[0];
    (*normals[2])[1] = (*normals[2])[1] + faceNormal[1];
    (*normals[2])[2] = (*normals[2])[2] + faceNormal[2];
    
}