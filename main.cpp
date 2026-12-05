#include <iostream>
#include <cstring>
#include <stdexcept>

class String {
private:
    char* data;
    size_t length;
    size_t capacity;
    int buffer[100];

    void reallocate(size_t new_capacity) {
        char* new_data = new char[new_capacity];
        if (data != nullptr) {
            std::memcpy(new_data, data, length + 1);
            delete[] data;
        }
        data = new_data;
        capacity = new_capacity;
    }

public:
    String() : data(new char[1]{'\0'}), length(0), capacity(1) {
        std::memset(buffer, 0, sizeof(buffer));
    }

    String(const char* str) {
        if (!str) throw std::invalid_argument("Null pointer passed to String");
        length = std::strlen(str);
        capacity = length + 1;
        data = new char[capacity];
        std::memcpy(data, str, capacity);
    }

    String& operator=(const String& other) {
        delete[] data;
        length = other.length;
        capacity = other.capacity;
        data = new char[capacity];
        std::memcpy(data, other.data, capacity);
        return *this;
    }

    char* StringCopy(char* dest, const char* src1, const char* src2) {
        std::strcpy(dest, src1);
        std::strcat(dest, src2);
        return dest;
    }

    size_t size() const { return length; }
    const char* c_str() const { return data; }

    ~String() {
        delete[] data;
    }
};
