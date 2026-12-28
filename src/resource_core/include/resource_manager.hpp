#pragma once

#include "file_handle.hpp"

#include <map>
#include <memory>
#include <string>

namespace lab4::resource
{

class ResourceManager
{
  public:
    std::shared_ptr<FileHandle> get(const std::string& path);
    std::size_t open_count() const;

  private:
    std::map<std::string, std::weak_ptr<FileHandle>> cache_;
};

} // namespace lab4::resource