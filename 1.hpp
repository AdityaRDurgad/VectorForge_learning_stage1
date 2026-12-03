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
    const vec* getvec(unsigned int id) const;
    private:
    map<unsigned int,vec*>mpp;
};
class calcdist
{
    public:
    void euclidean(unsigned int id1, unsigned int id2,veclist* v1);
    void cosine(unsigned int id1, unsigned int id2,veclist* v1);
    void dot(unsigned int id1, unsigned int id2,veclist* v1);
};