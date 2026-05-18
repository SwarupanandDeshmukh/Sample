#include<bits/stdc++.h>
using namespace std;

bool ask(string question)
{
    char ans;
    cout<< question << " Enter Y or N: ";
    cin>>ans;

    while(ans !='Y' && ans != 'y' && ans != 'N' && ans != 'n')
    {
        cout<<"Enter Y or N";
        cin>>ans;
    }

    return (ans == 'Y' || ans == 'y');
}

struct Rule
{
    vector<int> conditions;
    string problem;
    string solution;
};

int main()
{
    cout<<"\n -------------- EXPERT SYSTEM ---------------" << endl;
    
    vector<bool> fact(10);

    fact[0] = ask("1. Is computer not turning on?");
    fact[1] = ask("2. Is power cable connected?");
    fact[2] = ask("3. Is Internet not working?");
    fact[3] = ask("4. Is WiFi connected?");
    fact[4] = ask("5. Is router working?");
    fact[5] = ask("6. Is system running slow?");
    fact[6] = ask("7. Are too many programs running?");
    fact[7] = ask("8. Is printer not printing?");
    fact[8] = ask("9. Unable to Login?");
    fact[9] = ask("10. Is screen blank?");

    cout<<endl;


    vector<Rule> rules = {
        {{0, -1},
        "Power cable Issue",
        "Check or reinsert the cable properly"},

        {{2, -3, -4},
        "Wifi Issue",
        "Connect to Wifi"},

        {{2, 3, -4},
        "Router Malfunction",
        "Restart the router"},

        {{5,6},
        "System Overloaded",
        "Stop unneccessary programs from running"},

        {{7},
        "Printer Issue",
        "Check printer connection"},

        {{8},
        "Login Issue",
        "Check password"},

        {{9},
        "Display Issue",
        "Check monitor cable"},

    };

    bool found = false;

    for(auto rule : rules)
    {
        bool match = true;

        for(int cond : rule.conditions)
        {
            if(cond >=0)
            {
                if(!fact[cond])
                {
                    match = false;
                    break;
                }
            }
            else
            {
                if(fact[-cond])
                {
                    match = false;
                    break;
                }
            }
        }

        if(match)
        {
            found = true;

            cout<<"Problem : " << rule.problem << endl;
            cout<<"Solution: " << rule.solution << endl;
        }
    }

    if(!found)
    {
        cout<<"No exact issue detected !!" <<endl;
    }

    return 0;
}

