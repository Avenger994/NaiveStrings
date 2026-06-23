// Strings.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstring>
#include <algorithm>
#include <utility>

class FString
{
public:
    std::size_t size() const
    {
        return Len;
    }

    bool IsEmpty()
    {
        return size() == 0;
    }

    void swap(FString& other) noexcept
    {
        using std::swap;

        swap(p, other.p);
        swap(Len, other.Len);
    }

    char* GetData() { return p; }

    FString() = default;
    FString(const char* s)
        : Len(std::strlen(s))
    {
        p = new char[size() + 1];
        std::copy(s, s + size(), p);
        p[size()] = '\0';
    }

    FString(const FString& other)
        : Len{ other.size() }, p{ new char[other.size() + 1] }
    {
        std::copy(other.p, other.p + other.size(), p);
        p[size()] = '\0';
    }

    FString(FString&& other) noexcept
        : p{std::exchange(other.p, nullptr)},
          Len{std::exchange(other.Len, 0)}
    {}

    ~FString()
    {
        delete[] p;
    }


    char operator[](std::size_t n) const { return p[n]; }
    char& operator[](std::size_t n) { return p[n]; }
    FString& operator=(const FString& other)
    {
        FString{ other }.swap(*this);
        return *this;
    }
    FString& operator=(FString&& other) noexcept
    {
        FString{ std::move(other) }.swap(*this);
        return *this;
    }

private:
    char* p{};
    std::size_t Len{};
};

int main()
{
    std::cout << FString("Hello").GetData() << FString(" World!").GetData();
}
