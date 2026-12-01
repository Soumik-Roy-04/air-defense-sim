#include <iostream>
#include "Vec3.h"

int main() {
    Vec3 a{1, 2, 3};
    Vec3 b{4, 5, 6};
    std::cout << "a + b = " << (a + b) << std::endl;
    std::cout << "a - b = " << (a - b) << std::endl;
    std::cout << "2 * a = " << (2.0 * a) << std::endl;
    std::cout << "dot    = " << a.dot(b) << std::endl;
    std::cout << "cross  = " << a.cross(b) << std::endl;
    std::cout << "|a|    = " << a.length() << std::endl;
    std::cout << "unit a = " << a.normalized() << std::endl;
    return 0;
}