#include<bits/stdc++.h>
using namespace std;


void prims()
{
    int n; 
    cout<<"Enter the number of cities: ";
    cin>>n;

    cout<<endl;

    vector<string> cities(n);
    cout<<"Enter city names: " << endl;
    for(int i = 0; i<n; i++)
    {
        cin>>cities[i];
    }

    cout<<endl;
    
    map<string, vector<pair<string, int>>> graph;

    int e;
    cout<<"Enter number of edges: ";
    cin>> e;

    for(int i = 0; i<e; i++)
    {
        string u,v;
        int cost;

        cout<<"\nEnter source city : ";
        cin>> u;

        cout<<"Enter destination city : ";
        cin>> v;

        cout<<"Enter cost : ";
        cin>>cost;

        graph[u].push_back({v,cost});
        graph[v].push_back({u,cost});
    }

    cout<<endl;

    priority_queue<
    pair<int, pair<string, string>>, 
    vector<pair<int, pair<string, string>>>,
    greater<pair<int, pair<string, string>>>
    > pq;

    map<string, bool> visited;

    string start = cities[0];
    visited[start] = true;

    int totalcost = 0;
    for(auto x: graph[start])
    {
        pq.push({x.second, {start, x.first}});
    }

    while(!pq.empty())
    {
        auto current  = pq.top();
        pq.pop();

        string from = current.second.first;
        string to = current.second.second;
        int cost = current.first;

        if(visited[to])
            continue;
        
        visited[to] = true;
        totalcost +=cost;

        cout<<from <<" --> "<<to << " : " << cost<<endl;

        for(auto x: graph[to])
        {
            pq.push({x.second, {to, x.first}});
        }
    }

    cout<< "total minimum cost : " << totalcost << endl;


}
int main()
{
    prims();
    return 0;
}