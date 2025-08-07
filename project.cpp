#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

int total_saving_accounts = 0;
int total_current_accounts = 0;

class account {
public:
    string name_of_account_holder;
    string name_of_joint_account_holder;
    long long int account_number;
    int balance;
    string type_of_account;
    string pin;

    // Single account holder constructor
    account(string accholdername, int bal, string typeofacc, string pc) {
        account_number = rand() % 100000 + 1000000000;
        name_of_account_holder = accholdername;
        balance = bal;
        type_of_account = typeofacc;
        pin = pc;
        name_of_joint_account_holder = "No Joint Holder in this account";
    }

    // Joint account holder constructor
    account(string accholdername, string jointholdername, int bal, string typeofacc, string pc) {
        account_number = rand() % 100000 + 1000000000;
        name_of_account_holder = accholdername;
        name_of_joint_account_holder = jointholdername;
        balance = bal;
        type_of_account = typeofacc;
        pin = pc;
    }
};

vector<account> accts;

void display_details(long long int accnum) {
    bool acc_exists = false;
    for (auto &it : accts) {
        if (it.account_number == accnum) {
            acc_exists = true;
            cout << "\nAccount Number : " << it.account_number;
            cout << "\nAccount Holder Name : " << it.name_of_account_holder;
            cout << "\nJoint Holder Name : " << it.name_of_joint_account_holder;
            cout << "\nBalance in your account : " << it.balance;
            cout << "\nType of Account : " << it.type_of_account << endl;
        }
    }
    if (!acc_exists) {
        cout << "Account doesn't exist with given Account Number." << endl;
    }
}

bool create_account(vector<account>& accts) {
    string accholder_name;
    cout << "\nENTER YOUR DETAILS HERE : ";
    cout << "\nName of Account Holder : ";
    cin >> accholder_name;

    string is_joint;
    cout << "\nDo you want to have joint holder account? Type YES/NO : ";
    cin >> is_joint;

    string joint_holder = "No Joint Holder in this account";
    if (is_joint == "YES") {
        cout << "Enter the name of Joint Holder : ";
        cin >> joint_holder;
    }

    string pin;
    cout << "\nEnter the pin : ";
    cin >> pin;

    string typeofacc;
    int choice;
    cout << "\nEnter the type of account : ";
    cout << "1 - Savings Account\n";
    cout << "2 - Current Account\n";
    cout << "Enter your choice here : ";
    cin >> choice;
    typeofacc = (choice == 1) ? "Savings" : "Current";

    int balance;
    cout << "\nEnter the balance you want to have initially in your account : ";
    cin >> balance;

    if (typeofacc == "Current" && balance < 10000) {
        cout << "\nINSUFFICIENT BALANCE to create a Current Account\n";
        return false;
    }

    account ob = (is_joint == "YES")
        ? account(accholder_name, joint_holder, balance, typeofacc, pin)
        : account(accholder_name, balance, typeofacc, pin);

    accts.push_back(ob);
    if (typeofacc == "Savings") total_saving_accounts++;
    else total_current_accounts++;

    cout << "\nACCOUNT CREATED SUCCESSFULLY\n";
    display_details(ob.account_number);
    return true;
}

bool change_pin() {
    long long int accnum;
    cout << "Enter your account number : ";
    cin >> accnum;
    for (auto &it : accts) {
        if (it.account_number == accnum) {
            string oldpin;
            cout << "Enter the old pin : ";
            cin >> oldpin;
            if (oldpin == it.pin) {
                cout << "Enter new pin : ";
                cin >> it.pin;
                cout << "Pin changed successfully.\n";
                return true;
            } else {
                cout << "Invalid Pin.\n";
                return false;
            }
        }
    }
    cout << "Account doesn't exist with given Account Number.\n";
    return false;
}

bool deposit_into_account() {
    long long int accnum;
    cout << "Enter your account number : ";
    cin >> accnum;
    for (auto &it : accts) {
        if (it.account_number == accnum) {
            string pinfordepo;
            cout << "Enter the pin : ";
            cin >> pinfordepo;
            if (pinfordepo == it.pin) {
                int deposit_amount;
                cout << "Enter the amount you want to deposit : ";
                cin >> deposit_amount;
                it.balance += deposit_amount;
                cout << "\nDeposit successful.\n";
                return true;
            } else {
                cout << "Invalid Pin.\n";
                return false;
            }
        }
    }
    cout << "Account doesn't exist with given Account Number.\n";
    return false;
}

bool withdraw_from_account() {
    long long int accnum;
    cout << "Enter your account number : ";
    cin >> accnum;
    for (auto &it : accts) {
        if (it.account_number == accnum) {
            string pinforwd;
            cout << "Enter the pin : ";
            cin >> pinforwd;
            if (pinforwd == it.pin) {
                int withdraw_amount;
                cout << "Enter the amount you want to withdraw : ";
                cin >> withdraw_amount;
                if (it.balance >= withdraw_amount) {
                    it.balance -= withdraw_amount;
                    cout << "\nWithdrawal successful.\n";
                    return true;
                } else {
                    cout << "Insufficient Balance.\n";
                    return false;
                }
            } else {
                cout << "Invalid Pin.\n";
                return false;
            }
        }
    }
    cout << "Account doesn't exist with given Account Number.\n";
    return false;
}

bool balance_inquiry() {
    long long int accnum;
    cout << "Enter your account number : ";
    cin >> accnum;
    for (auto &it : accts) {
        if (it.account_number == accnum) {
            cout << "\nThe balance in your account is : " << it.balance << endl;
            return true;
        }
    }
    cout << "Account doesn't exist with given Account Number.\n";
    return false;
}

bool close_account() {
    long long int accnum;
    cout << "Enter your account number : ";
    cin >> accnum;
    for (size_t i = 0; i < accts.size(); ++i) {
        if (accts[i].account_number == accnum) {
            accts.erase(accts.begin() + i);
            cout << "\nAccount closed successfully.\n";
            return true;
        }
    }
    cout << "Account doesn't exist with given Account Number.\n";
    return false;
}

bool view_account_details() {
    for (auto &it : accts) {
        display_details(it.account_number);
    }
    return true;
}

void admin_menu() {
    int option;
    do {
        cout << "\nADMIN MENU:\n";
        cout << "1) View Total Number of Accounts\n";
        cout << "2) View All Account Details\n";
        cout << "3) Back to Main Menu\n";
        cout << "Enter option: ";
        cin >> option;

        switch (option) {
            case 1:
                cout << "Total Number of Accounts: " << accts.size() << endl;
                break;
            case 2:
                view_account_details();
                break;
            case 3:
                return;
            default:
                cout << "Invalid Option.\n";
                break;
        }
    } while (option != 3);
}

void user_menu() {
    int choice;
    do {
        cout << "\nUSER MENU:\n";
        cout << "1) Create New Account\n";
        cout << "2) Change Pin\n";
        cout << "3) Deposit\n";
        cout << "4) Withdraw\n";
        cout << "5) Balance Inquiry\n";
        cout << "6) Close Account\n";
        cout << "7) View Account Details\n";
        cout << "8) Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: create_account(accts); break;
            case 2: change_pin(); break;
            case 3: deposit_into_account(); break;
            case 4: withdraw_from_account(); break;
            case 5: balance_inquiry(); break;
            case 6: close_account(); break;
            case 7: view_account_details(); break;
            case 8: return;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 8);
}

void welcome() {
    int choice;
    do {
        cout << "\nWELCOME TO BANKING SYSTEM\n";
        cout << "1) ADMINISTRATOR\n";
        cout << "2) USER\n";
        cout << "3) EXIT\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: admin_menu(); break;
            case 2: user_menu(); break;
            case 3: exit(0);
            default: cout << "Invalid Option\n"; break;
        }
    } while (choice != 3);
}

int main() {
    welcome();
    return 0;
}