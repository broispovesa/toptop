#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    string line;
    ifstream cputakts("/proc/stat");
    if (cputakts.is_open() && getline(cputakts, line)){
        cout << line;
    }
    else{
        cout << "Не удалось прочитать данные из /proc/stat." << endl;
    }
}
