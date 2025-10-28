#include "App.h"
#include <iostream>

int main() {
    try {
        App app;
        return app.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        std::cin.get(); // Wait for user input before closing
        return 1;
    }
    catch (...) {
        std::cerr << "Unknown error occurred!" << std::endl;
        std::cin.get(); // Wait for user input before closing
        return 1;
    }
}
