#include "resource_manager.hpp"

namespace lab4::resource
{

std::shared_ptr<FileHandle> ResourceManager::get(const std::string& path)
{
    auto it = cache_.find(path);

    if (it != cache_.end())
    {
        auto file = it->second.lock();

        if (file != nullptr && file->is_open())
        {
            return file;
        }
    }

    auto file = std::make_shared<FileHandle>(path, "r");
    cache_[path] = file;

    return file;
}

std::size_t ResourceManager::open_count() const
{
    std::size_t count = 0;

    for (const auto& item : cache_)
    {
        if (!item.second.expired())
        {
            ++count;
        }
    }

    return count;
}

} // namespace lab4::resource