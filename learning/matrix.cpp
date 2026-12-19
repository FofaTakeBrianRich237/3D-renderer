#include "matrix.h"

matrix matrix::identity()
{
    *this = identity(*this);
    return *this;
}

matrix matrix::identity(matrix& mat)
{
    if(mat.rows == mat.columns)
    {
        matrix id(mat.rows,mat.columns);
        id.fill(0);
        for(int i = 0; i < mat.rows; i++)
        { id[i][i] = 1; }
        return id;
    }
    else 
    {
        error("No identity matrix for non squared matrices \
            \n Returning initial matrix ");
        return mat;
    }
}

matrix matrix::transpose()
{ 
    *this = transpose(*this); 
    return *this;
}

matrix matrix::transpose(matrix& mat)
{
    matrix temp(mat.columns,mat.rows);

    for(int i = 0; i < mat.rows; i++)
    {
        for(int j = 0; j < mat.columns; j++)
        { temp[j][i] = mat[i][j]; }
    }

    return temp;
}

float matrix::determinant()
{
    return determinant(*this);
}

float matrix::determinant(matrix& mat)
{
    if(mat.rows == mat.columns)
    {
        if(mat.rows == 2)
        { return (mat[0][0] * mat[1][1]) - (mat[0][1] * mat[1][0]); }
        else
        {
            vector<matrix> mats(mat.columns);

            for (int i = 0; i < mat.columns; i++)
            {
                mats[i].allocate((mat.rows-1),(mat.rows-1));
                for(int k = 1; k < mat.rows; k++)
                {
                    for(int j = 0,l = 0; j < mat.columns; j++)
                    {
                        if(j != i)
                        { mats[i][k-1][l++] = mat[k][j]; }
                    }
                }
            }

            float det = 0.0f;

            for(int i = 0, sign = true; i < mat.columns; i++)
            { 
                det += (sign ? 1 : -1) * mat[0][i] * determinant(mats[i]); 
                (sign ? sign =  false: sign = true);
            }

            return det;
        }
    }
    else 
    { 
        error("Determinant not avaible for non squared matrices.... \
               \n Returning 0.... "); 
        return 0.0f;
    }
}

matrix matrix::inverse()
{
    *this = inverse(*this);
    return *this;
}

matrix matrix::inverse(matrix& mat)
{    
    matrix id;
    id = identity(mat);

    for (int i = 0,pivotRow = 0; i < mat.columns; i++,pivotRow = i)
    {
        float pivotVal = mat[i][i];

        //finding pivotVal and pivotRow
        if(i != mat.columns-1)
        {
            for(int j = i+1; j < mat.rows; j++)
            {
                if(mat[j][i] > pivotVal)
                {
                    pivotRow = j;
                    pivotVal = mat[j][i];
                }
            }
        }

        //pivoting rows
        if(pivotRow != i)
        {
            float* temp = mat[i];
            mat[i] = mat[pivotRow];
            mat[pivotRow] = temp;

            temp = id[i];
            id[i] = id[pivotRow];
            id[pivotRow] = temp;

            temp = nullptr;
        }

        //normalising row
        for(int j = 0; j < mat.columns; j++)
        {
            mat[i][j] /= pivotVal;
            id[i][j] /= pivotVal;
        }

        //elimitaing rows from column
        for(int j = 0; j < mat.rows; j++)
        {
            if(j != i)
            {
                float K = mat[j][i]/mat[i][i];
                for(int m = 0; m < mat.columns; m++)
                {
                    mat[j][m] -= K*mat[i][m];
                    id[j][m] -= K*id[i][m];
                }
            }
        } 
    }

    return id;
}

void matrix::fill(const float& value)
{
    if(rows >= 0)
    {
        for(int i = 0; i < rows; i++)
        {
            for(int j = 0; j < columns; j++)
            { array[i][j] = value; }
        }
    }
    else 
    { error("matrix not allocated"); }
}

void matrix::allocate()
{
    array = new float*[rows];
    for (int i = 0; i < rows; i++) { array[i] = new float[columns]; }
}

void matrix::allocate(const int& row,const int& column)
{
    rows = row;
    columns = column;
    array = new float*[row];
    for (int i = 0; i < row; i++) { array[i] = new float[column]; }
}

float*& matrix::operator[] (const int& val) 
{ return this->array[val]; }

std::ostream& operator<< (std::ostream& flux,const matrix& mat)
{
    for (int i = 0; i < mat.rows; i++)
    {
        for(int j = 0; j < mat.columns; j++)
        {
            flux << mat.array[i][j] << ",";
        }
        flux <<  "\n";
    }
    flux <<  "\n\n";
    return flux;
}

std::ostream& operator<< (std::ostream& flux,const matrix&& mat)
{
    for (int i = 0; i < mat.rows; i++)
    {
        for(int j = 0; j < mat.columns; j++)
        {
            flux << mat.array[i][j] << ",";
        }
        flux <<  "\n";
    }
    flux <<  "\n\n";
    return flux;
}

void matrix::operator= (const matrix& mat)
{
    if((mat.rows == this->rows) && (mat.columns == this->columns))
    {
        for(int i = 0; i < this->rows; i++)
        {
            for(int j = 0; j < this->columns; j++)
            {
                array[i][j] = mat.array[i][j];
            }
        }   
    }
    else
    {
        this->columns = mat.columns;
        this->rows = mat.rows;

        if(rows != 0) 
        {
            disAllocate();
            allocate();
        }

        for (int i = 0; i < rows; i++)
        {
            for(int j = 0; j < columns; j++)
            { array[i][j] = mat.array[i][j]; }
        }
    }
}

void matrix::operator= (const matrix&& mat)
{
    this->columns = mat.columns;
    this->rows = mat.rows;

    if(rows != 0) 
    {
        disAllocate();
        array = new float*[rows];
    }
            
    for(int i = 0; i < rows; i++)
    { array[i] = mat.array[i]; }
}
