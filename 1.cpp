#include<iostream>
#include"1.hpp"
#include<cmath>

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
            int k;
            cin>>k;
            v.push_back(k);
        }
    }
    void veclist::vecinsert(unsigned int size)
    {
        vec* temp=new vec(size);
        mpp[temp->id]=temp;
    }
    void veclist::vecdel()
    {
        cout<<"Enter the Id to be deleted\n";
        int n;
        cin>>n;
        if(!mpp.count(n))
        {
            cout<<"Id not found\n";
            return;
        }
        mpp.erase(n);
    }
    const vec* veclist::getvec(unsigned int id) const
    {
        auto it = mpp.find(id);
        if(it==mpp.end())
            return nullptr;
        return it->second;
    }
    void calcdist::euclidean(unsigned int id1, unsigned int id2, veclist* v1)
    {
        const vec* a=v1->getvec(id1);
        const vec* b=v1->getvec(id2);
        double d=0;
        if(a==nullptr || b==nullptr)
        {
            cout<<"Invalid ids\n";
            return;
        }
        if((a->n !=b->n))
        {
            cout<<"Invalid vectors\n";
            return;
        }
        for(int i=0;i<a->n;i++)
        {
            double diff=a->v[i]-b->v[i];
            d+=diff*diff;
        }
        d=sqrt(d);
        cout<<"Euclidean calcdist is: "<<d<<"\n";
    }
    void calcdist::cosine(unsigned int id1, unsigned int id2, veclist* v1)
    {
        const vec* a=v1->getvec(id1);
        const vec* b=v1->getvec(id2);
        double d=0;
        if(a==nullptr || b==nullptr)
        {
            cout<<"Invalid ids\n";
            return;
        }
        if(a->n != b->n)
        {
            cout<<"Invalid vectors\n";
            return;
        }
        int num=0,siga=0,sigb=0;
        for(int i=0;i<a->n;i++)
        {
            num += a->v[i] * b->v[i];
            siga += a->v[i] * a->v[i];
            sigb += b->v[i] * b->v[i];
        }
        if(siga==0 || sigb==0)
        {
            cout<<"Cosine distance is undefined for zero vector\n";
            return;
        }
        siga=sqrt(siga);
        sigb=sqrt(sigb);
        d=1-num/(siga*sigb);
        cout<<"Cosine calcdist is: "<<d<<"\n";
    }
    void calcdist::dot(unsigned int id1, unsigned int id2, veclist* v1)
    {
        const vec* a = v1->getvec(id1);
        const vec* b = v1->getvec(id2);
    if (a == nullptr || b == nullptr)
    {
        cout << "Invalid ID\n";
        return;
    }
    if (a->n != b->n)
    {
        cout << "Invalid vectors\n";
        return;
    }
    double d = 0;
    for (int i = 0; i < a->n; i++)
    {
        d += a->v[i] * b->v[i];
    }
    d = -d;
    cout << "Dot product distance is: " << d << "\n";
    }
int main()
{
    veclist* v1 = new veclist();
    calcdist* d1 = new calcdist();
    while(true)
    {
        cout<<"Enter 1 to insert\n";
        cout<<"Enter 2 to delete\n";
        cout<<"Enter 3 to find calcdist\n";
        cout<<"Press ctrl+c to stop\n";
        int n;
        cin>>n;
        switch(n)
        {
            case 1:
            cout<<"Enter size of vector\n";
            int k;
            cin>>k;
            v1->vecinsert(k);
            break;
            case 2:
            v1->vecdel();
            break;
            case 3:
            cout<<"Enter 1 for euclidean calcdist\n";
            cout<<"Enter 2 for cosine calcdist\n";
            cout<<"Enter 3 for dot product calcdist\n";
            int m;
            cin>>m;
            unsigned int id1,id2;
            cout<<"Enter the Id1 and Id2\n";
            cin>>id1>>id2;
            switch(m)
            {
                case 1:
                d1->euclidean(id1,id2,v1);
                break;
                case 2:
                d1->cosine(id1,id2,v1);
                break;
                case 3:
                d1->dot(id1,id2,v1);
                break;
                default:
                cout<<"Invalid entry\n";
            }
            break;
            default:
            cout<<"Invalid entry\n";
        }
    }
}