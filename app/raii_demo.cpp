#include <iostream>
#include "raii_fd.h"

int main() {
    try {
        Fd fd("demo_log.txt", "a"); 
        write_line(fd, "Hello from RAII demo");
        std::cout << "Wrote a line to demo_log.txt\n";
    } catch (const std::exception& e) {
        std::cerr << "RAII demo error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
