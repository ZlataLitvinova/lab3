#include <iostream>
#include <sstream>
#include <cmath>
#include "dynarray_pgm.h"
using namespace std;
int main()
{
    int median_window[3] = {2, 5, 10};
    int average_window[3] = {2, 5, 10};
    double k[3] = {0.1, 0.4, 0.8};
    int noise = 30;

    // строка-поток для храения полного имени файла
    ostringstream name("");

    for(int i = 1; i <= 5; i++)
    {
        // Создаем динамический объект c пустым изображением
        dynarr_pgm* pimage1 = new dynarr_pgm;
        // Создаем строку с именем файла изображения
        name.str("");
        name << "image" << i << ".pgm";
        // Загружаем изображение
        pimage1->load(name.str());
        cout << "Image " << name.str() << " loaded" << endl;
        // и записывем его копию в каталог img<номер>
        name.str("");
        name << "img" << i << "/image" << i << ".pgm";
        pimage1->store(name.str());
        cout << "Image " << name.str() << " stored in " << name.str() << endl;
        // Накладываем на изображение шум в 30% и записываем изображение с шумом
        pimage1->noise(noise);
        name.str("");
        name << "img" << i << "/image" << i << "_noise_" << noise << ".pgm";
        pimage1->store(name.str());
        cout << "Noised image stored in " << name.str() << endl;
        // Создаем изображения с разными видами фильтрации и сохраняем их
        for(int j = 0; j < 3; j++)
        {
            // Создаем изображение с медианным фильтром
            dynarr_pgm* mimage = pimage1->median(median_window[j]);
            // Создаем строку с именем каталога и добавляем к названию файла
            // значение медианы и расширение .pgm
            name.str("");
            name << "img" << i << "/image" << i << "_m_" << median_window[j] << ".pgm";
            // Сохраняем изображение в файл
            mimage->store(name.str());
            cout << "Median filtered image stored in " << name.str() << endl;
            delete mimage;

            // Создаем изображение с фильтром скользящее среднее
            dynarr_pgm* aimage = pimage1->average(average_window[j]);
            name.str("");
            name << "img" << i << "/image" << i << "_a_" << average_window[j] << ".pgm";
            // Сохраняем изображение в файл
            aimage->store(name.str());
            cout << "Average filtered image stored in " << name.str() << endl;
            delete aimage;

            // Создаем изображение с фильтром бегущее среднее
            dynarr_pgm* simage = pimage1->simple_average(k[j]);
            name.str("");
            name << "img" << i << "/image" << i << "_s_" << "0p" << round(k[j]*10) << ".pgm";
            // Сохраняем изображение в файл
            simage->store(name.str());
            cout << "Simple filtered image stored in " << name.str() << endl;
            delete simage;
        }

        delete pimage1;
    }
    cout << "Finish." << endl;
    cout << "Press any key to exit." << endl;
    cin.get();
    return 0;
}
