#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;
struct Item { int id; string name; double price; };

int r(const string &p) {
    int n;
    while (true) {
        cout << p;
        if (cin >> n) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return n; }
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid\n";
    }
}

int main() {
    vector<Item> inv = {{1,"Cheese burger",49.99},{2,"French fries",35.00},{3,"Coke",25.00}};
    int n = (int)inv.size(); vector<int> cart(n, 0);
    cout << fixed << setprecision(2) << "~~ CpE Food App ~~\n";

    for (;;) {
        cout << "\n ~......~\n 1) Food Menu\n 2) Make an Order\n 3) Checkout\n 4) Leave\n ~......~\n";
        int c = r("Option: ");
        if (c == 1) {
            for (auto &it : inv) cout << it.id << ". " << it.name << " ₱" << it.price << '\n';
        } else if (c == 2) {
            int id = r("ID: "); if (id < 1 || id > n) { cout << "--Huh?!--\n"; continue; }
            int q = r("Qty: "); if (q <= 0) { cout << "--Try Again--\n"; continue; }
            cart[id - 1] += q; cout << "Added " << q << " x " << inv[id - 1].name << '\n';
        } else if (c == 3) {
            double total = 0; bool empty = true;
            cout << "\n---Receipt---\n";
            for (int i = 0; i < n; ++i) if (cart[i]) {
                empty = false;
                double sub = cart[i] * inv[i].price;
                cout << inv[i].name << " x" << cart[i] << " = ₱" << sub << '\n';
                total += sub;
            }
            if (empty) { cout << "Cart empty\n"; continue; }
            cout << "Total: ₱" << total << '\n';
            if (r("Confirm? 1=yes 0=no: ") == 1) { fill(cart.begin(), cart.end(), 0); cout << "!! Thank you !!\n"; }
            else cout << "Canceled\n";
        } else if (c == 4) break;
        else cout << "Invalid\n";
    }
    cout << "Goodbye!!\n";
    return 0;
}