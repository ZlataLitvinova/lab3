#include <iostream>
#include "dynarray_stat.h"
using namespace std;
double dynarr_stat::average()
{
    if (len == 0)
    {
        cout << "Array is empty. Average is 0." << endl;
        return 0.0;
    }
    double sum = 0;
    for (int i = 0; i < len; i++)
        sum += p[i];
    return sum / len;
}

int dynarr_stat::median()
{
    if (len == 0)
    {
        cout << "Array is empty. Median is 0." << endl;
        return 0.0;
    }

    // Копируем элементы во временный массив
    int* tmp = new int[len];
    for (int i = 0; i < len; i++)
        tmp[i] = p[i];

    // Простая сортировка (пузырьком)
    for (int i = 0; i < len - 1; i++)
        for (int j = 0; j < len - 1 - i; j++)
            if (tmp[j] > tmp[j + 1])
            {
                int t = tmp[j];
                tmp[j] = tmp[j + 1];
                tmp[j + 1] = t;
            }

    int median = tmp[len / 2];

    delete [] tmp;
    return median;
}

int dynarr_stat::minimum()
{
    if (len == 0)
    {
        cout << "Array is empty. Min element is 0." << endl;
        return 0;
    }
    int minel = p[0];
    for (int i = 1; i < len; i++)
    {
        if (p[i] < minel)
            minel = p[i];
    }
    return minel;
}

int dynarr_stat::maximum()
{
    if (len == 0)
    {
        cout << "Array is empty. Max element is 0." << endl;
        return 0;
    }
    int maxel = p[0];
    for (int i = 1; i < len; i++)
    {
        if (p[i] > maxel)
            maxel = p[i];
    }
    return maxel;
}
