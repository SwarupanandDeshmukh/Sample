#include<bits/stdc++.h>
using namespace std;


class Solution
{
    public:

    bool safe(vector<string> &board, int row, int col, int n)
    {
        for(int i = 0; i<n; i++)
        {
            if(board[row][i] == 'Q')
                return false;
        }

        for(int i = 0; i<n; i++)
        {
            if(board[i][col] == 'Q')
                return false;
        }

        for(int i=row, j = col; i>=0 &&j>=0; i--,j--)
        {
            if(board[i][j] == 'Q')
                return false;
        }


          for(int i=row, j = col; i>=0 && j<n; i--,j++)
        {
            if(board[i][j] == 'Q')
                return false;
        }

        return true;


    }


    void helper(vector<string> board, vector<vector<string>> &res, int row, int n)
        {
            if(row == n)
            {
                res.push_back(board);
                return;
            }

            for(int i = 0; i<n; i++)
            {
                if(safe(board, row, i, n))
                {
                    board[row][i] = 'Q';
                    helper(board, res, row+1, n);
                    board[row][i] = '.';
                }
            }

        }

    vector<vector<string>> solver(int n)
    {
        vector<string> board(n, string(n, '.'));
        vector<vector<string>> res;

        helper(board, res, 0, n);
        return res;

    }
};

int main()
{ 
    Solution s;
    int n; 
    cout<<"Enter number of rows for N-Queens: ";
    cin>>n; 

    vector<vector<string>> result = s.solver(n);

    if(result.empty())
        cout<<"\nNo Solution found " <<endl;
    else
    {
        for(int k = 0; k<result.size(); k++)
        {
            cout<<"Solution " << k+1 << endl;

            for(string r: result[k])
                cout<< r << endl;
            cout<<endl;
        }
    }

    return 0;
}