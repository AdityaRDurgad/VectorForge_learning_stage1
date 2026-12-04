#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <utility>
using namespace std;
class vec
{
    public:
    unsigned int id;
    int n;
    vector<float>v;
    vec(unsigned int x);
};
class DistanceMetric
{
    public:
    virtual double calculate(const vector<float>&a, const vector<float>&b) const =0;
};
class veclist
{
    public:
    void vecinsert(unsigned int size);
    void vecdel();
    const vec* getvec(unsigned int id) const;
    vector<pair<unsigned int, double>> search(const vector<float>&query, unsigned int k, const DistanceMetric& metric);
    private:
    map<unsigned int,vec*>mpp;
};
class Euclidean : public DistanceMetric
{
    public:
    double calculate(const vector<float>&a, const vector<float>&b) const override;
};
class Cosine : public DistanceMetric
{
    public:
    double calculate(const vector<float>&a, const vector<float>&b) const override;
};
class DotProduct : public DistanceMetric
{
    public:
    double calculate(const vector<float>&a, const vector<float>&b) const override;
};
