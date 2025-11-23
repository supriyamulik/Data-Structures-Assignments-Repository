/*
Write a program to implement deletion operations in the product inventory system using a search tree.
 Each product must store the following information:
●	Unique Product Code
●	Product Name
●	Price
●	Quantity in Stock
●	Date Received
●	Expiration Date
Implement the following operations:
1.	Delete a product using its unique product code.

2.	Delete all expired products based on the current date.
*/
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

// ------------------ Insert Product (Organized by Product Code) ------------------
Product_sdm* insert_sdm(Product_sdm* root_sdm, string code_sdm, string name_sdm, float price_sdm, int qty_sdm,
                string received_sdm, string expiry_sdm) {
    if (root_sdm == nullptr)
        return createNode_sdm(code_sdm, name_sdm, price_sdm, qty_sdm, received_sdm, expiry_sdm);

    if (code_sdm < root_sdm->code_sdm)
        root_sdm->left_sdm = insert_sdm(root_sdm->left_sdm, code_sdm, name_sdm, price_sdm, qty_sdm, received_sdm, expiry_sdm);
    else if (code_sdm > root_sdm->code_sdm)
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm, code_sdm, name_sdm, price_sdm, qty_sdm, received_sdm, expiry_sdm);
    else
        cout << "Duplicate Product Code not allowed!\n";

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

// ------------------ Date Handling ------------------
tm parseDate_sdm(const string &dateStr_sdm) {
    tm date_sdm = {};
    sscanf(dateStr_sdm.c_str(), "%d/%d/%d", &date_sdm.tm_mday, &date_sdm.tm_mon, &date_sdm.tm_year);
    date_sdm.tm_mon -= 1;
    date_sdm.tm_year -= 1900;
    return date_sdm;
}

bool isExpired_sdm(const string &expiryDate_sdm) {
    time_t now_sdm = time(0);
    tm *today_sdm = localtime(&now_sdm);
    tm exp_sdm = parseDate_sdm(expiryDate_sdm);
    time_t expTime_sdm = mktime(&exp_sdm);
    return difftime(now_sdm, expTime_sdm) > 0;
}

// ------------------ Find Minimum Node ------------------
Product_sdm* findMin_sdm(Product_sdm* root_sdm) {
    while (root_sdm && root_sdm->left_sdm != nullptr)
        root_sdm = root_sdm->left_sdm;
    return root_sdm;
}

// ------------------ Delete a Product by Code ------------------
Product_sdm* deleteByCode_sdm(Product_sdm* root_sdm, string code_sdm) {
    if (root_sdm == nullptr) {
        cout << "Product not found!\n";
        return root_sdm;
    }

    if (code_sdm < root_sdm->code_sdm)
        root_sdm->left_sdm = deleteByCode_sdm(root_sdm->left_sdm, code_sdm);
    else if (code_sdm > root_sdm->code_sdm)
        root_sdm->right_sdm = deleteByCode_sdm(root_sdm->right_sdm, code_sdm);
    else {
        // Found the node
        if (root_sdm->left_sdm == nullptr && root_sdm->right_sdm == nullptr) {
            delete root_sdm;
            root_sdm = nullptr;
        }
        else if (root_sdm->left_sdm == nullptr) {
            Product_sdm* temp_sdm = root_sdm;
            root_sdm = root_sdm->right_sdm;
            delete temp_sdm;
        }
        else if (root_sdm->right_sdm == nullptr) {
            Product_sdm* temp_sdm = root_sdm;
            root_sdm = root_sdm->left_sdm;
            delete temp_sdm;
        }
        else {
            Product_sdm* temp_sdm = findMin_sdm(root_sdm->right_sdm);
            root_sdm->code_sdm = temp_sdm->code_sdm;
            root_sdm->name_sdm = temp_sdm->name_sdm;
            root_sdm->price_sdm = temp_sdm->price_sdm;
            root_sdm->quantity_sdm = temp_sdm->quantity_sdm;
            root_sdm->dateReceived_sdm = temp_sdm->dateReceived_sdm;
            root_sdm->expiryDate_sdm = temp_sdm->expiryDate_sdm;
            root_sdm->right_sdm = deleteByCode_sdm(root_sdm->right_sdm, temp_sdm->code_sdm);
        }
        cout << "✅ Product deleted successfully.\n";
    }

    return root_sdm;
}

// ------------------ Delete All Expired Products ------------------
Product_sdm* deleteExpired_sdm(Product_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return nullptr;

    root_sdm->left_sdm = deleteExpired_sdm(root_sdm->left_sdm);
    root_sdm->right_sdm = deleteExpired_sdm(root_sdm->right_sdm);

    if (isExpired_sdm(root_sdm->expiryDate_sdm)) {
        cout << "Deleting expired product: " << root_sdm->name_sdm << " (" << root_sdm->code_sdm << ")\n";
        root_sdm = deleteByCode_sdm(root_sdm, root_sdm->code_sdm);
    }

    return root_sdm;
}

// ------------------ Main Function ------------------
int main() {
    Product_sdm* root_sdm = nullptr;
    int choice_sdm;

    do {
        cout << "\n========== Product Inventory Management ==========\n";
        cout << "1. Insert a Product\n";
        cout << "2. Display All Products (Sorted by Code)\n";
        cout << "3. Delete a Product by Code\n";
        cout << "4. Delete All Expired Products\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;
        cin.ignore();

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
                cout << "\n--- Product Inventory (Inorder - Sorted by Code) ---";
                inorder_sdm(root_sdm);
                cout << endl;
            }
        }
        else if (choice_sdm == 3) {
            string code_sdm;
            cout << "Enter Product Code to delete: ";
            getline(cin, code_sdm);
            root_sdm = deleteByCode_sdm(root_sdm, code_sdm);
        }
        else if (choice_sdm == 4) {
            if (root_sdm == nullptr)
                cout << "Inventory is empty!\n";
            else
                root_sdm = deleteExpired_sdm(root_sdm);
        }
        else if (choice_sdm == 5) {
            cout << "Exiting Program...\n";
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice_sdm != 5);

    return 0;
}
