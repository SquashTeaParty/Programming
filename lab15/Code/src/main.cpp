#include "log/log.hpp"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool LoadNums(vector <int>& v) {
    ifstream file("numbers.txt");
        if(!file.is_open()) {
            return false;
        }

        int num;
        while(file >> num) {
            v.push_back(num);
        }
    
    file.close();

    return true;
}

// Flex
ostream& operator<<(ostream& out, const vector <int>& v) {
    bool first = true;
    out << "[";
    for(int num : v) {
        if(!first) 
            cout << " ";    else first = false;
        out << num;
    }
    out << "]";
    return out;
}


void Task1(const vector <int>& v) {
    log("INFO", "start");

    int n;
    while(true) {
        cout << "Enter your number of choice: ";
        if(cin >> n) break;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int cnt = count(v.begin(), v.end(), n);

    cout << cnt <<" indexes of " << n << ": ";

    auto it = v.begin();
    for(int i=0; i < cnt; i++) {
        it = find(it, v.end(), n);
        cout << it-v.begin() << " ";
        it++;
    }
    cout << "\n";
    log("INFO", "end");
}

void Task2(const vector <int>& v) {
    log("INFO", "start");

    auto isEven = [](int n) { return n%2 == 0; };

    int cntE = count_if(v.begin(), v.end(), isEven);
    int cntO = v.size() - cntE;
    bool evensPrevail = cntE > cntO;
    int result = 0;

    cout << cntE <<" indexes of even nums: ";

    auto it = v.begin();
    for(int i=0; i < cntE; i++) {
        it = find_if(it, v.end(), isEven); // would've been better without it but oh well
        if(evensPrevail)
            result += *it;
        cout << it-v.begin() << "(" << *it << ") ";
        it++;
    }

    cout << "\nSince evens"; 
    if(!evensPrevail) {
        for(int n : v) {
            result += n;
        }
        cout << " do not";
    }
    cout << " prevail, result is: " << result << "\n";

    log("INFO", "end");
}

void Task3(vector <int> v) {
    log("INFO", "start");

    cout <<"Initial vector:\t"  << v << "\n";
    sort(v.begin(), v.end());
    cout <<"Sorted vector:\t"   << v << "\n";

    log("INFO", "end");
}

void Task4(vector <int> v) {
    log("INFO", "start");

    swap(v.front(), v.back());
    cout <<"Swaped vector:\t"   << v << "\n";

    log("INFO", "end");
}


int main()
{
    log("INFO", "start");

    vector <int> vec;
    if(!LoadNums(vec)) {
        log("ERROR", "File isn't open"); 
        return -1;
    }
    if(vec.empty()) {
        log("ERROR", "File has no digits"); 
        return -1;
    }

    Task1(vec); cout << "\n";   //count, find
    Task2(vec); cout << "\n";   //count_if, find)if
    Task3(vec); cout << "\n";   //sort
    Task4(vec); cout << "\n";   //swap
    
    log("INFO", "end");
    return 0;
}
