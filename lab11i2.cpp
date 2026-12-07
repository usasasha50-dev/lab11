#include <iostream>
#include <list>
#include <string>
#include <iomanip>
using namespace std;

struct Order {
    int table;      
    string dish;     
    int portions;     
    double sum;       
};

int len(const string& s) {
    int n = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) n++;
    return n;
}

void pad(const string& s, int w) {
    int spaces = w - len(s);
    if (spaces < 0) spaces = 0;
    cout << s << string(spaces, ' ');
}

void print(const list<Order>& orders, const string& title) {
    cout << "\n" << title << "\n";
    pad("Столик", 8);
    pad("Страва", 14);
    pad("Порції", 9);
    pad("Сума", 10);
    cout << endl << string(41, '-') << endl;
    for (const Order& o : orders) {
        pad(to_string(o.table), 8);
        pad(o.dish, 14);
        pad(to_string(o.portions), 9);
        pad(to_string((int)o.sum), 10);
        cout << endl;
    }
}

int main() {
    list<Order> orders = {
        {1, "Борщ",   2, 180},
        {3, "Стейк",  1, 650},
        {2, "Піца",   3, 540},
        {3, "Салат",  2, 220},
        {5, "Суші",   4, 780},
        {2, "Кава",   2, 120}
    };
    print(orders, "Початковий список:");

    orders.push_front({7, "Десерт", 1, 95});
    orders.push_back({4, "Паста", 2, 430});
    print(orders, "Після додавання:");

    cout << "\nЗамовлення із сумою > 500 грн:\n";
    for (const Order& o : orders) {
        if (o.sum > 500)
            cout << "Столик " << o.table << ": " << o.dish
                 << " - " << o.sum << " грн\n";
    }

    int t;
    cout << "\nВведіть номер столика, замовлення якого видалити: ";
    cin >> t;
    orders.remove_if([t](const Order& o) { return o.table == t; });
    print(orders, "Після видалення:");

    orders.sort([](const Order& a, const Order& b) { return a.sum > b.sum; });
    print(orders, "Після сортування за сумою (спадання):");

    return 0;
}