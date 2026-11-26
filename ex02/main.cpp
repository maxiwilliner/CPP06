#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <exception>

Base* generate(void) {
    int r = std::rand() % 3;
    if (r == 0) {
        return new A();
    } else if (r == 1) {
        return new B();
    } else {
        return new C();
    }
}

void identify(Base* p) {
    if (!p) {
        std::cout << "Unknown (NULL pointer)" << std::endl;
        return;
    }
    if (dynamic_cast<A*>(p)) {
        std::cout << "A" << std::endl;
    } else if (dynamic_cast<B*>(p)) {
        std::cout << "B" << std::endl;
    } else if (dynamic_cast<C*>(p)) {
        std::cout << "C" << std::endl;
    } else {
        std::cout << "Unknown" << std::endl;
    }
}

void identify(Base& p) {
    try {
        (void)dynamic_cast<A&>(p);
        std::cout << "A" << std::endl;
        return;
    } catch (const std::exception&) {}

    try {
        (void)dynamic_cast<B&>(p);
        std::cout << "B" << std::endl;
        return;
    } catch (const std::exception&) {}

    try {
        (void)dynamic_cast<C&>(p);
        std::cout << "C" << std::endl;
        return;
    } catch (const std::exception&) {}

    std::cout << "Unknown" << std::endl;
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    std::cout << "============================================" << std::endl;
    std::cout << "     TEST 1: Direct Instances (A, B, C)     " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        A a;
        B b;
        C c;

        std::cout << "Identifying A:" << std::endl;
        std::cout << "  By pointer:   "; identify(&a);
        std::cout << "  By reference: "; identify(a);

        std::cout << "Identifying B:" << std::endl;
        std::cout << "  By pointer:   "; identify(&b);
        std::cout << "  By reference: "; identify(b);

        std::cout << "Identifying C:" << std::endl;
        std::cout << "  By pointer:   "; identify(&c);
        std::cout << "  By reference: "; identify(c);
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "       TEST 2: Randomly Generated Types     " << std::endl;
    std::cout << "============================================" << std::endl;
    for (int i = 1; i <= 6; ++i) {
        Base* instance = generate();
        std::cout << "Random instance #" << i << ":" << std::endl;
        std::cout << "  By pointer:   "; identify(instance);
        std::cout << "  By reference: "; identify(*instance);
        delete instance;
    }

    std::cout << "\n============================================" << std::endl;
    std::cout << "          TEST 3: NULL Pointer Test         " << std::endl;
    std::cout << "============================================" << std::endl;
    {
        Base* nullPtr = NULL;
        std::cout << "Identifying NULL pointer:" << std::endl;
        std::cout << "  By pointer:   "; identify(nullPtr);
    }

    return 0;
}
