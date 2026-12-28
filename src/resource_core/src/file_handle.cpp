#include "file_handle.hpp"
#include "resource_error.hpp"

#include <utility>

namespace lab4::resource
{

FileHandle::FileHandle(const std::string& path, const std::string& mode) : path_(path)
{

    file_ = std::fopen(path.c_str(), mode.c_str());

    if (file_ == nullptr)
    {
        throw ResourceError("Cannot open file: " + path);
    }
}

FileHandle::~FileHandle()
{
    if (file_ != nullptr)
    {
        std::fclose(file_);
    }
}

FileHandle::FileHandle(FileHandle&& other) noexcept : file_(other.file_), path_(std::move(other.path_))
{

    other.file_ = nullptr;
}

FileHandle& FileHandle::operator=(FileHandle&& other) noexcept
{
    if (this != &other)
    {
        if (file_ != nullptr)
        {
            std::fclose(file_);
        }

        file_ = other.file_;
        path_ = std::move(other.path_);

        other.file_ = nullptr;
    }

    return *this;
}

void FileHandle::close()
{
    if (file_ != nullptr)
    {
        std::FILE* temp = file_;
        file_ = nullptr;

        if (std::fclose(temp) != 0)
        {
            throw ResourceError("Cannot close file: " + path_);
        }
    }
}

void FileHandle::write(const std::string& text)
{
    if (file_ == nullptr)
    {
        throw ResourceError("File is not open");
    }

    if (std::fwrite(text.data(), 1, text.size(), file_) != text.size())
    {
        throw ResourceError("Cannot write to file");
    }
}

std::string FileHandle::read_all()
{
    if (file_ == nullptr)
    {
        throw ResourceError("File is not open");
    }

    std::string result;
    char buffer[4096];

    while (true)
    {
        std::size_t count = std::fread(buffer, 1, sizeof(buffer), file_);
        result.append(buffer, count);

        if (count < sizeof(buffer))
        {
            if (std::ferror(file_))
            {
                throw ResourceError("Cannot read file");
            }

            break;
        }
    }

    return result;
}

bool FileHandle::is_open() const noexcept
{
    return file_ != nullptr;
}

const std::string& FileHandle::path() const noexcept
{
    return path_;
}

} // namespace lab4::resource