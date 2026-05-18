#include<bits/stdc++.h>
using namespace std;

struct Job
{
    int profit;
    int deadline;
};

bool cmp(Job a, Job b)
{
    return a.profit > b.profit;
}

void jobSchedule(vector<int> profits, vector<int> deadlines)
{  
    int n = profits.size();
    vector<Job> job(n);

    for(int i = 0; i<n; i++)
    {
        job[i] = {profits[i], deadlines[i]};
    }

    sort(job.begin(), job.end(), cmp);
    int maxdead = 0;
    for(int i = 0; i<n; i++)
    {
        maxdead = max(maxdead, job[i].deadline);
    }

    int totalprof = 0;
    vector<int> slot(maxdead, -1);

    for(int i = 0; i<n; i++)
    {
        for(int j = job[i].deadline - 1; j>=0; j--)
        {
            if(slot[j] == -1)
            {
                slot[j] = i;
                totalprof += job[i].profit;
                break;
            }
        }
    }

    cout<<"Total profit: " << totalprof << endl;


    for(int i = 0; i<maxdead; i++)
    {
        cout<<"Slot " << i ;
        if(slot[i] != -1)
            cout<<" " << job[slot[i]].profit <<endl;
        else
            cout<<" Empty" << endl;
    }

}

int main()
{
    int n; 
    cout<<"Enter number of jobs: ";
    cin>>n;

    vector<int> profits(n), deadlines(n);

    cout<<"\nEnter profits : ";
    for(int i = 1; i<=n; i++)
    {
        cin>>profits[i];
    }
 
   cout<<"\nEnter deadlines : ";
    for(int i = 1; i<=n; i++)
    {
        cin>>deadlines[i];
    }

    jobSchedule(profits, deadlines);

    return 0;
}