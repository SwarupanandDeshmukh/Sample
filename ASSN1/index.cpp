#include<bits/stdc++.h>
using namespace std;

class Graph
{
    public:
        map<string, vector<string>> adj;

        void addFriend(string u, string v)
        {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        void recommend(string person)
        {
            map<string, bool> visited;
            queue<string> q;
            vector<string> direct;
            vector<string> recommended;
            
            visited[person] = true;
            q.push(person);
            
            int lvl = 0;
            while(!q.empty() && lvl < 2)
            {
                int size = q.size();
                while(size--)
                {
                    string current = q.front();
                    q.pop();

                    for(string neigh : adj[current])
                    {
                        if(!visited[neigh])
                        {
                            visited[neigh] = true;
                            q.push(neigh);

                            if(lvl == 0)
                                direct.push_back(neigh);
                            
                            else if(lvl == 1)
                                recommended.push_back(neigh);
                        }
                    }
                }

                lvl++;
            }

            cout<<"Direct friends: " <<endl;

            for(string s: direct)
                cout<< s <<" ";
            
            cout<<endl;
            if(recommended.empty())
                cout<<"No friends to recommend !!"<<endl;
            
            else
            {
                cout<<"Recommended friends: "<< endl;

                for(string t: recommended)
                    cout<< t <<" ";
            }
            
            cout<<endl;

        }


        void dfs(string person, map<string, bool> &visited)
        {
            visited[person] = true;
            cout<< person << " ";
            for(string neigh : adj[person])
            {
                if(!visited[neigh])
                {
                   dfs(neigh, visited);
                }
            }


        }

        void community()
        {
            map<string, bool> visited;

            int cmty = 1;

            cout<<"Communities : "<<endl;

            for(auto x: adj)
            {
                string person = x.first;
                if(!visited[person])
                {
                    cout<<"Community " << cmty << endl;
                    dfs(person, visited);
                    cout<<endl;
                    cmty++;
                }

            }
        }
};

int main()
{
    Graph g;

    int n;
    cout<<"Enter number of friendships (edges) : ";
    cin>>n;

    string u,v;
    for(int i = 0; i<n; i++)
    {
        cin>> u >> v;
        g.addFriend(u,v);
    }
    cout<<endl;

    int ch;

    do{
        cout<<"\n SOCIAL NETWORK ANALYSIS" <<endl;
        cout<<"1. BFS (FRIEND RECOMMENDATION) "<<endl;
        cout<<"2. DFS (FIND COMMUNITIES) " <<endl;
        cout<<"3. EXIT" <<endl;

        cout<<"Enter choice: ";
        cin>>ch;

        if(ch == 1)
        {
            string name;
            cout<<"Enter name of the person: ";
            cin>>name;
            cout<<endl;
            g.recommend(name);
        }

        else if(ch == 2)
        {
            g.community();
        }

    }while(ch != 3);
    
    return 0;
}