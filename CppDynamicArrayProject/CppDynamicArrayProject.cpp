#include <iostream>

struct Person
{
    char name[20];
    int age;
};

template <typename T>
struct Array
{
    T* items{};
    int size{};
    int capacity{};
};

template<typename T>
Array<T>& ArrayCreate(int size = 0);

template<typename T>
void ArrayPrint(Array<T> array);

template<typename T>
void ArrayPushBack(Array<T>& array, T value);

template<typename T>
void ArrayInsert(Array<T>& array, int index, T value);

template<typename T>
void ArrayPushFront(Array<T>& array, T value);

template<typename T>
void ArrayResizeMore(Array<T>& array);

template<typename T>
T ArrayPopBack(Array<T>& array);

template<typename T>
T ArrayRemove(Array<T>& array, int index);


int main()
{
    srand(time(nullptr));

    Array<int> intArray = ArrayCreate<int>();

    for(int i{}; i < 10; i++)
        ArrayPushBack(intArray, rand() % 100);
    ArrayPrint(intArray);

    ArrayInsert(intArray, 5, 100);
    ArrayPrint(intArray);

    ArrayPushFront(intArray, 200);
    ArrayPrint(intArray);

    for (int i{}; i < 5; i++)
    {
        std::cout << "Pop: " << ArrayPopBack(intArray) << "\n";
        ArrayPrint(intArray);
    }
        
}


template<typename T>
Array<T>& ArrayCreate(int size)
{
    Array<T> array;
    array.size = size;
    array.capacity = (size) ? size * 1.5 : 4;
    array.items = new T[array.capacity]{};
    return array;
    //return Array<T>{ new T[size], size };
}

template<typename T>
void ArrayPrint(Array<T> array)
{
    for (int i{}; i < array.size; i++)
        std::cout << array.items[i] << " ";
    std::cout << "\n";
}

template<typename T>
void ArrayPushBack(Array<T>& array, T value)
{
    if (array.size == array.capacity)
        ArrayResizeMore<T>(array);

    array.items[array.size++] = value;
}

template<typename T>
void ArrayInsert(Array<T>& array, int index, T value)
{
    if (array.size == array.capacity)
        ArrayResizeMore<T>(array);

    for (int i{ array.size - 1 }; i >= index; i--)
        array.items[i + 1] = array.items[i];
    array.items[index] = value;
    array.size++;
}

template<typename T>
void ArrayPushFront(Array<T>& array, T value)
{
    ArrayInsert<T>(array, 0, value);
}

template<typename T>
void ArrayResizeMore(Array<T>& array)
{
    array.capacity *= 1.5;

    T* arrayNew = new T[array.capacity]{};
    for (int i{}; i < array.size; i++)
        arrayNew[i] = array.items[i];

    delete[] array.items;
    array.items = arrayNew;
}

template<typename T>
T ArrayPopBack(Array<T>& array)
{
    T value{ array.items[array.size - 1] };
    array.size--;

    if ((array.capacity - array.size) > round(array.capacity * 0.333))
    {
        array.capacity = array.size * 1.5;

        T* arrayNew = new T[array.capacity]{};
        for (int i{}; i < array.size; i++)
            arrayNew[i] = array.items[i];

        delete[] array.items;
        array.items = arrayNew;
    }

    return value;
}
