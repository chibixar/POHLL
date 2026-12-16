#pragma once

template <typename T>
void VectorContainer<T>::reserve(size_t new_cap)
{
    if (new_cap <= cap_)
        return;
    T* fresh = new T[new_cap];              // Вылучэнне новага буфера большай ёмістасці.
    for (size_t i = 0; i < size_; ++i)
        fresh[i] = std::move(data_[i]);     // Перамяшчэнне існуючых элементаў у новы буфер.
    delete[] data_;                         // Вызваленне папярэдняга буфера.
    data_ = fresh;
    cap_ = new_cap;
}

template <typename T>
VectorContainer<T>::VectorContainer(VectorContainer&& o) noexcept
    : data_(std::exchange(o.data_, nullptr)),
      size_(std::exchange(o.size_, 0)),
      cap_(std::exchange(o.cap_, 0)) {}     // Перадача валодання буферам з абнуленнем крыніцы.

template <typename T>
VectorContainer<T>& VectorContainer<T>::operator=(VectorContainer&& o) noexcept
{
    if (this != &o)
    {
        delete[] data_;     // Вызваленне ўласнага буфера перад перамяшчэннем.
        data_ = std::exchange(o.data_, nullptr);
        size_ = std::exchange(o.size_, 0);
        cap_ = std::exchange(o.cap_, 0);
    }
    return *this;
}

template <typename T>
VectorContainer<T>::~VectorContainer()
{
    delete[] data_;     // Вызваленне дынамічнага масіва элементаў.
}

template <typename T>
void VectorContainer<T>::push_back(T value)
{
    if (size_ == cap_)
        reserve(cap_ == 0 ? 8 : cap_ * 2);  // Падваенне ёмістасці пры запаўненні буфера.
    data_[size_++] = std::move(value);
}

template <typename T>
void VectorContainer<T>::insert(size_t index, T value)
{
    if (index > size_)
        throw std::out_of_range("VectorContainer::insert: index out of range");
    if (size_ == cap_)
        reserve(cap_ == 0 ? 8 : cap_ * 2);      // Пашырэнне буфера перад устаўкай элемента.
    for (size_t i = size_; i > index; --i)
        data_[i] = std::move(data_[i - 1]);     // Зрух элементаў управа ад пазіцыі ўстаўкі.
    data_[index] = std::move(value);
    ++size_;
}

template <typename T>
T VectorContainer<T>::erase(size_t index)
{
    if (index >= size_)
        throw std::out_of_range("VectorContainer::erase: index out of range");
    T removed = std::move(data_[index]);        // Захаванне выдаляемага элемента для вяртання.
    for (size_t i = index; i + 1 < size_; ++i)
        data_[i] = std::move(data_[i + 1]);     // Зрух астатніх элементаў улева.
    data_[size_ - 1] = T();
    --size_;
    return removed;
}

template <typename T>
T& VectorContainer<T>::operator[](size_t i)
{
    if (i >= size_) throw std::out_of_range("VectorContainer: index out of range");     // Праверка выхаду індэкса за межы.
    return data_[i];
}

template <typename T>
const T& VectorContainer<T>::operator[](size_t i) const
{
    if (i >= size_) throw std::out_of_range("VectorContainer: index out of range");     // Праверка выхаду індэкса за межы.
    return data_[i];
}

template <typename T>
size_t VectorContainer<T>::size() const { return size_; }   // Вяртанне бягучай колькасці элементаў.

template <typename T>
bool VectorContainer<T>::empty() const { return size_ == 0; }   // Праверка кантэйнера на пустату.

template <typename T>
T* VectorContainer<T>::data() { return data_; }     // Вяртанне ўказальніка на буфер.

template <typename T>
const T* VectorContainer<T>::data() const { return data_; }     // Вяртанне канстантнага ўказальніка на буфер.

template <typename T>
typename VectorContainer<T>::Iterator VectorContainer<T>::begin() { return Iterator(data_); }   // Ітэратар на першы элемент.

template <typename T>
typename VectorContainer<T>::Iterator VectorContainer<T>::end() { return Iterator(data_ + size_); }     // Ітэратар за апошнім элементам.

template <typename T>
typename VectorContainer<T>::ConstIterator VectorContainer<T>::begin() const { return ConstIterator(data_); }   // Канстантны ітэратар на пачатак.

template <typename T>
typename VectorContainer<T>::ConstIterator VectorContainer<T>::end() const { return ConstIterator(data_ + size_); }     // Канстантны ітэратар на канец.
