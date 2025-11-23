# Assignment 39

## Title: Write a program to implement a product inventory management system for a shop using a search tree data structure. Each product must store the following information: 
-  Unique Product Code
-  Product Name 
-  Price 
-  Quantity in Stock 
-  Date Received 
-  Expiration Date 
- Implement the following operations: 1. Insert a product into the tree ( organized by product name). 2. Display all items in the inventory using inorder traversal. 3. List expired items in prefix (preorder) order of their names.

## Theory

This program implements a product inventory management system using a Binary Search Tree (BST) data structure. Each product is stored as a node in the BST, with the product name used as the key for sorting. The BST ensures that products are organized alphabetically by name, allowing for efficient insertion and traversal operations.

Key features of the system:
- **Product Information**: Each product stores unique code, name, price, quantity in stock, date received, and expiration date.
- **Insert Operation**: Adds new products to the BST, maintaining alphabetical order by product name.
- **Display All Products**: Uses inorder traversal to display all products sorted by name.
- **List Expired Products**: Uses preorder traversal to list products that have expired, based on the current date comparison with expiration dates.

The BST provides O(log n) average time complexity for insertions, and traversals are O(n) for displaying all products. Date comparisons are handled using C++'s time functions to determine expired items.

## Code

```cpp
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ------------------ Product Node Structure ------------------
struct Product_sdm {
    string code_sdm;
    string name_sdm;
    float price_sdm;
    int quantity_sdm;
    string dateReceived_sdm;
    string expiryDate_sdm;
    Product_sdm* left_sdm;
    Product_sdm* right_sdm;
};

// ------------------ Create a New Product Node ------------------
Product_sdm* createNode_sdm(string code_sdm, string name_sdm, float price_sdm, int qty_sdm,
                    string received_sdm, string expiry_sdm) {
    Product_sdm* newNode_sdm = new Product_sdm();
    newNode_sdm->code_sdm = code_sdm;
    newNode_sdm->name_sdm = name_sdm;
    newNode_sdm->price_sdm = price_sdm;
    newNode_sdm->quantity_sdm = qty_sdm;
    newNode_sdm->dateReceived_sdm = received_sdm;
    newNode_sdm->expiryDate_sdm = expiry_sdm;
    newNode_sdm->left_sdm = newNode_sdm->right_sdm = nullptr;
    return newNode_sdm;
}

// ------------------ Insert Product into BST (sorted by name) ------------------
Product_sdm* insert_sdm(Product_sdm* root_sdm, string code_sdm, string name_sdm, float price_sdm, int qty_sdm,
                string received_sdm, string expiry_sdm) {
    if (root_sdm == nullptr)
        return createNode_sdm(code_sdm, name_sdm, price_sdm, qty_sdm, received_sdm, expiry_sdm);

    if (name_sdm < root_sdm->name_sdm)
        root_sdm->left_sdm = insert_sdm(root_sdm->left_sdm, code_sdm, name_sdm, price_sdm, qty_sdm, received_sdm, expiry_sdm);
    else if (name_sdm > root_sdm->name_sdm)
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm, code_sdm, name_sdm, price_sdm, qty_sdm, received_sdm, expiry_sdm);
    else
        cout << "Duplicate Product Name not allowed!\n";

    return root_sdm;
}

// ------------------ Display All Products (Inorder Traversal) ------------------
void inorder_sdm(Product_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return;
    inorder_sdm(root_sdm->left_sdm);
    cout << "\nProduct Code: " << root_sdm->code_sdm
         << "\nProduct Name: " << root_sdm->name_sdm
         << "\nPrice: " << root_sdm->price_sdm
         << "\nQuantity: " << root_sdm->quantity_sdm
         << "\nDate Received: " << root_sdm->dateReceived_sdm
         << "\nExpiration Date: " << root_sdm->expiryDate_sdm
         << "\n-----------------------------------";
    inorder_sdm(root_sdm->right_sdm);
}

// ------------------ Helper: Convert Date (DD/MM/YYYY) to struct tm ------------------
tm parseDate_sdm(const string &dateStr_sdm) {
    tm date_sdm = {};
    sscanf(dateStr_sdm.c_str(), "%d/%d/%d", &date_sdm.tm_mday, &date_sdm.tm_mon, &date_sdm.tm_year);
    date_sdm.tm_mon -= 1;
    date_sdm.tm_year -= 1900;
    return date_sdm;
}

// ------------------ Check if a Product is Expired ------------------
bool isExpired_sdm(const string &expiryDate_sdm) {
    time_t now_sdm = time(0);
    tm *today_sdm = localtime(&now_sdm);
    tm exp_sdm = parseDate_sdm(expiryDate_sdm);
    time_t expTime_sdm = mktime(&exp_sdm);
    return difftime(now_sdm, expTime_sdm) > 0;
}

// ------------------ Display Expired Products (Preorder Traversal) ------------------
void listExpired_sdm(Product_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return;

    // Visit Root
    if (isExpired_sdm(root_sdm->expiryDate_sdm)) {
        cout << "\nEXPIRED PRODUCT:\n";
        cout << "Product Code: " << root_sdm->code_sdm
             << "\nProduct Name: " << root_sdm->name_sdm
             << "\nPrice: " << root_sdm->price_sdm
             << "\nQuantity: " << root_sdm->quantity_sdm
             << "\nDate Received: " << root_sdm->dateReceived_sdm
             << "\nExpiration Date: " << root_sdm->expiryDate_sdm
             << "\n-----------------------------------";
    }

    // Visit Left and Right (Preorder)
    listExpired_sdm(root_sdm->left_sdm);
    listExpired_sdm(root_sdm->right_sdm);
}

// ------------------ Main Function ------------------
int main() {
    Product_sdm* root_sdm = nullptr;
    int choice_sdm;

    do {
        cout << "\n========== Product Inventory Management ==========\n";
        cout << "1. Insert a Product\n";
        cout << "2. Display All Products (Sorted by Name)\n";
        cout << "3. List Expired Products (Preorder)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;
        cin.ignore(); // to handle newline after cin

        if (choice_sdm == 1) {
            string code_sdm, name_sdm, dateReceived_sdm, expiryDate_sdm;
            float price_sdm;
            int quantity_sdm;

            cout << "Enter Product Code: ";
            getline(cin, code_sdm);
            cout << "Enter Product Name: ";
            getline(cin, name_sdm);
            cout << "Enter Price: ";
            cin >> price_sdm;
            cout << "Enter Quantity in Stock: ";
            cin >> quantity_sdm;
            cin.ignore();
            cout << "Enter Date Received (DD/MM/YYYY): ";
            getline(cin, dateReceived_sdm);
            cout << "Enter Expiration Date (DD/MM/YYYY): ";
            getline(cin, expiryDate_sdm);

            root_sdm = insert_sdm(root_sdm, code_sdm, name_sdm, price_sdm, quantity_sdm, dateReceived_sdm, expiryDate_sdm);
        }
        else if (choice_sdm == 2) {
            if (root_sdm == nullptr)
                cout << "Inventory is empty!\n";
            else {
                cout << "\n--- Product Inventory (Inorder - Sorted by Name) ---";
                inorder_sdm(root_sdm);
                cout << endl;
            }
        }
        else if (choice_sdm == 3) {
            if (root_sdm == nullptr)
                cout << "Inventory is empty!\n";
            else {
                cout << "\n--- Expired Products (Preorder) ---";
                listExpired_sdm(root_sdm);
                cout << endl;
            }
        }
        else if (choice_sdm == 4) {
            cout << "Exiting Program...\n";
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice_sdm != 4);

    return 0;
}
```

## Output
![alt text](image.png)
Sample output from running the program:

```
========== Product Inventory Management ==========
1. Insert a Product
2. Display All Products (Sorted by Name)
3. List Expired Products (Preorder)
4. Exit
Enter your choice: 1
Enter Product Code: P001
Enter Product Name: Milk
Enter Price: 2.5
Enter Quantity in Stock: 100
Enter Date Received (DD/MM/YYYY): 01/10/2023
Enter Expiration Date (DD/MM/YYYY): 15/10/2023

========== Product Inventory Management ==========
1. Insert a Product
2. Display All Products (Sorted by Name)
3. List Expired Products (Preorder)
4. Exit
Enter your choice: 1
Enter Product Code: P002
Enter Product Name: Bread
Enter Price: 1.2
Enter Quantity in Stock: 50
Enter Date Received (DD/MM/YYYY): 05/10/2023
Enter Expiration Date (DD/MM/YYYY): 10/10/2023

========== Product Inventory Management ==========
1. Insert a Product
2. Display All Products (Sorted by Name)
3. List Expired Products (Preorder)
4. Exit
Enter your choice: 1
Enter Product Code: P003
Enter Product Name: Apples
Enter Price: 3.0
Enter Quantity in Stock: 75
Enter Date Received (DD/MM/YYYY): 03/10/2023
Enter Expiration Date (DD/MM/YYYY): 20/10/2023

========== Product Inventory Management ==========
1. Insert a Product
2. Display All Products (Sorted by Name)
3. List Expired Products (Preorder)
4. Exit
Enter your choice: 2

--- Product Inventory (Inorder - Sorted by Name) ---

Product Code: P003
Product Name: Apples
Price: 3
Quantity: 75
Date Received: 03/10/2023
Expiration Date: 20/10/2023
-----------------------------------
Product Code: P002
Product Name: Bread
Price: 1.2
Quantity: 50
Date Received: 05/10/2023
Expiration Date: 10/10/2023
-----------------------------------
Product Code: P001
Product Name: Milk
Price: 2.5
Quantity: 100
Date Received: 01/10/2023
Expiration Date: 15/10/2023
-----------------------------------

========== Product Inventory Management ==========
1. Insert a Product
2. Display All Products (Sorted by Name)
3. List Expired Products (Preorder)
4. Exit
Enter your choice: 3

--- Expired Products (Preorder) ---

EXPIRED PRODUCT:
Product Code: P002
Product Name: Bread
Price: 1.2
Quantity: 50
Date Received: 05/10/2023
Expiration Date: 10/10/2023
-----------------------------------

EXPIRED PRODUCT:
Product Code: P001
Product Name: Milk
Price: 2.5
Quantity: 100
Date Received: 01/10/2023
Expiration Date: 15/10/2023
-----------------------------------

========== Product Inventory Management ==========
1. Insert a Product
2. Display All Products (Sorted by Name)
3. List Expired Products (Preorder)
4. Exit
Enter your choice: 4
Exiting Program...
```

## Conclusion

This program demonstrates the practical application of Binary Search Trees in managing a product inventory system. By organizing products alphabetically by name, the BST enables efficient insertion and sorted display of inventory items. The preorder traversal for expired products provides a logical way to list items that need attention, prioritizing root-level products first. This implementation showcases how tree data structures can be used for real-world inventory management, ensuring products are easily searchable and sortable while tracking expiration dates for quality control.
