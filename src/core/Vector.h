#ifndef VECTOR_H
#define VECTOR_H

template <typename T>
class Vector
{
private:
    T* data;
    int capacity;
    int length;

    void reallocate(int newCapacity)
    {
        if (newCapacity < 1) newCapacity = 4;
        T* newData = new T[newCapacity];
        for (int i = 0; i < length; i++) {
            newData[i] = static_cast<T&&>(data[i]);
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    Vector(int initCapacity = 4) : capacity(initCapacity < 1 ? 4 : initCapacity), length(0)
    {
        data = new T[capacity];
    }

    Vector(const Vector& other) : capacity(other.capacity < 1 ? 4 : other.capacity), length(other.length)
    {
        data = new T[capacity];
        for (int i = 0; i < length; i++) data[i] = other.data[i];
    }

    Vector(Vector&& other) noexcept : data(other.data), capacity(other.capacity), length(other.length)
    {
        other.data = nullptr;
        other.capacity = 0;
        other.length = 0;
    }

    Vector& operator=(const Vector& other)
    {
        if (this != &other) {
            int newCap = other.capacity < 1 ? 4 : other.capacity;
            T* newData = new T[newCap];
            for (int i = 0; i < other.length; i++) newData[i] = other.data[i];
            delete[] data;
            data = newData;
            capacity = newCap;
            length = other.length;
        }
        return *this;
    }

    Vector& operator=(Vector&& other) noexcept
    {
        if (this != &other) {
            delete[] data;
            data = other.data;
            capacity = other.capacity;
            length = other.length;
            other.data = nullptr;
            other.capacity = 0;
            other.length = 0;
        }
        return *this;
    }

    ~Vector() { delete[] data; }

    void reserve(int newCapacity)
    {
        if (newCapacity > capacity) reallocate(newCapacity);
    }

    void push_back(const T& val)
    {
        if (length >= capacity) reallocate(capacity > 0 ? capacity * 2 : 4);
        data[length++] = val;
    }

    void push_back(T&& val)
    {
        if (length >= capacity) reallocate(capacity > 0 ? capacity * 2 : 4);
        data[length++] = static_cast<T&&>(val);
    }

    void erase(int index)
    {
        if (index < 0 || index >= length) return;
        for (int i = index; i < length - 1; i++) {
            data[i] = static_cast<T&&>(data[i + 1]);
        }
        length--;
    }

    void truncate(int newLength)
    {
        if (newLength >= 0 && newLength < length) length = newLength;
    }

    void clear() { length = 0; }
    int size() const { return length; }
    bool empty() const { return length == 0; }

    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }

    T* begin() { return data; }
    const T* begin() const { return data; }
    T* end() { return data + length; }
    const T* end() const { return data + length; }
};

#endif