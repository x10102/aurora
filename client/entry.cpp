#include <iostream>
#include "../common/banner.hpp"


int main(int argc, char** argv) {
    using std::cout, std::cin, std::endl, std::string;

    cout << BANNER << endl << endl;
    cout << "Enter server address: ";
    string addr;
    cin >> addr;
    return 0;
}