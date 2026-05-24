# 💰 Loan Tracking System

A console-based **Loan Management Application** written in **C++** that demonstrates core Data Structures and Algorithms (DSA) concepts. The system uses a **Binary Search Tree (BST)** for user management and **Linked Lists** for transaction tracking, enabling efficient loan operations between users with automatic fine calculation.

---

## 📋 Table of Contents

- [Features](#features)
- [Data Structures Used](#data-structures-used)
- [System Requirements](#system-requirements)
- [Installation](#installation)
- [Usage](#usage)
- [Menu Options Detailed](#menu-options-detailed)
- [Project Structure](#project-structure)
- [Class Diagram](#class-diagram)
- [Algorithm Details](#algorithm-details)
- [Sample Workflow](#sample-workflow)
- [Limitations & Future Improvements](#limitations--future-improvements)
- [Learning Outcomes](#learning-outcomes)
- [Contributing](#contributing)
- [License](#license)

---

## ✨ Features

### 👤 User Management
- **Add User** — Register a new user with unique ID and name
- **Update User** — Modify existing user's name
- **Delete User** — Soft-delete (mark inactive) to preserve transaction history
- **Search User** — Find user by ID with O(log n) average complexity
- **List All Users** — Display all users in sorted order (Inorder BST traversal)

### 💸 Loan Operations
- **Borrow Money** — Create a loan transaction between two active users
- **Return Loan** — Process repayment with automatic fine calculation for late returns
- **Transfer Loan** — Transfer loan responsibility from one borrower to another

### 📊 Reporting & Analytics
- **Check Account** — View total debt, credit, and net balance for any user
- **Check Transactions** — View all transactions between two specific users
- **System Summary** — Complete financial overview of all active users

### 🔒 Business Rules
- ✅ Unique user IDs enforced via BST
- ✅ Only **active** users can borrow or lend
- ✅ Automatic fine calculation: `fine = days_late × (amount × fine_percent / 100)`
- ✅ Soft deletion preserves historical transaction data
- ✅ Duplicate transaction prevention for paid loans

---

## 🏗️ Data Structures Used

| Structure | Purpose | Time Complexity (Avg) |
|-----------|---------|----------------------|
| **Binary Search Tree (BST)** | User storage & retrieval | Search: O(log n), Insert: O(log n) |
| **Singly Linked List** | Transaction chains per user | Traverse: O(m) where m = transactions |
| **Global Counter** | Auto-incrementing Transaction IDs | O(1) |

### Why BST for Users?
- Efficient O(log n) search, insert, and update operations
- Natural sorting via Inorder traversal for listing users
- Scalable for large user bases

### Why Linked List for Transactions?
- Dynamic memory allocation (no fixed size)
- Simple append operation for new loans
- Sequential access pattern matches business logic

---

## 💻 System Requirements

| Requirement | Specification |
|-------------|---------------|
| **Language** | C++ (Standard: C++11 or later) |
| **Compiler** | g++, clang++, MSVC, or any standard C++ compiler |
| **OS** | Windows, macOS, Linux |
| **Memory** | Minimal (~MB scale) |

### Compilation
```bash
# Using g++
g++ -o loan_system "DSA Prroject.cpp"

# Run
./loan_system
```

```bash
# Using clang++
clang++ -std=c++11 -o loan_system "DSA Prroject.cpp"
./loan_system
```

---

## 🚀 Installation

### Option 1: Direct Compile & Run
```bash
git clone <repository-url>
cd loan-tracking-system
g++ -o loan_system "DSA Prroject.cpp"
./loan_system
```

### Option 2: Using IDE
1. Open `DSA Prroject.cpp` in **Visual Studio**, **Code::Blocks**, or **CLion**
2. Build and run the project

---

## 🎮 Usage

### Main Menu
```
===== Loan Tracking System =====
1. Add User
2. Update User
3. Delete User
4. Search User
5. List All Users
6. Borrow Money
7. Return Loan
8. Transfer Loan
9. Check Account
10. Check Transactions Between Users
11. Summarize System
0. Exit
```

### Quick Start Example
```
1. Press 1 → Add User (ID: 101, Name: Alice)
2. Press 1 → Add User (ID: 102, Name: Bob)
3. Press 6 → Borrow Money
   - Borrower ID: 101
   - Lender ID: 102
   - Amount: 5000
   - Borrow Day: 1
   - Days Allowed: 7
   - Fine %: 10
4. Press 7 → Return Loan
   - Transaction ID: 1
   - Return Day: 10 (3 days late)
   - Fine applied: 1500
   - Total paid: 6500
5. Press 9 → Check Account (ID: 101) → Net Balance: 0
```

---

## 📋 Menu Options Detailed

| # | Option | Description |
|---|--------|-------------|
| 1 | **Add User** | Creates new user node in BST. Fails if ID exists. |
| 2 | **Update User** | Modifies name of existing user. |
| 3 | **Delete User** | Sets `active = false`. User cannot transact but history remains. |
| 4 | **Search User** | Finds and displays user by ID. |
| 5 | **List All Users** | Inorder traversal of BST — displays sorted by ID. |
| 6 | **Borrow Money** | Creates transaction linked to both borrower & lender. |
| 7 | **Return Loan** | Marks paid, calculates fine if `return_day > borrow_day + days_allowed`. |
| 8 | **Transfer Loan** | Moves unpaid loan from old borrower to new borrower. |
| 9 | **Check Account** | Shows debts, credits, and net balance for a user. |
| 10 | **Check Transactions** | Lists all transactions between two users (both directions). |
| 11 | **Summarize System** | Financial report for all active users. |
| 0 | **Exit** | Terminates the program. |

---

## 📁 Project Structure

```
DSA Prroject.cpp
│
├── Classes
│   ├── transaction
│   │   ├── int id              // Unique transaction ID
│   │   ├── int amount          // Principal amount
│   │   ├── int borrowerid      // Who owes money
│   │   ├── int lenderid        // Who lent money
│   │   ├── int borrowday       // Day loan started
│   │   ├── int daysallowed     // Grace period
│   │   ├── float finepercent   // Fine rate (%)
│   │   ├── int returnday       // Day returned (-1 if unpaid)
│   │   ├── bool ispaid         // Payment status
│   │   └── transaction* next   // Linked list pointer
│   │
│   └── user
│       ├── int id              // Unique user ID (BST key)
│       ├── string name         // User name
│       ├── bool active         // Account status
│       ├── transaction* loanstorepay    // Linked list (debts)
│       ├── transaction* loanstoreceive  // Linked list (credits)
│       ├── user* left          // BST left child
│       └── user* right         // BST right child
│
├── Global Variables
│   ├── user* root              // BST root node
│   └── int transactioncounter  // Auto-increment ID generator
│
├── User Management Functions
│   ├── createuser()
│   ├── insertuser()            // BST insertion
│   ├── searchuser()            // BST search
│   ├── adduser()
│   ├── updateuser()
│   ├── deleteuser()            // Soft delete
│   ├── displayuser()
│   ├── searchanddisplayuser()
│   └── listusers()             // Inorder traversal
│
├── Transaction Functions
│   ├── addtransactiontolist()  // Linked list append
│   ├── borrowmoney()
│   ├── returnloan()            // Fine calculation logic
│   ├── transferloan()
│   ├── checkaccount()
│   ├── checktransactions()
│   └── summarizesystem()       // BST traversal + aggregation
│
└── main()
    └── Menu-driven switch-case loop
```

---

## 🧩 Class Diagram

```
┌─────────────────┐         ┌─────────────────┐
│     user        │         │   transaction   │
├─────────────────┤         ├─────────────────┤
│ - id: int       │◄───────►│ - id: int       │
│ - name: string  │   1     │ - amount: int   │
│ - active: bool  │         │ - borrowerid: int│
│ - left: user*   │         │ - lenderid: int │
│ - right: user*  │         │ - borrowday: int│
│ - loanstorepay  │◄───────►│ - daysallowed: int│
│   : transaction*│   *     │ - finepercent: float│
│ - loanstoreceive│         │ - returnday: int│
│   : transaction*│         │ - ispaid: bool  │
└─────────────────┘         │ - next: transaction*│
                            └─────────────────┘
```

**Relationships:**
- **User → User**: BST parent-child (1:2)
- **User → Transaction**: One-to-Many (via linked lists)
- **Transaction → Transaction**: Singly linked list (next pointer)

---

## 🔬 Algorithm Details

### 1. BST Insertion (Users)
```cpp
user* insertuser(user* node, int id, string name) {
    if (node == NULL) return createuser(id, name);
    if (id < node->id) node->left = insertuser(node->left, id, name);
    else if (id > node->id) node->right = insertuser(node->right, id, name);
    return node;
}
```
**Complexity**: O(log n) average, O(n) worst case

### 2. Fine Calculation (Return Loan)
```cpp
int dayslate = returnday - (borrowday + daysallowed);
int totalamount = amount;
if (dayslate > 0) {
    totalamount += dayslate * (amount * finepercent / 100);
}
```
**Formula**: `Total = Principal + (Late Days × Principal × Fine%)`

### 3. Inorder Traversal (List Users)
```cpp
void listusers(user* node) {
    if (node != NULL) {
        listusers(node->left);   // Left subtree
        displayuser(node);        // Current node
        listusers(node->right);  // Right subtree
    }
}
```
**Output**: Users sorted by ID in ascending order

### 4. Linked List Append (Transactions)
```cpp
void addtransactiontolist(transaction*& head, transaction* newtrans) {
    if (head == NULL) head = newtrans;
    else {
        transaction* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newtrans;
    }
}
```
**Complexity**: O(m) where m = number of transactions

---

## 📝 Sample Workflow

```
===== Loan Tracking System =====
Enter choice: 1

enter user id: 101
enter user name: Alice
User added successfully!

Enter choice: 1
enter user id: 102
enter user name: Bob
User added successfully!

Enter choice: 6
enter borrower ID: 101
enter lender ID: 102
enter amount: 10000
enter borrow day number: 1
enter days allowed without fine: 7
enter fine percentage: 5
Transaction ID 1 created successfully!

Enter choice: 7
enter transaction ID: 1
enter return day number: 12
enter borrower ID: 101
Payment is late by 4 days.
Fine applied: 500
Total amount paid: 12000
Loan returned successfully!

Enter choice: 9
enter user ID: 101
=== Account Summary for Alice ===
Loans to Repay:
Total Debt: 0
Loans to Receive:
Total Credit: 0
Net Balance: 0

Enter choice: 11
=== System Summary ===
User: Alice (ID: 101)
  Total Debt: 0
  Total Credit: 0
  Net Balance: 0
User: Bob (ID: 102)
  Total Debt: 0
  Total Credit: 0
  Net Balance: 0
```

---

## ⚠️ Limitations & Future Improvements

### Current Limitations
- [ ] **No Data Persistence** — All data lost on program exit
- [ ] **BST Degradation** — No self-balancing (AVL/Red-Black tree), worst case O(n)
- [ ] **No Input Validation** — Negative amounts or invalid dates accepted
- [ ] **Memory Leaks** — No `delete` operations for BST/linked list nodes
- [ ] **No Transaction History Filter** — Cannot view only unpaid/paid loans separately
- [ ] **Single Instance** — No multi-user or network support
- [ ] **Console Only** — No GUI or web interface

### Suggested Enhancements
- [ ] Implement **AVL Tree** or **Red-Black Tree** for guaranteed O(log n) operations
- [ ] Add **file I/O** (CSV/JSON) for data persistence
- [ ] Implement **input validation** and error handling
- [ ] Add **memory cleanup** (destructors / `delete` operations)
- [ ] Create **GUI** using Qt or web interface
- [ ] Add **date handling** with actual calendar dates
- [ ] Implement **compound interest** calculation option
- [ ] Add **user authentication** and password protection
- [ ] Export reports to **PDF/Excel**
- [ ] Add **multi-currency** support

---

## 🎓 Learning Outcomes

This project demonstrates mastery of:
- ✅ **Binary Search Trees** — Insertion, search, deletion, traversal
- ✅ **Linked Lists** — Dynamic memory, traversal, append operations
- ✅ **Pointers** — Complex pointer manipulation (tree + list)
- ✅ **Object-Oriented Design** — Class structures and relationships
- ✅ **Modular Programming** — Separation of concerns via functions
- ✅ **Algorithm Design** — Fine calculation, aggregation logic

---

## 🤝 Contributing

Contributions are welcome! To contribute:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

Please ensure your code follows standard C++ conventions and includes comments for complex logic.

---

## 📜 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

> **Disclaimer**: This is an educational project for Data Structures & Algorithms coursework. Not intended for production financial use.

---

## 👨‍💻 Author

**DSA Project Team** — *Educational Implementation*

Built with 💻 and lots of `new`/`delete` operations.

---

## 📚 References

- [Introduction to Algorithms](https://mitpress.mit.edu/books/introduction-algorithms-third-edition) — Cormen, Leiserson, Rivest, Stein
- [Data Structures and Algorithm Analysis in C++](https://www.pearson.com/en-us/subject-catalog/p/data-structures-and-algorithm-analysis-in-c/P200000005792) — Mark Allen Weiss
- [GeeksforGeeks — BST](https://www.geeksforgeeks.org/binary-search-tree-data-structure/)
- [GeeksforGeeks — Linked List](https://www.geeksforgeeks.org/data-structures/linked-list/)

---

<p align="center">
  <i>⭐ Star this repository if it helped you learn DSA concepts!</i><br>
  <i>🐛 Found a bug? Open an issue!</i>
</p>
