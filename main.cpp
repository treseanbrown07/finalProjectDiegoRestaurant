// FinalPresentationCOSC-2436.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
//Diego's Restaurant Program ~ edited by TreSean Brown
/* I added an extra function that can add a discount to your total price
 * just type in a promo code (found in promo.txt), and a discount is applied
 */
#include <iostream>
#include <vector>
#include <map>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// ============ Menu items ============
class MenuItem
{
public:
    int id;
    string name;
    double price;

    MenuItem()
    {
        id = 0;
        name = "";
        price = 0.0;
    }

    MenuItem(int id, string name, double price)
        :id(id), name(name), price(price)
    {}
};

// ============ Menu ============
class Menu
{
private:
    map<int, MenuItem> items;

public:
    void addItem(int id, string name, double price)
    {
        items[id] = MenuItem(id, name, price);
    }

    void removeItem(int id)
    {
        if (items.erase(id))
        {
            cout << "Item removed.\n";
        }
        else
        {
            cout << "Item not found.\n";
        }
    }

    void updatePrice(int id, double newPrice)
    {
        if (items.count(id))
        {
            items[id].price = newPrice;
            cout << "Price Updated\n";
        }
        else
        {
            cout << "Item not found.\n";
        }
    }

    void displayMenu()
    {
        cout << "======= Menu =======\n";
        cout << left << setw(5) << "ID" << setw(23) << "Item" << "Price\n";
        for (auto& pair : items)
        {
            cout << setw(5) << pair.second.id
                << setw(23) << pair.second.name
                << "$" << pair.second.price << "\n";
        }
    }

    bool exists(int id)
    {
        return items.count(id);
    }

    MenuItem getItem(int id)
    {
        return items[id];
    }

    //Save a file
    void saveToFile(string fileName)
    {
        ofstream file(fileName);
        for (auto& pair : items)
        {
            file << pair.second.id << ","
                << pair.second.name << ","
                << pair.second.price << "\n";
        }
        file.close();
    }

    //Load a file
    void loadFromFile(string fileName)
    {
        ifstream file(fileName);
        if (!file)
        {
            cout << "FNFE";
            return;
        }

        items.clear();
        int id;
        string name;
        double price;
        char comma;

        while (file >> id >> comma)
        {
            getline(file, name, ',');
            file >> price;
            file.ignore();
            addItem(id, name, price);
        }

        file.close();
    }
};

//promo class I added
class PromoManager
{
private:
    map<string, double> percentPromos;
    bool bogoEnabled = false; //manages buy one get one
public:
    //reads the discount couds from promo.txt
    void loadFromFile(string fileName)
    {
        ifstream file(fileName);
        if (!file)
        {
            ofstream out(fileName);
            out << "10%OFF\n";
            out << "20%OFF\n";
            out << "BOGO\n";
            out << "HALFOFF\n";
            out.close();
        }

        percentPromos.clear();
        bogoEnabled = false;

        ifstream in(fileName);
        string code;

        while (getline(in, code))
        {
            if (!code.empty() && code.back() == '\r')
            {
                code.pop_back();
            }
            if (code.empty())
            {
                continue;
            }

            if (code == "10%OFF")
            {
                percentPromos[code] = 0.10;
            }
            else if (code == "20%OFF")
            {
                percentPromos[code] = 0.20;
            }
            else if (code == "HALFOFF")
            {
                percentPromos[code] = 0.50;
            }
            else if (code == "BOGO")
            {
                bogoEnabled = true;
            }
        }
        in.close();
    }

    //checks for promo code and applies BOGO or discount
    bool applyPromo(const string& code, double& outRate, bool& isBogo) const
    {
        outRate = 0.0;
        isBogo = false;

        if (code == "BOGO" && bogoEnabled)
        {
            isBogo = true;
            return true;
        }

        auto it = percentPromos.find(code);
        if (it != percentPromos.end())
        {
            outRate = it->second;
            return true;
        }

        return false;
    }
};

// ============ Order ============
class Order
{
private:
    map<int, int> itemQuantities;
    vector<MenuItem> items;
    //added
    double discountRate = 0.0;
    bool bogoActive = false;
    string appliedCode = "";

public:
    void addItem(MenuItem item)
    {
        itemQuantities[item.id]++;
        items.push_back(item);
    }

    //added for setting discount
    void setDiscount(const string& code, double rate, bool isBogo)
    {
        appliedCode = code;
        discountRate = rate;
        bogoActive = isBogo;
    }

    double getSubtotal() const
    {
        double subtotal = 0.0;
        for (const auto& item : items)
        {
            subtotal += item.price;
        }
        return subtotal;
    }

    //does the math for the discount
    double getDiscountAmount() const
    {
        if (bogoActive)
        {
            // For each item type, every 2nd item (count / 2) is free
            map<int, MenuItem> sampleItem;
            for (const auto& item : items)
            {
                sampleItem[item.id] = item;
            }

            double bogoSavings = 0.0;
            for (const auto& pair : itemQuantities)
            {
                int count = pair.second;
                int freeItems = count / 2;
                bogoSavings += freeItems * sampleItem[pair.first].price;
            }
            return bogoSavings;
        }

        return getSubtotal() * discountRate;
    }

    double calculateTotal() const
    {
        double discountedSubtotal = getSubtotal() - getDiscountAmount();
        double tax = discountedSubtotal * 0.0825;
        return discountedSubtotal + tax;
    }

    void displayOrder()
    {
        cout << "\n======= Order =======\n";
        for (const auto& pair : itemQuantities)
        {
            int id = pair.first;
            int count = pair.second;
            for (const auto& item : items)
            {
                if (item.id == id)
                {
                    cout << item.name << " x" << count
                        << " - $" << item.price * count << "\n";
                    break;
                }
            }
        }

        double subtotal = getSubtotal();
        double discount = getDiscountAmount();
        double discountedSubtotal = subtotal - discount;
        double tax = discountedSubtotal * 0.0825;
        double total = discountedSubtotal + tax;

        cout << "\n";
        cout << fixed << setprecision(2);
        cout << "Subtotal: $" << subtotal << "\n";
        if (!appliedCode.empty())
        {
            cout << "Discount (" << appliedCode << "): -$" << discount << "\n";
        }
        cout << "Tax: $" << tax << "\n";
        cout << "Total: $" << total << "\n";
    }

    void saveOrder(string fileName)
    {
        ofstream file(fileName, ios::app);
        file << calculateTotal() << "\n";
        file.close();
    }

    void clear()
    {
        items.clear();
        itemQuantities.clear();
        discountRate = 0.0;
        bogoActive = false;
        appliedCode = "";
    }
};

// ============ Sales ============
class Sales
{
public:
    static double getTotalSales(string fileName)
    {
        ifstream file(fileName);
        double total = 0;
        double value;

        while (file >> value)
        {
            total += value;
        }

        file.close();
        return total;
    }
};

// ============ Input Validation ============
int getIntInput()
{
    int x;
    while (!(cin >> x))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid input. Try again: ";
    }
    return x;
}

double getDoubleInput()
{
    double x;
    while (!(cin >> x))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid input. Try again: ";
    }
    return x;
}

// ============ Admin Menu ============
void adminMenu(Menu& menu)
{
    int choice;

    do
    {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add Item\n";
        cout << "2. Remove Item\n";
        cout << "3. Update Price\n";
        cout << "4. View Menu\n";
        cout << "5. Save Menu\n";
        cout << "0. Back\n";
        cout << "Choice: ";

        choice = getIntInput();

        cout << "\n";

        if (choice == 1)
        {
            int id;
            string name;
            double price;

            cout << "Enter ID: ";
            id = getIntInput();
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter price: ";
            price = getDoubleInput();

            menu.addItem(id, name, price);
        }
        else if (choice == 2)
        {
            int id;
            cout << "Enter ID: ";
            id = getIntInput();
            menu.removeItem(id);
        }
        else if (choice == 3)
        {
            int id;
            double price;
            cout << "Enter ID: ";
            id = getIntInput();
            cout << "New price: $";
            price = getDoubleInput();
            menu.updatePrice(id, price);
        }
        else if (choice == 4)
        {
            menu.displayMenu();
        }
        else if (choice == 5)
        {
            menu.saveToFile("Menu.txt");
            cout << "Menu saved.\n";
        }
    } while (choice != 0);
}

int main()
{
    Menu menu;
    Order order;
    PromoManager promos;

    menu.loadFromFile("Menu.txt");
    promos.loadFromFile("promo.txt");

    // default menu if file empty
    if (!menu.exists(1))
    {
        menu.addItem(1, "Burger", 5.99);
        menu.addItem(2, "Pizza", 8.99);
        menu.addItem(3, "Fries", 2.99);
        menu.addItem(4, "Drink", 1.99);
    }

    int choice;

    do
    {
        cout << "\n====== RESTAURANT SYSTEM ======\n";
        cout << "1. View Menu\n";
        cout << "2. Add Item to Order\n";
        cout << "3. View Order\n";
        cout << "4. Apply Promo Code\n";
        cout << "5. Checkout\n";
        cout << "6. Admin Mode\n";
        cout << "7. View Total Sales\n";
        cout << "0. Exit\n";
        cout << "Choice: ";

        choice = getIntInput();

        cout << "\n";

        if (choice == 1)
        {
            menu.displayMenu();
        }
        else if (choice == 2)
        {
            int id;
            cout << "Enter item id: ";
            id = getIntInput();

            if (menu.exists(id))
            {
                order.addItem(menu.getItem(id));
                cout << "Added to order!\n";
            }
            else
            {
                cout << "Invalid ID.\n";
            }
        }
        else if (choice == 3)
        {
            order.displayOrder();
        }

        //new choice 4 to put discount in affect
        else if (choice == 4)
        {
            string code;
            double rate = 0.0;
            bool isBogo = false;
            cout << "Enter promo code: ";
            cin >> code;

            if (promos.applyPromo(code, rate, isBogo))
            {
                order.setDiscount(code, rate, isBogo);
                if (isBogo)
                {
                    cout << "BOGO applied! Every 2nd of the same item is free.\n";
                }
                else
                {
                    cout << "Promo applied! (" << fixed << setprecision(0)
                        << (rate * 100.0) << "% off)\n";
                }
            }
            else
            {
                cout << "Invalid or expired promo code.\n";
            }
        }
        else if (choice == 5)
        {
            order.displayOrder();
            order.saveOrder("sales.txt");
            order.clear();
            cout << "Order complete.\n";
        }
        else if (choice == 6)
        {
            string pass;
            cout << "Enter admin password: ";
            cin >> pass;

            if (pass == "admin123")
            {
                adminMenu(menu);
            }
            else
            {
                cout << "Wrong password.\n";
            }
        }
        else if (choice == 7)
        {
            double total = Sales::getTotalSales("sales.txt");
            cout << "Total Sales: $" << total << "\n";
        }
        else if (choice != 0)
        {
            cout << "Invalid menu option. Please choose 0-7.\n";
        }

    } while (choice != 0);

    menu.saveToFile("menu.txt");

    cout << "Goodbye! See you soon!\n";

    return 0;
}