#include <iostream>
#include <string>
using namespace std;

class transaction {
    public:
    int id;
    int amount;
    int borrowerid;
    int lenderid;
    int borrowday;
    int daysallowed;
    float finepercent;
    int returnday;
    bool ispaid;
    transaction* next;
};

class user {
    public:
    int id;
    string name;
    bool active;
    transaction* loanstorepay;    
    transaction* loanstoreceive;   
    user* left;
    user* right;
};

user* root = NULL;
int transactioncounter = 1;

user* createuser(int id, string name) {
    user* newuser = new user();
    newuser->id = id;
    newuser->name = name;
    newuser->active = true;
    newuser->loanstorepay = NULL;
    newuser->loanstoreceive = NULL;
    newuser->left = NULL;
    newuser->right = NULL;
    return newuser;
}

user* insertuser(user* node, int id, string name) {
    if (node == NULL) {
        return createuser(id, name);
    }
    if (id < node->id) {
        node->left = insertuser(node->left, id, name);
    } else if (id > node->id) {
        node->right = insertuser(node->right, id, name);
    }
    return node;
}

user* searchuser(user* node, int id) {
    if (node == NULL || node->id == id) {
        return node;
    }
    if (id < node->id) {
        return searchuser(node->left, id);
    }
    return searchuser(node->right, id);
}

void adduser() {
    int id;
    string name;
    cout << endl << "enter user id: ";
    cin >> id;
    cin.ignore();
    cout << "enter user name: ";
    getline(cin, name);
    
    if (searchuser(root, id) != NULL) {
        cout << "User with this ID already exists!" << endl;
        return;
    }
    
    root = insertuser(root, id, name);
    cout << "User added successfully!" << endl;
}

void updateuser() {
    int id;
    string name;
    cout << endl << "enter user ID to update: ";
    cin >> id;
    cin.ignore();
    
    user* user = searchuser(root, id);
    if (user == NULL) {
        cout << "User not found!" << endl;
        return;
    }
    
    cout << "enter new name: ";
    getline(cin, name);
    user->name = name;
    cout << "User updated successfully!" << endl;
}

void deleteuser() {
    int id;
    cout << endl << "enter user ID to delete: ";
    cin >> id;
    
    user* user = searchuser(root, id);
    if (user == NULL) {
        cout << "User not found!" << endl;
        return;
    }
    
    user->active = false;
    cout << "User marked as inactive!" << endl;
}

void displayuser(user* user) {
    if (user != NULL) {
        cout << "ID: " << user->id << ", Name: " << user->name << ", Active: " << (user->active ? "Yes" : "No") << endl;
    }
}

void searchanddisplayuser() {
    int id;
    cout << endl << "enter user ID to search: ";
    cin >> id;
    
    user* user = searchuser(root, id);
    if (user == NULL) {
        cout << "User not found!" << endl;
    } else {
        displayuser(user);
    }
}

void listusers(user* node) {
    if (node != NULL) {
        listusers(node->left);
        displayuser(node);
        listusers(node->right);
    }
}

void addtransactiontolist(transaction*& head, transaction* newtrans) {
    if (head == NULL) {
        head = newtrans;
    } else {
        transaction* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newtrans;
    }
}

void borrowmoney() {
    int borrowerid, lenderid, amount, borrowday, daysallowed;
    float finepercent;
    
    cout << endl << "enter borrower ID: ";
    cin >> borrowerid;
    cout << "enter lender ID: ";
    cin >> lenderid;
    
    user* borrower = searchuser(root, borrowerid);
    user* lender = searchuser(root, lenderid);
    
    if (borrower == NULL || lender == NULL) {
        cout << "One or both users not found!" << endl;
        return;
    }
    
    if (!borrower->active || !lender->active) {
        cout << "One or both users are inactive!" << endl;
        return;
    }
    
    cout << "enter amount: ";
    cin >> amount;
    cout << "enter borrow day number: ";
    cin >> borrowday;
    cout << "enter days allowed without fine: ";
    cin >> daysallowed;
    cout << "enter fine percentage: ";
    cin >> finepercent;
    
    transaction* trans = new transaction();
    trans->id = transactioncounter++;
    trans->amount = amount;
    trans->borrowerid = borrowerid;
    trans->lenderid = lenderid;
    trans->borrowday = borrowday;
    trans->daysallowed = daysallowed;
    trans->finepercent = finepercent;
    trans->returnday = -1;
    trans->ispaid = false;
    trans->next = NULL;

    addtransactiontolist(borrower->loanstorepay, trans);
    
    addtransactiontolist(lender->loanstoreceive, trans);
    
    cout << "Transaction ID " << trans->id << " created successfully!" << endl;
}

void returnloan() {
    int transid, returnday;
    cout << endl << "enter transaction ID: ";
    cin >> transid;
    cout << "enter return day number: ";
    cin >> returnday;
    
    user* borrower = NULL;
    transaction* trans = NULL;
    
    user* current = root;
    
    cout << "enter borrower ID: ";
    int borrowerid;
    cin >> borrowerid;
    
    borrower = searchuser(root, borrowerid);
    if (borrower == NULL) {
        cout << "borrower not found!" << endl;
        return;
    }
    
    trans = borrower->loanstorepay;
    while (trans != NULL && trans->id != transid) {
        trans = trans->next;
    }
    
    if (trans == NULL) {
        cout << "transaction not found!" << endl;
        return;
    }
    
    if (trans->ispaid) {
        cout << "Loan already paid!" << endl;
        return;
    }
    
    trans->returnday = returnday;
    trans->ispaid = true;
    
    int dayslate = returnday - (trans->borrowday + trans->daysallowed);
    int totalamount = trans->amount;
    
    if (dayslate > 0) {
        totalamount += dayslate*(trans->amount * trans->finepercent / 100);
        cout << "Payment is late by " << dayslate << " days." << endl;
        cout << "Fine applied: " << (trans->amount * trans->finepercent / 100) << endl;
    }
    
    cout << "Total amount paid: " << totalamount << endl;
    cout << "Loan returned successfully!" << endl;
}

void transferloan() {
    int newborrowerid, oldborrowerid, transid;
    
    cout << endl << "enter new borrower ID who takes responsibility: ";
    cin >> newborrowerid;
    cout << "enter old borrower ID: ";
    cin >> oldborrowerid;
    cout << "enter transaction ID: ";
    cin >> transid;
    
    user* newborrower = searchuser(root, newborrowerid);
    user* oldborrower = searchuser(root, oldborrowerid);
    
    if (newborrower == NULL || oldborrower == NULL) {
        cout << "One or both users not found!" << endl;
        return;
    }
    
    transaction* trans = oldborrower->loanstorepay;
    while (trans != NULL && trans->id != transid) {
        trans = trans->next;
    }
    
    if (trans == NULL) {
        cout << "transaction not found!" << endl;
        return;
    }
    
    if (trans->ispaid) {
        cout << "loan already paid!" << endl;
        return;
    }
    
    trans->borrowerid = newborrowerid;
    
    transaction* transcopy = new transaction(*trans);
    transcopy->next = NULL;
    addtransactiontolist(newborrower->loanstorepay, transcopy);
    
    cout << "loan transferred successfully!" << endl;
}

void checkaccount() {
    int id;
    cout << endl << "enter user ID: ";
    cin >> id;
    
    user* user = searchuser(root, id);
    if (user == NULL) {
        cout << "user not found!" << endl;
        return;
    }
    
    cout << endl << "=== Account Summary for " << user->name << " ===" << endl;
    
    cout << endl << "Loans to Repay:" << endl;
    transaction* temp = user->loanstorepay;
    int totaldebt = 0;
    while (temp != NULL) {
        if (!temp->ispaid) {
            cout << "  Transaction ID: " << temp->id << ", Amount: " << temp->amount << ", Lender ID: " << temp->lenderid << endl;
            totaldebt += temp->amount;
        }
        temp = temp->next;
    }
    cout << "Total Debt: " << totaldebt << endl;
    
    cout << endl << "Loans to Receive:" << endl;
    temp = user->loanstoreceive;
    int totalcredit = 0;
    while (temp != NULL) {
        if (!temp->ispaid) {
            cout << "  Transaction ID: " << temp->id << ", Amount: " << temp->amount << ", Borrower ID: " << temp->borrowerid << endl;
            totalcredit += temp->amount;
        }
        temp = temp->next;
    }
    cout << "Total Credit: " << totalcredit << endl;
    cout << "Net Balance: " << (totalcredit - totaldebt) << endl;
}

void checktransactions() {
    int id1, id2;
    cout << endl << "Enter First User ID: ";
    cin >> id1;
    cout << "Enter Second User ID: ";
    cin >> id2;
    
    user* user1 = searchuser(root, id1);
    user* user2 = searchuser(root, id2);
    
    if (user1 == NULL || user2 == NULL) {
        cout << "One or both users not found!" << endl;
        return;
    }
    
    cout << endl << "=== Transactions between " << user1->name << " and " << user2->name << " ===" << endl;
    
    transaction* temp = user1->loanstorepay;
    while (temp != NULL) {
        if (temp->lenderid == id2) {
            cout << "Transaction ID: " << temp->id << ", Amount: " << temp->amount  << ", Status: " << (temp->ispaid ? "Paid" : "Unpaid") << endl;
        }
        temp = temp->next;
    }
    
    temp = user1->loanstoreceive;
    while (temp != NULL) {
        if (temp->borrowerid == id2) {
            cout << "Transaction ID: " << temp->id << ", Amount: " << temp->amount << ", Status: " << (temp->ispaid ? "Paid" : "Unpaid") << endl;
        }
        temp = temp->next;
    }
}

void summarizesystem(user* node) {
    if (node != NULL) {
        summarizesystem(node->left);
        
        if (node->active) {
            cout << endl << "User: " << node->name << " (ID: " << node->id << ")" << endl;
            
            transaction* temp = node->loanstorepay;
            int totaldebt = 0;
            while (temp != NULL) {
                if (!temp->ispaid) {
                totaldebt += temp->amount;
            }
                temp = temp->next;
            }
            
            temp = node->loanstoreceive;
            int totalcredit = 0;
            while (temp != NULL) {
                if (!temp->ispaid) {
                totalcredit += temp->amount;
            }
                temp = temp->next;
            }
            
            cout << "  Total Debt: " << totaldebt << endl;
            cout << "  Total Credit: " << totalcredit << endl;
            cout << "  Net Balance: " << (totalcredit - totaldebt) << endl;
        }
        
        summarizesystem(node->right);
    }
}

int main() {
    int choice;
    
    while (true) {
        cout << endl << "===== Loan Tracking System =====" << endl;
        cout << "1. Add User" << endl;
        cout << "2. Update User" << endl;
        cout << "3. Delete User" << endl;
        cout << "4. Search User" << endl;
        cout << "5. List All Users" << endl;
        cout << "6. Borrow Money" << endl;
        cout << "7. Return Loan" << endl;
        cout << "8. Transfer Loan" << endl;
        cout << "9. Check Account" << endl;
        cout << "10. Check Transactions Between Users" << endl;
        cout << "11. Summarize System" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                    adduser();
                    break;
            case 2: 
                    updateuser(); 
                    break;
            case 3: 
                    deleteuser(); 
                    break;
            case 4: 
                    searchanddisplayuser();     
                    break;
            case 5: 
                cout << endl << "=== All Users ===" << endl;
                listusers(root); 
                break;
            case 6: 
                    borrowmoney(); 
                    break;
            case 7: 
                    returnloan(); 
                    break;
            case 8: 
                    transferloan(); 
                    break;
            case 9: 
                    checkaccount(); 
                    break;
            case 10: 
                    checktransactions(); 
                    break;
            case 11: 
                cout << endl << "=== System Summary ===" << endl;
                summarizesystem(root); 
                break;
            case 0: 
                cout << "Exiting..." << endl;
                return 0;
            default: 
                cout << "Invalid choice!" << endl;
        }
    }
    
    return 0;
}