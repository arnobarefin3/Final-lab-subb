#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T, size_t N>
T secondLargest(const T (&arr)[N]) {
    if (N < 2) {
        throw invalid_argument("Array must have at least two elements.");
    }

    T largest = arr[0];
    bool foundSecond = false;
    T second = arr[0];

    for (size_t i = 1; i < N; ++i) {
        if (arr[i] > largest) {
            second = largest;
            largest = arr[i];
            foundSecond = true;
        } else if (arr[i] < largest) {
            if (!foundSecond || arr[i] > second) {
                second = arr[i];
                foundSecond = true;
            }
        }
    }

    if (!foundSecond) {
        throw runtime_error("No distinct second-largest element exists.");
    }

    return second;
}

int main() {
    int intArr[] = {45, 92, 92, 67, 81, 34};
    double doubleArr[] = {12.5, 48.9, 33.2, 48.9, 41.7};

    cout << "Second largest (int):    " << secondLargest(intArr) << "\n";
    cout << "Second largest (double): " << secondLargest(doubleArr) << "\n";

    return 0;
}