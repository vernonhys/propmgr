
#ifndef PROPMGR_H_
#define PROPMGR_H_

#include <cstddef>
#include <iostream>
#include <map>
#include <type_traits>
#include <utility>
#include "property.h"

namespace ppm {
class PropertyManager {
public:
    using ID = uint64_t;

    template <typename T>
    ID Add(const std::string& name, T&& obj) {
        ID id = std::hash<std::string>{}(name);
        if (storage_.count(id)) {
            std::cout << "Warning: ID Collision or duplicate name for " << name
                      << "\n";
            return id;
        }
        storage_.emplace(id, Property(std::forward<T>(obj)));
        return id;
    }

    template <typename T>
    const T* Get(const std::string& name) const {
        ID id = std::hash<std::string>{}(name);
        return GetInternal<T>(id);
    }

    template <typename T>
    const T* Get(ID id) const {
        return GetInternal<T>(id);
    }

    template <typename T>
    bool Set(const std::string& name, T&& obj) {
        ID id = std::hash<std::string>{}(name);
        return SetInternal(id, std::forward<T>(obj));
    }

    template <typename T>
    bool Set(ID id, T&& obj) {
        return SetInternal(id, std::forward<T>(obj));
    }

    size_t Remove(const std::string& name);
    size_t Remove(const std::vector<std::string>& names);
    size_t Remove(ID id);
    size_t Remove(const std::vector<ID>& ids);
    size_t Size();

private:
    size_t RemoveInternal(const std::vector<ID>& ids) {
        size_t count = 0;
        for (auto id : ids) {
            count += storage_.erase(id);
        }
        return count;
    }

    template <typename T>
    const T* GetInternal(ID id) const {
        auto it = storage_.find(id);
        if (it == storage_.end()) return nullptr;
        return it->second.try_get<T>();
    }

    template <typename T>
    bool SetInternal(ID id, T&& obj) {
        auto it = storage_.find(id);
        if (it == storage_.end()) return false;
        return it->second.try_set<std::decay_t<T>>(std::forward<T>(obj));
    }

private:
    std::map<Property::ID, Property> storage_;
};

}  // namespace ppm

#endif