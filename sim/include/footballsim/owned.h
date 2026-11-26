#pragma once

#include <cstddef>
#include <memory>
#include <utility>

namespace fsim {

// An owning pointer like std::unique_ptr, but copyable: a copy makes its own copy of the object (T's copy
// constructor). It lets a whole play be copied (PassPlay::clone, KickPlay::clone: the presentation's look-ahead runs a
// copy a moment ahead to know where each body is going). Objects that point at the play's World are re-pointed by the
// play after the copy (rebind).
template <class T>
class Owned {
public:
    Owned() = default;
    Owned(std::nullptr_t) {}
    Owned(std::unique_ptr<T>&& p) : p_(std::move(p)) {}
    Owned(const Owned& o) : p_(o.p_ ? std::make_unique<T>(*o.p_) : nullptr) {}
    Owned(Owned&&) noexcept = default;
    Owned& operator=(const Owned& o)
    {
        if (this != &o) p_ = o.p_ ? std::make_unique<T>(*o.p_) : nullptr;
        return *this;
    }
    Owned& operator=(Owned&&) noexcept = default;
    Owned& operator=(std::unique_ptr<T>&& p)
    {
        p_ = std::move(p);
        return *this;
    }
    Owned& operator=(std::nullptr_t)
    {
        p_.reset();
        return *this;
    }

    T* get() const { return p_.get(); }
    T* operator->() const { return p_.get(); }
    T& operator*() const { return *p_; }
    explicit operator bool() const { return static_cast<bool>(p_); }
    void reset(T* p = nullptr) { p_.reset(p); }
    friend bool operator==(const Owned& a, std::nullptr_t) { return !a.p_; }
    friend bool operator!=(const Owned& a, std::nullptr_t) { return static_cast<bool>(a.p_); }

private:
    std::unique_ptr<T> p_;
};

} // namespace fsim
