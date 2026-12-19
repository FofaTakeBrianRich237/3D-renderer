#pragma once 
#include <iostream>
#include <initializer_list>

template<typename type,int S = 0>
class vector
{
    public:
    type * array = nullptr;
    int size = S;

    public :
    vector() 
    { if(size != 0) array = new type[size]; }

    vector(const int& Size) : size(Size) { array = new type[size]; }

    template<int N>
    vector(const type Array[N]) : size(N)
    {
        array = new type[size];
        for (int i = 0; i < size; i++) { array[i] =  Array[i]; }
    }

    vector(const vector& vect)
    {
        size = vect.size;
        delete [] array;
        array = new type[size];

        for(int i = 0; i < size; i++)
        { array[i] = vect.array[i]; }
    }

    vector(const vector&& vect)
    {
        size = vect.size;
        delete [] array;
        array = new type[size];

        for(int i = 0; i < size; i++)
        { array[i] = vect.array[i]; }
    }

    // vector(std::initialiser_list<type>& val) : vector(val.size())
    // {
    //     int i = 0;
    //     for(type value: val)
    //     {
    //         array[i] = value;
    //         i++;
    //     }
    // }

    // vector(std::initialiser_list<type>&& val) : vector(val.size())
    // {
    //     int i = 0;
    //     for(type value: val)
    //     {
    //         array[i] = value;
    //         i++;
    //     }
    // }

    // void operator=(std::initialiser_list<type>& val)
    // {
    //     size = val.size();
    //     int i = 0;
    //     for(type value: val)
    //     {
    //         array[i] = value;
    //         i++;
    //     }
    // }

    // void operator=(std::initialiser_list<type>&& val)
    // {
    //     int i = 0;
    //     for(type value: val)
    //     {
    //         array[i] = value;
    //         i++;
    //     }
    // }


    ~vector() { delete [] array; array = nullptr;  size = 0;}

    public :
    type& At(const int& pos)
    {
        if(pos >= 0 && pos < this->size) return this->array[pos];
        else 
        {
            std::cout << "invalid position" << std::endl;
            return array[this->size];
        }
    }

    void Empty()
    {
        size = 0;
        delete [] array;
        array = nullptr;
    }

    type& Front() { return array[0]; }

    type& Back() { return array[size - 1]; }

    void Fill(const type& Value) { if( this->size > 0 ) for(int i = 0; i < this->size; i++) this->array[i] = Value; }

    void Swap(vector<type>& other)
    { 
        type temp;

        auto lambda = [&temp,&other](vector<type>* val,int limit)
        {
            for(int i = 0; i < limit;i++)
            {
                temp = val->array[i];
                val->array[i] = other.array[i];
                other.array[i] = temp;
            }
        };

        if(other.size == this->size || other.size < this->size) lambda(this,this->size);
        else lambda(this,other.size);
    }

    constexpr int Size() const { return this->size; }

    // void add(type& NewVal) 
    // {
    //     if( this->array != nullptr) 
    //     {
    //         auto lambda = [this](type* init,type* final)
    //         {
    //             for(int i = 0; i < this->size; i++) init[i] = final[i];
    //         };
            
    //         type * temp = new type[size];
    //         lambda(temp,array);

    //         delete [] array;
    //         array = new type[size+1]; 
    //         lambda(array,temp);
    //         size++;
    //         array[size - 1] = NewVal;

    //         delete [] array;
    //     }
    //     else 
    //     {
    //         array =  new type[++size];
    //         array[0] = NewVal;
    //     }
    // }

     void add(type NewVal) 
    {
        if( this->array != nullptr) 
        {
            auto lambda = [this](type* init,type* final)
            {
                for(int i = 0; i < this->size; i++) init[i] = final[i];
            };
            
            type * temp = new type[size];
            lambda(temp,array);

            delete [] array;
            array = new type[size+1]; 
            lambda(array,temp);
            size++;
            array[size - 1] = NewVal;

            delete [] temp;
        }
        else 
        {
            array =  new type[++size];
            array[0] = NewVal;
        }
    }

    void allocate(const int& space)
    {
        if(size != 0) 
        {
            delete [] array;
            array = nullptr;
        }

        size = space;
        array = new type[size];
    }

    

    void pop(const int& pos = -1)
    {
        if(size != 0)
        {
            auto lambda = [this](const int& p)
            {
                type * temp = new type[size-1];
                for(int i = 0,j = 0; i < size; i++) { if(i != p) temp[j++] = array[i]; }
                delete [] array; 
                array = new type[--size];
                for(int i = 0; i < size; i++) array[i] = temp[i];
                delete [] temp;
            };

            if(pos < -1 || pos > size) std::cout << "invalid position" << std::endl;
            else if(pos != -1) lambda(pos);
            else lambda(size-1);
        }
        else std::cout << "no element to pop" << std::endl;
    }

    void reset(const int& NewSize = 0)
    {
        delete [] array;
        size = NewSize;
        array = new type[size];
    }

    class Iterator
    {
        public:
        type * it;

        public:
        Iterator(){};
        Iterator(type* val) {it = val;}
        // Iterator(const Iterator& other) { this->it = other.it; }

        public:
        type& operator*() { return *it; }
        Iterator& operator++(int) { it++; return *this; }
        Iterator& operator++() { ++it; return *this; }
        Iterator& operator--(int) { it--; return *this; }
        Iterator operator+(const int& val) 
        { 
            Iterator temp(*this);
            temp.it = temp.it + 1;
            return temp;
        }

        Iterator operator-(const int& val) 
        { 
            Iterator temp(*this);
            temp.it = temp.it - 1;
            return temp;
        }
        bool operator!=(const Iterator& other) { if(this->it != other.it) return true; else return false; }
        bool operator==(const Iterator& other) { if(this->it == other.it) return true; else return false; }

        operator type* () { return it; }
    };

    // Iterator begin() { Iterator a(array); return a; }
    // Iterator end() { Iterator a(array + (size)); return a; }

    Iterator begin() { return Iterator(array + 0); }
    Iterator end() { return Iterator(array - size); }

    operator Iterator() { return begin(); }

    public :
    type& operator[](const int& pos)
    {
        if(pos >= 0 && pos < this->size) return this->array[pos];
        else 
        {
            std::cout << "invalid position" << std::endl;
            return array[this->size];
        }
    }


    void operator()(const int& Size)
    {
        if(array == nullptr) 
        {
            array = new type[size];
            size = Size;
        }
    }

    void operator= (const vector& vect)
    {
        if(size != vect.size)
        {
            size = vect.size;
            delete [] array;
            array = new type[size];
        }

        for(int i = 0; i < size; i++)
        { array[i] = vect.array[i]; }
    }

    void operator= (const vector&& vect)
    {
        if(size != vect.size)
        {
            size = vect.size;
            delete [] array;
            array = new type[size];
        }

        for(int i = 0; i < size; i++)
        { array[i] = vect.array[i]; }
    }

};

template<typename type>
std::ostream& operator<<(std::ostream& flux,const vector<type>& a)
{
    if(a.size != 0) 
    {
        for(int i = 0; i < a.size; i++) 
        {
            flux << a.array[i]; 
            if(i < a.size-1) flux << ",";
        }
    }
    else flux << "empty list" << std::endl;

    return flux;
}

