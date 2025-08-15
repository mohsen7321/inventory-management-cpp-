#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

struct Product {
    int id;
    string name;
    double price;
    int quantity;
};

vector<Product> loadProducts(const string& filename) {
    vector<Product> products;
    ifstream file(filename);
    if (!file) return products;
    Product p;
    while (file >> p.id) {
        file.ignore();
        getline(file, p.name, ',');
        file >> p.price;
        file.ignore();
        file >> p.quantity;
        products.push_back(p);
    }
    return products;
}

void saveProducts(const string& filename, const vector<Product>& products) {
    ofstream file(filename);
    for (const auto& p : products) {
        file << p.id << "," << p.name << "," << p.price << "," << p.quantity << "\n";
    }
}

void displayProducts(const vector<Product>& products) {
    cout << "\n===== Inventory =====\n";
    for (const auto& p : products) {
        cout << "ID: " << p.id << " | Name: " << p.name
            << " | Price: " << p.price << " | Quantity: " << p.quantity << "\n";
    }
}

void addProduct(vector<Product>& products) {
    Product p;
    cout << "Enter Product ID: ";
    cin >> p.id;
    cin.ignore();
    cout << "Enter Product Name: ";
    getline(cin, p.name);
    cout << "Enter Price: ";
    cin >> p.price;
    cout << "Enter Quantity: ";
    cin >> p.quantity;
    products.push_back(p);
}

void deleteProduct(vector<Product>& products, int id) {
    products.erase(remove_if(products.begin(), products.end(),
        [id](const Product& p) { return p.id == id; }),
        products.end());
}

void updateProduct(vector<Product>& products, int id) {
    for (auto& p : products) {
        if (p.id == id) {
            cout << "Enter new name: ";
            cin.ignore();
            getline(cin, p.name);
            cout << "Enter new price: ";
            cin >> p.price;
            cout << "Enter new quantity: ";
            cin >> p.quantity;
            return;
        }
    }
    cout << "Product not found!\n";
}

int binarySearch(vector<Product>& products, int id) {
    int left = 0, right = products.size() - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (products[mid].id == id) return mid;
        else if (products[mid].id < id) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

bool sortByPrice(const Product& a, const Product& b) {
    return a.price < b.price;
}

bool sortByQuantity(const Product& a, const Product& b) {
    return a.quantity < b.quantity;
}

int main() {
    string filename = "products.csv";
    vector<Product> products = loadProducts(filename);
    int choice;
    do {
        cout << "\n===== Inventory Menu =====\n";
        cout << "1. Display Products\n";
        cout << "2. Add Product\n";
        cout << "3. Delete Product\n";
        cout << "4. Update Product\n";
        cout << "5. Search Product (Binary Search)\n";
        cout << "6. Sort by Price\n";
        cout << "7. Sort by Quantity\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            displayProducts(products);
            break;
        case 2:
            addProduct(products);
            saveProducts(filename, products);
            break;
        case 3: {
            int id;
            cout << "Enter Product ID to delete: ";
            cin >> id;
            deleteProduct(products, id);
            saveProducts(filename, products);
            break;
        }
        case 4: {
            int id;
            cout << "Enter Product ID to update: ";
            cin >> id;
            updateProduct(products, id);
            saveProducts(filename, products);
            break;
        }
        case 5: {
            int id;
            cout << "Enter Product ID to search: ";
            cin >> id;
            sort(products.begin(), products.end(), [](auto& a, auto& b) { return a.id < b.id; });
            int index = binarySearch(products, id);
            if (index != -1)
                cout << "Found: " << products[index].name << " | Price: " << products[index].price
                << " | Quantity: " << products[index].quantity << "\n";
            else
                cout << "Product not found!\n";
            break;
        }
        case 6:
            sort(products.begin(), products.end(), sortByPrice);
            cout << "Sorted by Price.\n";
            saveProducts(filename, products);
            break;
        case 7:
            sort(products.begin(), products.end(), sortByQuantity);
            cout << "Sorted by Quantity.\n";
            saveProducts(filename, products);
            break;
        }
    } while (choice != 0);
    return 0;
}
