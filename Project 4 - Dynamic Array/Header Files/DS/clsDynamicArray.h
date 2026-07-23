#pragma once

#include <iostream>
using namespace std;

template <class T>
class clsDynamicArray
{

protected:
    int _Size = 0;
    T *_TempArray;

public:
    T *OriginalArray;

    clsDynamicArray(int Size = 0)
    {
        if (Size < 0)
            Size = 0;

        _Size = Size;

        OriginalArray = new T[_Size];
    }

    ~clsDynamicArray()
    {
        delete[] OriginalArray;
    }

    bool SetItem(int index, T Value)
    {
        if (index >= _Size || index < 0)
            return false;

        OriginalArray[index] = Value;
        return true;
    }

    int Size()
    {
        return _Size;
    }

    void PrintList()
    {

        for (int i = 0; i <= _Size - 1; i++)
        {
            cout << OriginalArray[i] << " ";
        }

        cout << "\n";
    }

    void Resize(int NewSize)
    {

        if (NewSize < 0)
        {
            NewSize = 0;
        };

        _TempArray = new T[NewSize];

        // limit the original size to the new size if it is less.
        if (NewSize < _Size)
            _Size = NewSize;

        // copy all data from original array until the size
        for (int i = 0; i < _Size; i++)
        {
            _TempArray[i] = OriginalArray[i];
        }

        _Size = NewSize;

        delete[] OriginalArray;
        OriginalArray = _TempArray;
    }

    T GetItem(int Index)
    {
        if (Index < 0 || Index >= _Size)
        {
            /*return قيمة افتراضية من النوع T;
        0  والنتيجة:   return int();   تصبح:  return T(); فإن:   T = int   إذا كان:

        ""  <-والنتيجة: return string(); تصبح: T = string إذا كان:
            */
            return T();
        }
        return OriginalArray[Index];
    }

    void Reverse()
    {
        _TempArray = new T[_Size];

        int counter = 0;

        for (int i = _Size - 1; i >= 0; i--)
        {
            _TempArray[counter] = OriginalArray[i];
            counter++;
        }

        delete[] OriginalArray;
        OriginalArray = _TempArray;
    }

    void Clear()
    {
        _Size = 0;
        delete[] OriginalArray;

        _TempArray = new T[0];
        OriginalArray = _TempArray;

        // Or
        //  OriginalArray = nullptr;
    }

    bool IsEmpty()
    {
        return (_Size == 0 ? true : false);
    }

    /* My Solution
    void DeleteItemAt(int Index)
    {
        if (Index < 0 || Index >= _Size)
            return;

        _TempArray = new T[_Size - 1];

        int j = 0;

        for (int i = 0; i < _Size; i++)
        {
            if (i == Index)
                continue;

            _TempArray[j++] = OriginalArray[i];
        }

        delete[] OriginalArray;

        OriginalArray = _TempArray;
        _Size--;
    }
    */

    bool DeleteItemAt(int index)
    {

        if (index >= _Size || index < 0)
        {
            return false;
        }

        _Size--;

        _TempArray = new T[_Size];

        // copy all before index
        for (int i = 0; i < index; i++)
        {
            _TempArray[i] = OriginalArray[i];
        }

        // copy all after index
        for (int i = index + 1; i < _Size + 1; i++)
        {
            _TempArray[i - 1] = OriginalArray[i];
        }

        delete[] OriginalArray;
        OriginalArray = _TempArray;
        return true;
    }

    void DeleteFirstItem()
    {
        DeleteItemAt(0);
    }

    void DeleteLastItem()
    {
        DeleteItemAt(_Size - 1);
    }

    int Find(T value)
    {
        for (int i = 0; i < _Size; i++)
        {
            if (OriginalArray[i] == value)
                return i;
        }

        return -1;
    }

    bool DeleteItem(T value)
    {
        int index = Find(value);

        if (index == -1)
            return false;

        DeleteItemAt(index);
        return true;
    }

    /* My Solution
    bool InsertAt(int index, T value)
    {
        if (index > _Size || index < 0)
            return false;

        _Size++;

        _TempArray = new T[_Size];

        int j = 0;

        for (int i = 0; i < _Size; i++)
        {

            if (i == index)
            {
                _TempArray[i] = value;
                continue;
            }

            _TempArray[i] = OriginalArray[j];
            j++;
        }

        delete[] OriginalArray;
        OriginalArray = _TempArray;

        return true;
    }
    */

    bool InsertAt(int index, T value)
    {

        if (index > _Size || index < 0)
        {
            return false;
        }

        _Size++;

        _TempArray = new T[_Size];

        // copy all before index
        for (int i = 0; i < index; i++)
        {
            _TempArray[i] = OriginalArray[i];
        }

        _TempArray[index] = value;

        // copy all after index
        for (int i = index; i < _Size - 1; i++)
        {
            _TempArray[i + 1] = OriginalArray[i];
        }

        delete[] OriginalArray;
        OriginalArray = _TempArray;
        return true;
    }

    void InsertAtBeginning(T value)
    {
        InsertAt(0, value);
    }

    void InsertBefore(int index, T value)
    {
        if (index <= 0)
            InsertAt(0, value);
        else if (index >= _Size)
            InsertAt(_Size, value);
        else
            InsertAt(index - 1, value);
    }

    void InsertAfter(int index, T value)
    {
        if (index < 0)
            InsertAt(0, value);
        else if (index >= _Size)
            InsertAt(_Size, value);
        else
            InsertAt(index + 1, value);
    }

    void InsertAtEnd(T value)
    {
        InsertAt(_Size, value);
    }
};
