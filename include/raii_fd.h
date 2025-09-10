#pragma once
#include <cstdio>
#include <string>

// RAII wrapper around a C FILE* (portable across Windows/Linux/macOS).
// Owns the file handle: opens in ctor, closes in dtor.
// Non-copyable, move-enabled.

class Fd {
public:
    explicit Fd(const char* path, const char* mode);

    ~Fd() noexcept;

    Fd(const Fd&) = delete;
    Fd& operator=(const Fd&) = delete;

    Fd(Fd&& other) noexcept;
    Fd& operator=(Fd&& other) noexcept;

    std::FILE* get() const noexcept { return f_; }

private:
    std::FILE* f_{nullptr};
};


int write_line(Fd& fd, const std::string& line);
