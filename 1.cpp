#include<iostream>
#include"1.hpp"
#include<cmath>

using namespace std;
int identity=0;
class vec
{
    vec(unsigned int x)
    {
        n=x;
        if(x==0)
        {
            cout<<"This is rejected\n";
            return;
        }
        id=identity++;
        v.reserve(x);
        for(int i=0;i<n;i++)
        {
            int k;
            cin>>k;
            v.push_back(k);
        }
    }
};
class veclist
{
    void vecinsert(unsigned int size)
    {
        vec* temp=new vec(size);
        mpp[temp->id]=temp;
    }
    void vecdel()
    {
        cout<<"Enter the Id to be deleted\n";
        int n;
        cin>>n;
        if(!mpp.count(n))
        {
            cout<<"Id not found\n";
            return;
        }
        vec* temp=mpp[n];
        mpp.erase(n);
    }
};
class calcdist
{
    void euclidean(unsigned int id1, unsigned int id2, veclist* v1)
    {
        double d=0;
        int s1=v1->mpp[id1].size(),s2=v1->mpp[id2].size();
        if(s1!=s2)
        {
            cout<<"invalid vectors\n";
            return;
        }
        for(int i=0;i<s1;i++)
        {
            d+=(v1->mpp[id1][i]-v1->mpp[id2][i])*v1->mpp[id1][i]-v1->mpp[id2][i];
        }
        d=sqrt(d);
        cout<<"Euclidean calcdist is: "<<d<<"\n";
    }
    void cosine(unsigned int id1, unsigned int id2, veclist* v1)
    {
        double d=0;
        int s1=v1->mpp[id1].size(),s2=v1->mpp[id2].size();
        if(s1!=s2 || (s1==0 && s2==0))
        {
            cout<<"invalid vectors\n";
            return;
        }
        int num=0,siga=0,sigb=0;
        for(int i=0;i<s1;i++)
        {
            num+=v1->mpp[id1][i]*v1->mpp[id2][i];
            siga+=v1->mpp[id1]*v1->mpp[id1];
            sigb+=v1->mpp[id2]*v1->mpp[id2];
        }
        siga=sqrt(siga);
        sigb=sqrt(sigb);
        d=num/(siga*sigb);
        cout<<"Cosine calcdist is: "<<d<<"\n";
    }
    void dot(unsigned int id1, unsigned int id2, veclist* v1)
    {
        double d=0;
        int s1=v1->mpp[id1].size(),s2=v1->mpp[id2].size();
        if(s1!=s2 || (s1==0 && s2==0))
        {
            cout<<"invalid vectors\n";
            return;
        }
        int num=0,siga=0,sigb=0;
        for(int i=0;i<s1;i++)
        {
            num+=v1->mpp[id1][i]*v1->mpp[id2][i];
            siga+=v1->mpp[id1]*v1->mpp[id1];
            sigb+=v1->mpp[id2]*v1->mpp[id2];
        }
        d=sqrt(siga+sigb-2*num);
    }
};
int main()
{
    veclist* v1 = new veclist();
    calcdist* d1 = new calcdist();
    int n;
    do
    {
        cout<<"Enter 1 to insert\n";
        cout<<"Enter 2 to delete\n";
        cout<<"Enter 3 to find calcdist\n";
        cout<<"Press ctrl+c to stop\n";
    }
    while(true);
    {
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