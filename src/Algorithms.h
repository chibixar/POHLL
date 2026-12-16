#pragma once
#include <cstddef>
#include <utility>

template <typename It, typename Pred>
It find_if_own(It first, It last, Pred pred)    // Лінейны пошук першага элемента па прэдыкаце.
{
    for (; first != last; ++first)
        if (pred(*first))
            return first;
    return last;
}

template <typename It, typename Pred>
size_t count_if_own(It first, It last, Pred pred)   // Падлік элементаў, што задавальняюць прэдыкат.
{
    size_t n = 0;
    for (; first != last; ++first)
        if (pred(*first))
            ++n;
    return n;
}

template <typename It, typename Less>
void sort_own(It first, It last, Less less)     // Сартаванне метадам выбару з уласным кампаратарам.
{
    for (It i = first; i != last; ++i)
    {
        It smallest = i;
        It j = i;
        ++j;
        for (; j != last; ++j)
            if (less(*j, *smallest))
                smallest = j;
        if (smallest != i)
            std::swap(*i, *smallest);
    }
}
