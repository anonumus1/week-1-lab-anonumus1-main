#include "raii_fd.h"
#include <cassert>
#include <fstream>
#include <string>

int main() {
    const char* path = "test_output.txt";

    {
        Fd fd(path, "a");
        int n1 = write_line(fd, "first");
        assert(n1 == 5);
    }
    {
        Fd fd(path, "a");
        int n2 = write_line(fd, "second");
        assert(n2 == 6);
    }

    std::ifstream in(path, std::ios::binary);
    assert(in.good());
    in.seekg(0, std::ios::end);
    auto size = in.tellg();
    assert(size > 0); 

    return 0;
}
