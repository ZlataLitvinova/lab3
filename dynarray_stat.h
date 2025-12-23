#include "dynarray.h"
class dynarr_stat : public dynarr
{
public:
    dynarr_stat(int len) : dynarr(len) {}
    dynarr_stat(dynarr& q) : dynarr(q) {}
    double average();
    int median();
    int minimum();
    int maximum();
};
