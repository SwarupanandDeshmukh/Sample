#include<bits/stdc++.h>
using namespace std;

struct Student
{
    string name;
    int marks;
};

int main()
{
    int n;
    cout<<"Enter the number of students: ";
    cin>>n;
    Student s[n];

    for(int i = 0; i<n; i++)
    {
        cout<<"\nEnter student " << i+1 << " name ";
        cin>>s[i].name;
        
        cout<<"Enter marks ";
        cin>>s[i].marks;
    }

    for(int i = 0; i<n-1; i++)
    {
        int maxidx = i;
        for(int j = i+1; j<n; j++)
        {
            if(s[j].marks > s[maxidx].marks)
                maxidx = j;
        }

        Student tmp = s[i];
        s[i] = s[maxidx];
        s[maxidx] = tmp;
    }

    cout<<"\nTop ranked students: ";

    for(int i = 0; i<n; i++)
    {
        cout<<"\n" << s[i].name << endl;
        cout<<s[i].marks << endl;
    }

    return 0;

}