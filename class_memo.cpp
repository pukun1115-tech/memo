#include <iostream>
#include <string>
#include <utility>

class Dog {
private:
    std::string name = "undefined";
    int age = 0;
public:
    Dog(std::string n, int a) : name(std::move(n)), age(a) {
        //
    }

    void bark() const {
        std::cout << "aaaa (" << name << ' ' << age << ")\n";
    }
};

int main() {
    Dog pochi("pochi", 0);
    pochi.bark();
    return 0;
}
