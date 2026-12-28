#pragma once

#include <cstdio>
#include <string>

namespace lab4::resource
{

class FileHandle
{
  public:
    FileHandle() = default;
    FileHandle(const std::string& path, const std::string& mode);

    ~FileHandle();

    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;

    FileHandle(FileHandle&& other) noexcept;
    FileHandle& operator=(FileHandle&& other) noexcept;

    void close();
    void write(const std::string& text);
    std::string read_all();

    bool is_open() const noexcept;
    const std::string& path() const noexcept;

  private:
    std::FILE* file_ = nullptr;
    std::string path_;
};

} // namespace lab4::resource