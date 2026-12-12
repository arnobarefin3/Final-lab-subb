#include <iostream>

using namespace std;

template <typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

int main() {
    int x = 10, y = 25;
    cout << "int before:    x = " << x << ", y = " << y << "\n";
    swapValues(x, y);
    cout << "int after:     x = " << x << ", y = " << y << "\n\n";

    double d1 = 3.14, d2 = 9.81;
    cout << "double before: d1 = " << d1 << ", d2 = " << d2 << "\n";
    swapValues(d1, d2);
    cout << "double after:  d1 = " << d1 << ", d2 = " << d2 << "\n\n";

    char c1 = 'A', c2 = 'Z';
    cout << "char before:   c1 = " << c1 << ", c2 = " << c2 << "\n";
    swapValues(c1, c2);
    cout << "char after:    c1 = " << c1 << ", c2 = " << c2 << "\n";

    return 0;
}