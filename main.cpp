#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// User ka data store karne ke liye structure
struct User
{
    string name;
    int pin;
    double balance;
};

// File se saaray users ko read karne ka function
vector<User> loadAllUsers()
{
    vector<User> users;
    ifstream file("C:\\Users\\ABC\\OneDrive\\Documents\\Desktop\\Atm-project.txt");
    User temp;
    while (file >> temp.name >> temp.pin >> temp.balance)
    {
        users.push_back(temp);
    }
    file.close();
    return users;
}

// Saaray users ka data wapis file mein save karne ka function
void saveAllUsers(const vector<User> &users)
{
    ofstream file("C:\\Users\\ABC\\OneDrive\\Documents\\Desktop\\Atm-project.txt");
    for (const auto &u : users)
    {
        file << u.name << " " << u.pin << " " << u.balance << endl;
    }
    file.close();
}

int main()
{
    while (true)
    {
        string inputName, cardInput;
        int enteredPin;
        bool found = false;

        cout << "\n==========================================" << endl;
        cout << "      WELCOME TO Student  BANK ATM      " << endl;
        cout << "==========================================" << endl;

        cout << "\n Please insert your ATM Card (type 'insert'): ";
        cin >> cardInput;

        if (cardInput == "insert" || cardInput == "INSERT")
        {
            vector<User> allUsers = loadAllUsers();

            cout << " \n Enter the Name of ATM Account: ";
            cin >> inputName;

            int userIndex = -1;
            for (int i = 0; i < allUsers.size(); i++)
            {
                if (allUsers[i].name == inputName)
                {
                    found = true;
                    userIndex = i;
                    break;
                }
            }

            if (found)
            {
                // Purana User mil gaya
                cout << "\n Account Found! \n\n Enter your 4-number PIN: ";
                cin >> enteredPin;

                if (enteredPin == allUsers[userIndex].pin)
                {
                    bool userSession = true;
                    while (userSession)
                    {
                        int choice;
                        cout << "\n--- WELCOME " << allUsers[userIndex].name << " --- \n " << endl;
                        cout << " 1. Check Balance \n 2. Deposit Money \n 3. Withdraw Cash \n 4. Exit \n\n Option: ";
                        cin >> choice;

                        if (choice == 1)
                        {
                            cout << "\n Current Balance: $" << allUsers[userIndex].balance << endl;
                        }
                        else if (choice == 2)
                        {
                            double dep;
                            cout << "\n Enter amount to deposit: $";
                            cin >> dep;
                            allUsers[userIndex].balance += dep;
                            saveAllUsers(allUsers);
                            cout << "\n Success!" << endl;
                        }
                        else if (choice == 3)
                        {
                            double with;
                            cout << "\n Enter amount to withdraw: $";
                            cin >> with;
                            if (with <= allUsers[userIndex].balance)
                            {
                                allUsers[userIndex].balance -= with;
                                saveAllUsers(allUsers);

                                // Aapki khas instructions
                                cout << " \n------------------------------------------" << endl;
                                cout << " \n >> PLEASE TAKE YOUR CARD" << endl;
                                cout << " \n >> TAKE YOUR CASH" << endl;
                                cout << "------------------------------------------" << endl;

                                userSession = false; // Reset for next user
                            }
                            else
                            {
                                cout << " \n Insufficient balance!" << endl;
                            }
                        }
                        else if (choice == 4)
                        {
                            userSession = false;
                        }
                    }
                }
                else
                {
                    cout << " \n INCORRECT PIN! " << endl;
                }
            }
            else
            {
                // Naya User register karein
                cout << " Account not found. Creating new entry for " << inputName << endl;
                User newUser;
                newUser.name = inputName;
                cout << " \n Set your new 4-digit PIN: ";
                cin >> newUser.pin;
                newUser.balance = 1000.0; // Initial balance

                allUsers.push_back(newUser);
                saveAllUsers(allUsers);

                cout << "\n Registration Successful! " << endl;
            }
        }
        else
        {
            cout << " Card not detected." << endl;
        }

        cout << "\n [SYSTEM RESETTING FOR NEXT USER...]" << endl;
    }
    return 0;
}