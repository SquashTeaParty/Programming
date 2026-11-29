#include <iostream>
#include <string>
#include "vector/vector.hpp"
#include "log/log.hpp"

using namespace std;

// Test template is a nice thing
    template <typename T>
    void testVector(const string& title) 
    {
        cout << "=== " << title << " ===\n";
        Vector<T> v1(2), v2(2);

        cin >> v1;
        cin >> v2;

        cout << "\tv1 = " << v1 << "\n";
        cout << "\tv2 = " << v2 << "\n";
        cout << "\tv1 + v2 = " << (v1 + v2) << "\n";
        cout << "\tv1 - v2 = " << (v1 - v2) << "\n";
        cout << "\tv1 * v2 = " << (v1 * v2) << "\n\n";
    }


int main()
{
    log("Info", "Start");

    testVector<int>("INT");
    testVector<double>("DOUBLE");
    testVector<char>("CHAR");       // not sure about this one
    testVector<string>("STRING");

    log("Info", "End");
    return 0;
}
