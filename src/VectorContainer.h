#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

// Уласны дынамічны масіў з ітэратарам і падтрымкай семантыкі перамяшчэння.
template <typename T>
class VectorContainer
{
public:
    // Шаблонны паслядоўны ітэратар для абыходу элементаў кантэйнера.
    template <typename U>
    class BasicIterator
    {
        U* p_; // Указальнік на бягучы элемент.

    public:
        explicit BasicIterator(U* p = nullptr) : p_(p) {}
        U& operator*() const { return *p_; }
        U* operator->() const { return p_; }
        BasicIterator& operator++() { ++p_; return *this; }
        BasicIterator operator++(int) { BasicIterator t = *this; ++p_; return t; }
        bool operator==(const BasicIterator& o) const { return p_ == o.p_; }
        bool operator!=(const BasicIterator& o) const { return p_ != o.p_; }
    };

    using Iterator = BasicIterator<T>;
    using ConstIterator = BasicIterator<const T>;

private:
    T* data_ = nullptr; // Указальнік на дынамічны буфер элементаў.
    size_t size_ = 0;   // Бягучая колькасць элементаў.
    size_t cap_ = 0;    // Вылучаная ёмістасць буфера.

    // Перавылучэнне памяці пры запаўненні буфера.
    void reserve(size_t new_cap);

public:
    VectorContainer() = default;
    // Забарона капіравання для бяспечнай працы з разумнымі ўказальнікамі.
    VectorContainer(const VectorContainer&) = delete;
    VectorContainer& operator=(const VectorContainer&) = delete;

    VectorContainer(VectorContainer&& o) noexcept;
    VectorContainer& operator=(VectorContainer&& o) noexcept;
    ~VectorContainer();

    void push_back(T value);
    void insert(size_t index, T value);
    T erase(size_t index);

    T& operator[](size_t i);
    const T& operator[](size_t i) const;

    size_t size() const;
    bool empty() const;

    T* data();
    const T* data() const;

    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;
};

#include "VectorContainer.tpp"
