#ifndef __MATRIX_H__
#define __MATRIX_H__

#include <iostream>
// #include <type_traits>
#include "vector.h"
#include "error.h"

class matrix
{
    public:
        int rows,columns;
        float ** array;

    public:
        matrix() 
        { rows = columns = 0; array = nullptr; }

        explicit matrix(const int& Rows, const int& Columns) 
        : rows(Rows), columns(Columns) { allocate(); }

        matrix(const matrix& mat) 
        : rows(mat.rows), columns(mat.columns)
        {
            allocate();

            for (int i = 0; i < rows; i++)
            {
                for(int j = 0; j < columns; j++)
                { array[i][j] = mat.array[i][j]; }
            }
        }

        matrix(const matrix&& mat) 
        : rows(mat.rows), columns(mat.columns), array(mat.array) {}

        ~matrix() { disAllocate(); }

    public:
        void operator= (const matrix& mat);

        void operator= (const matrix&& mat);

    public:
        float*& operator[] (const int& val);
        friend std::ostream& operator<< (std::ostream& flux,const matrix& mat);
        friend std::ostream& operator<< (std::ostream& flux,const matrix&& mat);

    public:
        matrix identity();
        static matrix identity(matrix&);
        
        matrix transpose();
        static matrix transpose(matrix&);

        float determinant();
        static float determinant(matrix&);

        matrix inverse();
        static matrix inverse(matrix&);
    
    public:
        void fill(const float&);

    protected:
        void allocate();
        void allocate(const int&,const int&);

        void disAllocate()
        {
            for(int i = 0; i < rows; i++)
            { delete [] array[i]; }

            delete [] array;
            array = nullptr;
        }
};


class matrix2x2 : public matrix
{
    public:
        matrix2x2() : matrix(2,2) {}
};

class matrix3x3 : public matrix
{
    public:
        matrix3x3() : matrix(3,3) {}
};

class matrix4x4 : public matrix
{
    public:
        matrix4x4() : matrix(4,4) {}
};

template<class mat>
mat operator* (mat mat1,mat mat2)
{
    if(mat1.columns == mat2.rows)
    {
        mat result;
        result.fill(0);

        for(int i = 0; i < result.rows; i++)
        {
            for(int j = 0; j < result.columns; j++)
            {
                for(int k = 0; k < result.rows; k++)
                { result[i][j] += mat1[i][k] * mat2[k][j]; }
            }
        }

        return result;
    }
    else
    {
        error("Matrix orders don't match for multiplication");
        return mat1;
    }
}

template<class mat>
std::remove_reference_t<mat> operator+ (mat&& mat1, mat&& mat2)
{
    if((mat1.rows == mat2.rows) && (mat1.columns == mat2.columns))
    {
        std::remove_reference_t<mat> result;
        for(int i = 0; i < mat2.rows; i++)
        {
            for(int j = 0; j < mat2.columns; j++)
            { result.array[i][j] = mat1.array[i][j] + mat2.array[i][j]; }
        }

        return result;
    }
    else
    {
        error("Matrix of different orders can't be added");
        return mat2;
    }
}

template<class mat>
std::remove_reference_t<mat> operator- (mat&& mat1, mat&& mat2)
{
    if((mat1.rows == mat2.rows) && (mat1.columns == mat2.columns))
    {
        std::remove_reference_t<mat> result;
        for(int i = 0; i < mat2.rows; i++)
        {
            for(int j = 0; j < mat2.columns; j++)
            { result[i][j] = mat1[i][j] - mat2[i][j]; }
        }

        return result;
    }
    else
    {
        error("Matrix of different orders can't be added");
        return mat2;
    }
}

template<class mat>
mat operator+= (mat&& mat1, mat&& mat2)
{
    mat1 = mat1 + mat2;
    return mat1;
}

template<class mat>
mat operator-= (mat&& mat1, mat&& mat2)
{
    mat1 = mat1 - mat2;
    return mat1;
}




#endif