#include "property.h"
#include <atomic>

namespace ppm {
Property::ID Property::get_id() const {
    return uid_;
}

Property::ID Property::generate_id() {
    static std::atomic<ID> counter{0};
    return ++counter;
}
}  // namespace ppm