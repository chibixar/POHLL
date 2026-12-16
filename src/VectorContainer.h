#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class VectorContainer       // Уласны дынамічны масіў з ітэратарам і перамяшчэннем.
{
public:
    template <typename U>
    class BasicIterator     // Шаблонны паслядоўны ітэратар кантэйнера.
    {
        U* p_;              // Указальнік на бягучы элемент.

    public:
        explicit BasicIterator(U* p = nullptr) : p_(p) {}                           // Ініцыялізацыя ітэратара ўказальнікам на элемент.
        U& operator*() const { return *p_; }                                        // Доступ па спасылцы да бягучага элемента.
        U* operator->() const { return p_; }                                        // Доступ да членаў бягучага элемента.
        BasicIterator& operator++() { ++p_; return *this; }                         // Прэфіксны пераход да наступнага элемента.
        BasicIterator operator++(int) { BasicIterator t = *this; ++p_; return t; }  // Постфіксны пераход да наступнага элемента.
        bool operator==(const BasicIterator& o) const { return p_ == o.p_; }        // Праверка роўнасці двух ітэратараў.
        bool operator!=(const BasicIterator& o) const { return p_ != o.p_; }        // Праверка няроўнасці двух ітэратараў.
    };

    using Iterator = BasicIterator<T>;              // Змяняльны ітэратар кантэйнера.
    using ConstIterator = BasicIterator<const T>;   // Канстантны ітэратар кантэйнера.

private:
    T* data_ = nullptr;     // Указальнік на дынамічны буфер элементаў.
    size_t size_ = 0;       // Бягучая колькасць элементаў.
    size_t cap_ = 0;        // Вылучаная ёмістасць буфера.

    void reserve(size_t new_cap);   // Перавылучэнне буфера пры павелічэнні ёмістасці.

public:
    VectorContainer() = default;                                    // Канструктар па змаўчанні.
    VectorContainer(const VectorContainer&) = delete;               // Забарона капіравання для ўнікальнага валодання.
    VectorContainer& operator=(const VectorContainer&) = delete;    // Забарона прысвойвання капіраваннем.

    VectorContainer(VectorContainer&& o) noexcept;              // Канструктар перамяшчэння з перадачай буфера.
    VectorContainer& operator=(VectorContainer&& o) noexcept;   // Аператар прысвойвання перамяшчэннем.
    ~VectorContainer();                                         // Дэструктар з вызваленнем дынамічнай памяці.

    void push_back(T value);                // Даданне элемента ў канец кантэйнера.
    void insert(size_t index, T value);     // Устаўка элемента на зададзеную пазіцыю.
    T erase(size_t index);                  // Выдаленне элемента па індэксе з яго вяртаннем.

    T& operator[](size_t i);                // Індэксаваны доступ да элемента з праверкай меж.
    const T& operator[](size_t i) const;    // Канстантны індэксаваны доступ да элемента.

    size_t size() const;    // Вяртанне бягучай колькасці элементаў.
    bool empty() const;     // Праверка на адсутнасць элементаў.

    T* data();              // Указальнік на ўнутраны масіў элементаў.
    const T* data() const;  // Канстантны ўказальнік на ўнутраны масіў.

    Iterator begin();               // Ітэратар на пачатак кантэйнера.
    Iterator end();                 // Ітэратар за апошнім элементам кантэйнера.
    ConstIterator begin() const;    // Канстантны ітэратар на пачатак кантэйнера.
    ConstIterator end() const;      // Канстантны ітэратар за апошнім элементам.
};

#include "VectorContainer.tpp"
