#include <iostream>
#include <list>
#include <iterator>     
using namespace std;

int main() {
    int n;
    do {
        cout << "Введіть кількість елементів N (N > 0): ";
        cin >> n;
        if (cin.fail()) {   
            cin.clear();
            cin.ignore(10000, '\n');
            n = 0;
        }
        if (n <= 0) cout << "N має бути додатним числом!\n";
    } while (n <= 0);

    list<char> lst;
    cout << "Введіть " << n << " символів (через пробіл або Enter):\n";
    for (int i = 0; i < n; i++) {
        char c;
        cin >> c;
        lst.push_back(c);
    }

    cout << "\nПочатковий список: ";
    for (char c : lst) cout << c << ' ';
    cout << endl;

    int removed = 0;
    for (auto it = lst.begin(); it != lst.end(); ++it) {
        if (*it == '^' && it != lst.begin()) {
            lst.erase(prev(it));   // ви
            removed++;
        }
    }

    if (removed == 0)
        cout << "Символів ^ з попереднім елементом немає, список без змін.\n";
    else
        cout << "Видалено елементів: " << removed << endl;

    int stars = 0;
    cout << "Результуючий список: ";
    for (char c : lst) {
        cout << c << ' ';
        if (c == '*') stars++;
    }
    cout << "\nКількість символів *: " << stars << endl;

    return 0;
}