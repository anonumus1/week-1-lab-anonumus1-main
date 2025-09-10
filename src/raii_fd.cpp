#include "raii_fd.h"
#include <stdexcept>
#include <utility>

Fd::Fd(const char* path, const char* mode)
: f_(std::fopen(path, mode)) {
    if (!f_) throw std::runtime_error("fopen failed");
}

Fd::~Fd() noexcept {
    if (f_) std::fclose(f_);
}

Fd::Fd(Fd&& other) noexcept : f_(other.f_) {
    other.f_ = nullptr;
}

Fd& Fd::operator=(Fd&& other) noexcept {
    if (this != &other) {
        if (f_) std::fclose(f_);
        f_ = other.f_;
        other.f_ = nullptr;
    }
    return *this;
}

int write_line(Fd& fd, const std::string& line) {
    std::FILE* f = fd.get();
    if (!f) throw std::runtime_error("invalid file handle");
    if (std::fputs(line.c_str(), f) < 0) throw std::runtime_error("write failed");
    if (std::fputc('\n', f) == EOF) throw std::runtime_error("newline write failed");
    if (std::fflush(f) != 0) throw std::runtime_error("flush failed");
    return static_cast<int>(line.size());
}
