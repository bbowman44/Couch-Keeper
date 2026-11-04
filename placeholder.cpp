#include <iostream>
#include <string>

int main() {
    std::string input;
    std::cout << "Please enter your name:\n";
    std::cin >> input;
    std::cout << "Hello " << input << std::endl;
    std::cin >> input; // invoking cin again just to hold the terminal open, I could use sleep but im too lazy and this is just for testing currently to make sure the build works.
    return 0;
    //messy but it's a good test to see if C++ is working in this context and buildsd
}