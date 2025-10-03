#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <memory>
using namespace std;

class Account
{
    private:
    string user_name = "";
    int current_balance = 0;
    int acc_num;

    public:
    Account(){};
    Account(string first_name, string last_name, int amount_credited, int account_num)
    {
        user_name = first_name + last_name;
        current_balance += amount_credited;
        acc_num = account_num;
    }

    //overload << operator to write Account object
    friend ofstream & operator<<(ofstream &ofs, Account &acc)
    {
        ofs << acc.user_name << " " << acc.current_balance << " " << acc.acc_num << endl;
        return ofs;
    }

    //overload >> operator to read Account object
    friend ifstream & operator>>(ifstream &ifs, Account &acc)
    {  
        ifs >> acc.user_name >> acc.current_balance >> acc.acc_num;
        return ifs;
    }

    string get_username()
    { return user_name;}

    int get_balance()
    { return current_balance;}

    int get_accnum()
    { return acc_num;}

    void update_balance(int amount, int action)
    // action = 1: deposit, -1: withdraw
    {current_balance = current_balance + (action*amount);}

};

class Bank
{
    private:
    string bankfile = "My_Bank.txt";
    int num_accounts;
    int user_input;
    map<int, unique_ptr<Account>> accounts_map;

    public:
    static int count;
    int tocontinue = 1;
    Bank()
    {   
        read_bankfile();
        cout << " *** Banking System *** " << endl;
        cout << "       Select one option below:" << endl;
        cout << "       1 Open an Account" << endl;
        cout << "       2 Balance Enquiry" << endl;
        cout << "       3 Deposit" << endl;
        cout << "       4 Withdrawal" << endl;
        cout << "       5 Close an Account" << endl;
        cout << "       6 Show All Accounts" << endl;
        cout << "       7 Quit" << endl;

        while(tocontinue)
        {   
            cout << " Enter your choice:" << endl;
            cin >> user_input;
            act_on_userinput();

        }

    }

    void read_bankfile()
    {   
        //Read entire bankfile

        int max_accnum = 0;
        ifstream ifs(bankfile);
        if (!ifs) return;
        Account temp_acc;

        while(ifs >> temp_acc) 
        {
            if (temp_acc.get_accnum() > max_accnum)
            { max_accnum = temp_acc.get_accnum();}
            Bank::count = max_accnum;   //initialize count as max(exisiting account numbers)

            auto temp_acc_ptr = make_unique<Account>(temp_acc);
            accounts_map[temp_acc.get_accnum()] = move(temp_acc_ptr);
        }
        ifs.close();
    }

    void update_bankfile()
    {   
        //Erase existing contents and dump the latest accounts_map
        ofstream ofs(bankfile);
        for (auto &x: accounts_map)
        {
            ofs << *(x.second);
        }
        ofs.close();
    }
    

    void act_on_userinput()
    {   
        switch (user_input)
        {   
            case 1:
                {   
                    //Create a new account
                    count++;
                    string first_name, last_name;
                    int initial_balance;

                    //User input
                    cout << " Enter first name:" << endl;
                    cin >> first_name;
                    cout << " Enter last name:" << endl;
                    cin >> last_name;
                    cout << " Enter initial balance:" << endl;
                    cin >> initial_balance;
                    cout << first_name+last_name << " has been assigned account number "<< count << endl;
                    Account acc(first_name, last_name, initial_balance, count);

                    //Push account location indexed by its (account) number in a map
                    auto acc_ptr = make_unique<Account>(acc);
                    accounts_map[count] = move(acc_ptr);
                    
                    // write to bank-file
                    ofstream ofs(bankfile,ios::app);
                    ofs << acc;
                    ofs.close();
                    break;
                }

            case 2:
                {   
                    //Display an account's balance
                    int acc_num;
                    cout << " Enter account number:" << endl;
                    cin >> acc_num;
                    cout << accounts_map[acc_num]->get_username() << " has " << accounts_map[acc_num]->get_balance() << " $." << endl; 
                    break;
                }

            
            case 3:
                {   
                    //Deposit in an account
                    int acc_num, amt_deposit;
                    cout << " Enter account number" << endl;
                    cin >> acc_num;
                    cout << " Enter amount to be deposited" << endl;
                    cin >> amt_deposit;
                    accounts_map[acc_num]->update_balance(amt_deposit,1);

                    //update bankfile
                    update_bankfile();
                    break;

                }

                case 4:
                {   
                    //Withdraw from an account
                    int acc_num, amt_deposit;
                    cout << " Enter account number" << endl;
                    cin >> acc_num;
                    cout << " Enter amount to be withdrawn" << endl;
                    cin >> amt_deposit;
                    accounts_map[acc_num]->update_balance(amt_deposit,-1);

                    //update bankfile
                    update_bankfile();
                    break;
                }

                case 5:
                {   
                    //Delete an account
                    int acc_num;
                    cout << " Enter account number to be deleted" << endl;
                    cin >> acc_num;
                    accounts_map.erase(acc_num);

                    //update bankfile
                    update_bankfile();
                    break;
                }

            case 6:
                {   
                    //iterate over accounts_map
                    for(auto &x: accounts_map)
                    {
                        cout << x.second->get_username() << " has " << x.second->get_balance() << " $." << endl;
                    }  
                    break;                  
                }

            case 7:
                {   
                    //exit bank application  
                    tocontinue = 0;               
                    break;
                }


        }

    }


};
int Bank::count = 0;

int main()
{
    Bank mybank;
    return 0;
}