#include <iostream>
#include <vector>
#include <map>
#include <cmath>
using namespace std;
class vec
{
    public:
    unsigned int id;
    int n;
    vector<float>v;
    vec(unsigned int x);
};
class veclist
{
    public:
    void vecinsert(unsigned int size);
    void vecdel();
    private:
    map<unsigned int,vec*>mpp;
};
class calcdist
{
    public:
    void euclidean(unsigned int id1, unsigned int id2);
    void cosine(unsigned int id1, unsigned int id2);
    void dot(unsigned int id1, unsigned int id2);
};