#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include "NumberArray.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::cout << " ----- Test constructors -----\n\n";

    NumberArray<int> intDefault;
    std::cout << "From default constructor: Integer array of size 10\n\n";
    intDefault.print();
    std::cout << "\n\n";

    NumberArray<double> dblDefault;
    std::cout << "From default constructor: Double array of size 10\n\n";
    dblDefault.print();
    std::cout << "\n\n";

    NumberArray<int> intParam(15);
    std::cout << "From constructor with parameters: Integer array of size 15\n\n";
    intParam.print();
    std::cout << "\n\n";

    NumberArray<double> dblParam(15);
    std::cout << "From constructor with parameters: Integer array of size 15\n\n";
    dblParam.print();
    std::cout << "\n\n";

    std::cout << "----- Test mutator -----\n\n";

    // Fill int array
    std::cout << "Integer array filled with numbers:\n\n";
    for (int i = 0; i < intParam.getSize(); ++i) {
        int r = (std::rand() % 90) + 10; // 10..99
        intParam.setNumber(i, r);
    }
    intParam.print();
    std::cout << "\n\n\n";

    // Fill double array
    std::cout << "Double array filled with numbers:\n\n";
    for (int i = 0; i < dblParam.getSize(); ++i) {
        double r = (std::rand() % 1000) / 10.0; // 0.0..99.9
        dblParam.setNumber(i, r);
    }
    dblParam.print();
    std::cout << "\n\n\n";

    std::cout << "Trying to set a number with an out of bounds index (20):\n\n";

    std::cout << "Integer array ...\n\n";
    try {
        intParam.setNumber(20, 123);
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << "\n";
    }
    std::cout << "\n\n";

    std::cout << "Double Array ...\n\n";
    try {
        dblParam.setNumber(20, 12.3);
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << "\n";
    }
    std::cout << "\n\n\n";

    std::cout << "----- Test accessors _____\n\n";

    std::cout << "Access integer item at index 5: " << intParam.getNumber(5) << "\n\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Access double item at index 5: " << dblParam.getNumber(5) << "\n\n\n";

    std::cout << "Trying to access a number with an out of bounds index (20):\n\n";

    std::cout << "Integer array ...\n\n";
    try {
        (void)intParam.getNumber(20);
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << "\n";
    }
    std::cout << "\n\n";

    std::cout << "Double array ...\n\n";
    try {
        (void)dblParam.getNumber(20);
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << "\n";
    }
    std::cout << "\n\n\n";

    // Stats
    std::cout << "The minimum value in the integer array is: " << intParam.getMin() << "\n";
    std::cout << "The maximum value in the integer array is: " << intParam.getMax() << "\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "The average of the values in the integer array is: " << intParam.getAvg() << "\n\n\n";

    std::cout << "The minimum value in the double array is: " << dblParam.getMin() << "\n";
    std::cout << "The maximum value in the double array is: " << dblParam.getMax() << "\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "The average of the values in the double array is: " << dblParam.getAvg() << "\n\n\n";

    std::cout << "----- Print arrays -----\n\n";

    std::cout << "Integer array:\n\n";
    intParam.print();
    std::cout << "\n\n\n";

    std::cout << "Double array:\n\n";
    dblParam.print();
    std::cout << "\n\n\n";

    std::cout << "----- Test destructor -----\n\n";
    std::cout << "Exiting program, destructor will be called to free memory.\n";

    return 0;
}
