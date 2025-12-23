#include <iostream>
#include "dynarray_stat.h"
using namespace std;
class dynarr_pgm : public dynarr_stat
{
protected:
    int width;
    int hight;
    int value;
public:
    dynarr_pgm();
    dynarr_pgm(dynarr_pgm& q);
    void load(const string& s);
    void store(const string& s);
    void noise(int level);
    dynarr_pgm* median(int window);
    dynarr_pgm* average(int window);
    dynarr_pgm* simple_average(double k);
};
