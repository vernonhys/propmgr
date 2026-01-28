
#ifndef PROPERTY_H_
#define PROPERTY_H_

#include <memory>

namespace ppm {
class Property {
public:
    using ID = uint64_t;
    template <typename T>
    Property(T x)
        : self_(std::make_shared<Model<T>>(std::move(x))),
          uid_(generate_id()) {}

    template <typename T>
    const T* try_get() const {
        auto model = dynamic_cast<Model<T>*>(self_.get());
        if (model) {
            return &model->data_;
        }
        return nullptr;
    }

    template <typename T>
    bool try_set(const T& x) {
        auto model = dynamic_cast<Model<T>*>(self_.get());
        if (model) {
            model->data_ = x;
            return true;
        }
        return false;
    }

    template <typename T>
    bool try_set(T&& x) {
        auto model = dynamic_cast<Model<T>*>(self_.get());
        if (model) {
            model->data_ = std::move(x);
            return true;
        }
        return false;
    }

    ID get_id() const;
    static ID generate_id();

private:
    struct Concept {
        virtual ~Concept() = default;
    };

    template <typename T>
    struct Model : Concept {
        Model(T x) : data_(std::move(x)) {}
        T data_;
    };

private:
    ID uid_;
    std::shared_ptr<Concept> self_;
};

}  // namespace ppm

#endif