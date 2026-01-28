#include "manager.h"

namespace ppm {
size_t PropertyManager::Remove(const std::string& name) {
    ID id = std::hash<std::string>{}(name);
    return RemoveInternal({id});
}

size_t PropertyManager::Remove(ID id) {
    return RemoveInternal({id});
}
size_t PropertyManager::Remove(const std::vector<std::string>& names) {
    std::vector<ID> ids{};
    for (auto& name : names) {
        ids.push_back(std::hash<std::string>{}(name));
    }
    return RemoveInternal(ids);
}

size_t PropertyManager::Remove(const std::vector<ID>& ids) {
    return RemoveInternal(ids);
}

size_t PropertyManager::Size() {
    return storage_.size();
}
}  // namespace ppm