#include<iostream>
#include"1.hpp"
#include<cmath>
#include <limits>
#include <algorithm>
using namespace std;
int identity=0;
    vec::vec(unsigned int x)
    {
        n=x;
        if(x==0)
        {
            cout<<"This is rejected\n";
            return;
        }
        id=identity++;
        v.reserve(x);
        cout<<"Enter the elements\n";
        for(int i=0;i<n;i++)
        {
            
            float k;
            cin>>k;
            v.push_back(k);
        }
    }
    void veclist::vecinsert(unsigned int size)
    {
        vec* temp=new vec(size);
        mpp[temp->id]=temp;
        cout << "Vector inserted with ID: " << temp->id << "\n";
    }
    void veclist::vecdel()
    {
        cout<<"Enter the Id to be deleted\n";
        int id;
        cin>>id;
        auto it=mpp.find(id);
        if(it==mpp.end())
        {
            cout<<"Id not found\n";
            return;
        }
        delete it->second;
        mpp.erase(it);
    }
    const vec* veclist::getvec(unsigned int id) const
    {
        auto it = mpp.find(id);
        if(it==mpp.end())
            return nullptr;
        return it->second;
    }
    vector<pair<unsigned int, double>> veclist::search(const vector<float>&query, unsigned int k, const DistanceMetric& metric)
    {
        vector<pair<unsigned int, double>> result;
        if(k==0 || query.size()==0)
        return result;
        for(auto it:mpp)
        {
            if(it.second->v.size()!=query.size())
            continue;
            result.push_back({it.second->id,metric.calculate(query,it.second->v)});
        }
        sort(result.begin(),result.end(),[](const auto& a, const auto& b){return a.second<b.second;});
        if(result.size()>k)
        result.resize(k);
        return result;
    }
    double Euclidean::calculate(const vector<float>&a, const vector<float>&b)const
    {
        double d=0;
        for(int i=0;i<a.size();i++)
        {
            double diff=a[i]-b[i];
            d+=diff*diff;
        }
        d=sqrt(d);
        return d;
    }
    double Cosine::calculate(const vector<float>& a,const vector<float>& b) const
    {
        double dot = 0, siga = 0, sigb = 0;
        for (int i = 0; i < a.size(); i++)
        {
            dot += a[i] * b[i];
            siga += a[i] * a[i];
            sigb += b[i] * b[i];
        }
        if (siga == 0 || sigb == 0)
            return numeric_limits<double>::infinity();
        return 1.0 - dot / (sqrt(siga) * sqrt(sigb));
    }
    double DotProduct::calculate(const vector<float>& a,const vector<float>& b) const
    {
        double d = 0;
        for (int i = 0; i < a.size(); i++)
        {
            d += a[i] * b[i];
        }
        return -d;
    }
int main()
{
    veclist vectors;
    Euclidean euclidean;
    Cosine cosine;
    DotProduct dotProduct;

    while (true)
    {
        cout << "\n1. Insert vector\n";
        cout << "2. Delete vector\n";
        cout << "3. Top-K search\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        int choice;
        if (!(cin >> choice))
            break;

        switch (choice)
        {
            case 1:
            {
                int size;
                cout << "Enter vector size: ";
                cin >> size;

                if (size <= 0)
                {
                    cout << "Invalid vector size\n";
                    break;
                }

                vectors.vecinsert(static_cast<unsigned int>(size));
                break;
            }

            case 2:
            {
                vectors.vecdel();
                break;
            }

            case 3:
            {
                int size;
                cout << "Enter query vector size: ";
                cin >> size;

                if (size <= 0)
                {
                    cout << "Invalid query size\n";
                    break;
                }

                vector<float> query(static_cast<size_t>(size));
                cout << "Enter query elements:\n";
                for (float& value : query)
                    cin >> value;

                unsigned int k;
                cout << "Enter K: ";
                cin >> k;

                cout << "Choose metric: 1. Euclidean  2. Cosine  3. Dot product\n";
                int metricChoice;
                cin >> metricChoice;

                const DistanceMetric* metric = nullptr;
                switch (metricChoice)
                {
                    case 1: metric = &euclidean; break;
                    case 2: metric = &cosine; break;
                    case 3: metric = &dotProduct; break;
                    default:
                        cout << "Invalid metric choice\n";
                        break;
                }

                if (metric == nullptr)
                    break;

                auto answer = vectors.search(query, k, *metric);

                if (answer.empty())
                    cout << "No matching vectors found\n";
                else
                {
                    cout << "Top-K results (ID : score):\n";
                    for (const auto& item : answer)
                        cout << item.first << " : " << item.second << '\n';
                }
                break;
            }

            case 0:
                return 0;

            default:
                cout << "Invalid choice\n";
        }
    }

    return 0;
}