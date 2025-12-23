#include <fstream>
#include <sstream>
#include <iostream>
#include <cmath>
#include "dynarray_pgm.h"
using namespace std;
// Конструктор по умолчанию
dynarr_pgm::dynarr_pgm() : dynarr_stat(0)
{
    len = 0;
    width = 0;
    hight = 0;
    value = 0;
    p = NULL;
}
// Копирующий конструктор
dynarr_pgm::dynarr_pgm(dynarr_pgm& q)  : dynarr_stat(q)
{
    if (q.width == 0 || q.hight == 0 || q.len == 0 || q.p == NULL)
    {
        cout << "Image is invalid or empty!" << endl;
        return;
    }
    if (q.len != q.width * q.hight)
    {
        cout << "Invalid image width or hight for creating" << endl;
        return;
    }
    for(int i = 0; i < q.len; i++)
    {
        if (q.p[i] > q.value)
        {
            cout << "Invalid pixel value of the image for creating" << endl;
            return;
        }
    }
    len = q.len;
    width = q.width;
    hight = q.hight;
    value = q.value;
    p = new int[len];
    for(int i = 0; i < len; i++)
    {
        p[i] = q.p[i];
    }
}
// Метод для загрузки данных из файла PGM ASCII с именем s в объект
void dynarr_pgm::load(const string& s)
{
    // По умолчанию все значения объекта нулевые
    len = 0;
    width = 0;
    hight = 0;
    value = 0;
    p = NULL;
    // Открываем файл с именем s на чтение через поток
    ifstream file(s);
    // Если файл не читается, то ошибка
    if (!file)
    {
        cout << "Can not open the file " << s << endl;
        return;
    }
    // Здесь будет храниться очередная, вычитанная из файла строка
    string line;
    // Первая строка - маркер формата.
    getline(file, line);
    string magicNumber = line;
    // Для PGM в кодировке ASCII необходимо, чтобы было "P2", иначе - ошибка
    if (magicNumber != "P2")
    {
        cout << "Invalid PGM ASCII file format!" << endl;
        return;
    }
    // Чтение размеров изображения и максимального оттенка
    int iwidth = 0, ihight = 0, ivalue = 0;
    while (iwidth == 0 || ihight == 0 || ivalue == 0)
    {
        // Читаем из файла очередную строку
        getline(file, line);
        // Пропускаем строки с комментариями, начинающиеся с #
        if (line[0] == '#') continue;
        // Создаем поток для строки line для удобного чтения из нее
        istringstream istr(line);
        if (iwidth == 0)
        {
            // Читаем из строки число столбцов и строк
            istr >> iwidth >> ihight;
        } else if (ivalue == 0)
        {
            // Читаем из потока строки максимальный оттенок
            istr >> ivalue;
        }
    }
    if (iwidth == 0 || ihight == 0)
    {
        cout << "Invalid image width or hight when loading!" << endl;
        return;
    }
    // Создаем динамический массив и переписываем в него
    // последовательно все строки данных о пикселях из файла
    int* d = new int[iwidth * ihight];
    int ilen = 0;
    for (int i = 0; i < iwidth * ihight; ++i)
    {
        if (!(file >> d[i]))
        {
            cout << "Error pixel reading" << endl;
            file.close();
            return;
        }
        if (d[i] > ivalue)
        {
            cout << "Pixel value is more then Max Value" << endl;
            file.close();
            return;
        }
        ilen++;
    }
    file.close();
    // Вывод информации об изображении
    cout << "Format: " << magicNumber << endl;
    cout << "Size: " << iwidth << "x" << ihight << endl;
    cout << "Max. Value: " << ivalue << endl;
    cout << "Total pixels: " << ilen << endl;
    if (ilen != iwidth * ihight) {
        cout << "Number of pixels not equals to size!" << endl;
        return;
    }
    width = iwidth;
    hight = ihight;
    len = iwidth*ihight;
    value = ivalue;
    p = d;
}
// Метод для записи данных из из объекта в файл PGM ASCII с именем s
void dynarr_pgm::store(const string& s)
{
    if (len == 0 || p == NULL)
    {
        cout << "Can not store empty image" << endl;
        return;
    }
    for (int i = 0; i < len; i++)
    {
        if (p[i] > value)
        {
            cout << "Invalid pixel value of the image for storing" << endl;
            return;
        }
    }
    // Открываем файл на запись
    ofstream file(s);
    // Если файл не читается, то ошибка
    if (!file)
    {
        cout << "Can not open the file " << s << endl;
        return;
    }
    // Записываем тип файла PGM ASCII (магическое число)
    file << "P2" << endl;
    // Записываем параметры изображения в файл
    file << width << ' ' << hight << endl;
    file << value << endl;
    // Последовательно записываем все данные о пикселях в файл
    for (int i = 0; i < len; i++)
    {
        file << p[i] << endl;
    }
    file.close();
}

// Вносит в изображение случайный шум,
// заданного в процентах уровня
void dynarr_pgm::noise(int level)
{
    if (len == 0 || p == NULL)
    {
        cout << "Can not noise empty image" << endl;
        return;
    }
    // Уровень должен быть от 0 до 100%
    if(level < 0 || level > 100)
    {
        cout << "Invalid noise level!" << endl;
        return;
    }
    // Проходим по всему изображению
    for(int i = 0; i < len; i++)
    {
        // Формируем плюс-минус случайное значение оттенка в
        // процентах level от значения в точке.
        if(p[i])
            p[i] += (((rand() % (p[i] * 2)) - p[i]) * level) / 100;
        // Ограничиваем значение максимальным и минимальным
        // возможными оттенками. Если яркость сильно повысилась,
        // то повышаем и максимальный отттенок изображения
        if (p[i] > 255) p[i] = 255;
        if (p[i] < 0) p[i] = 0;
        if (p[i] > value) value = p[i];
    }
}

// Осуществляет построчно медианную фильтрацию изображения
// с окном шириной в window точек и возвращает указатель
// на объект - отфильтрованное изображение
dynarr_pgm* dynarr_pgm::median(int window)
{
    if (len == 0 || p == NULL)
    {
        cout << "Can not filter empty image" << endl;
        return NULL;
    }
    // Создаем объект - копию изображения.
    dynarr_pgm* image = new dynarr_pgm(*this);
    // Проходим по всем строкам изображения
    for(int i = 0; i < hight; i++)
    {
        // Проходим по всем элементам строки,
        // у которых есть window соседей справа
        for(int j = 0; j < width - window; j++)
        {
            // Вычисляем смещение j-го элемента в i-й строке
            int bias = i * width + j;
            // Создаем динамический массив dynarr_stat для элементов
            // изображения, попадающих в окно и копируем элементы в массив
            dynarr_stat* rowarr = new dynarr_stat(window);
            for(int k = 0; k < window; k++)
            {
                rowarr->set(p[bias + k], k);
            }
            // Вычисляем и помещаем медиану в копию изображения
            // image->set(rowarr->median(), bias + window / 2);
            image->p[bias + window / 2] = rowarr->median();
        }
    }
    return image;
}

// Осуществляет построчно фильтрацию изображения скользящим
// средним шириной в window точек и возвращает указатель
// на объект - отфильтрованное изображение
dynarr_pgm* dynarr_pgm::average(int window)
{
    if (len == 0 || p == NULL)
    {
        cout << "Can not filter empty image" << endl;
        return NULL;
    }
    // Создаем объект - копию изображения.
    dynarr_pgm* image = new dynarr_pgm(*this);
    // Проходим по всем строкам изображения
    for(int i = 0; i < hight; i++)
    {
        // Проходим по всем элементам строки,
        // у которых есть window соседей справа
        for(int j = 0; j < width - window; j++)
        {
            // Вычисляем смещение j-го элемента в i-й строке
            int bias = i * width + j;
            // Создаем динамический массив dynarr_stat для элементов
            // изображения, попадающих в окно и копируем элементы в массив
            dynarr_stat* rowarr = new dynarr_stat(window);
            for(int k = 0; k < window; k++)
            {
                rowarr->set(p[bias + k], k);
            }
            // Вычисляем и помещаем медиану в копию изображения
            // image->set(rowarr->median(), bias + window / 2);
            image->p[bias + window / 2] = round(rowarr->average());
        }
    }
    return image;
}

// Осуществляет построчно фильтрацию матрицы изображения
// бегущим средним с коэкффициентом k и возвращает указатель
// на объект - отфильтрованное изображение
dynarr_pgm* dynarr_pgm::simple_average(double k)
{
    if (len == 0 || p == NULL)
    {
        cout << "Can not filter empty image" << endl;
        return NULL;
    }
    // Создаем объект - копию изображения.
    dynarr_pgm* image = new dynarr_pgm(*this);
    // Проходим по всем строкам изображения
    for(int i = 0; i < hight; i++)
    {
        // Вычисляем смещение первого элемента в i-й строке
        int bias = i * width;
        // Первый элемент строки - стартовый
        int normalised = p[bias];
        // image->set(normalised, 0);
        image->p[bias] = normalised;
        // Проходим по всем остальным элементам строки
        for(int j = 1; j < width; j++)
        {
            // Вычисляем бегущее среднее и записываем в матрицу
            normalised = p[bias + j] * k + normalised * (1-k);
            normalised += (p[bias + j] - normalised) * k;
            image->p[bias + j] = normalised;
        }
    }
    return image;
}
