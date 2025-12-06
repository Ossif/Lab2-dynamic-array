#pragma once

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <new>
#include <type_traits>
#include <utility>

template <typename T>
class Array final {
public:
    class Iterator;
    class ConstIterator;

    Array() : Array(kDefaultCapacity) {}

    explicit Array(int capacity) {
        allocateStorage(capacity > 0 ? capacity : kDefaultCapacity);
    }

    Array(const Array& other) : data_(nullptr), size_(0), capacity_(0) {
        allocateStorage(other.capacity_);
        for (int i = 0; i < other.size_; ++i) {
            new (data_ + i) T(other.data_[i]);
        }
        size_ = other.size_;
    }

    Array(Array&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Array& operator=(Array other) noexcept(
        std::is_nothrow_move_constructible_v<T> &&
        std::is_nothrow_move_assignable_v<T>) {
        swap(other);
        return *this;
    }

    ~Array() {
        destroyElements();
        std::free(data_);
    }

    int insert(const T& value) { return insert(size_, value); }

    int insert(int index, const T& value) {
        assert(index >= 0 && index <= size_);
        ensureCapacity(size_ + 1);

        if (index == size_) {
            new (data_ + size_) T(value);
        } else {
            shiftRight(index);
            data_[index].~T();
            new (data_ + index) T(value);
        }
        ++size_;
        return index;
    }

    void remove(int index) {
        assert(index >= 0 && index < size_);
        for (int i = index; i < size_ - 1; ++i) {
            data_[i] = std::move(data_[i + 1]);
        }
        data_[size_ - 1].~T();
        --size_;
    }

    const T& operator[](int index) const {
        return data_[index];
    }

    T& operator[](int index) {
        return data_[index];
    }

    int size() const { return size_; }

    Iterator iterator() { return Iterator(this, size_ > 0 ? 0 : 0, 1); }
    ConstIterator iterator() const { return ConstIterator(this, size_ > 0 ? 0 : 0, 1); }

    Iterator reverseIterator() {
        return Iterator(this, size_ > 0 ? size_ - 1 : -1, -1);
    }
    ConstIterator reverseIterator() const {
        return ConstIterator(this, size_ > 0 ? size_ - 1 : -1, -1);
    }

    void swap(Array& other) noexcept {
        using std::swap;
        swap(data_, other.data_);
        swap(size_, other.size_);
        swap(capacity_, other.capacity_);
    }

private:
    static constexpr int kDefaultCapacity = 8;

    T* data_{nullptr};
    int size_{0};
    int capacity_{0};

    void allocateStorage(int capacity) {
        capacity_ = capacity;
        data_ = static_cast<T*>(std::malloc(static_cast<size_t>(capacity_) * sizeof(T)));
        if (!data_) {
            throw std::bad_alloc();
        }
    }

    void ensureCapacity(int minCapacity) {
        if (minCapacity <= capacity_) {
            return;
        }
        int newCapacity = capacity_ > 0 ? capacity_ : kDefaultCapacity;
        while (newCapacity < minCapacity) {
            newCapacity = static_cast<int>(newCapacity * 1.75) + 1;
        }
        reallocate(newCapacity);
    }

    void reallocate(int newCapacity) {
        T* newData = static_cast<T*>(std::malloc(static_cast<size_t>(newCapacity) * sizeof(T)));
        if (!newData) {
            throw std::bad_alloc();
        }
        for (int i = 0; i < size_; ++i) {
            new (newData + i) T(std::move(data_[i]));
        }
        destroyElements();
        std::free(data_);
        data_ = newData;
        capacity_ = newCapacity;
    }

    void destroyElements() {
        for (int i = 0; i < size_; ++i) {
            data_[i].~T();
        }
    }

    void shiftRight(int index) {
        assert(size_ > 0);
        new (data_ + size_) T(std::move(data_[size_ - 1]));
        for (int i = size_ - 2; i >= index; --i) {
            data_[i + 1] = std::move(data_[i]);
        }
    }

public:
    class Iterator {
    public:
        Iterator(Array* owner, int index, int step)
            : owner_(owner), index_(index), step_(step) {}

        const T& get() const {
            assert(hasNext());
            return owner_->data_[index_];
        }

        T& get() {
            assert(hasNext());
            return owner_->data_[index_];
        }

        void set(const T& value) {
            assert(hasNext());
            owner_->data_[index_] = value;
        }

        void next() {
            assert(owner_ != nullptr);
            index_ += step_;
        }

        bool hasNext() const {
            return owner_ != nullptr && index_ >= 0 && index_ < owner_->size_;
        }

    private:
        Array* owner_{nullptr};
        int index_{0};
        int step_{1};
    };

    class ConstIterator {
    public:
        ConstIterator(const Array* owner, int index, int step)
            : owner_(owner), index_(index), step_(step) {}

        const T& get() const {
            assert(hasNext());
            return owner_->data_[index_];
        }

        void next() {
            assert(owner_ != nullptr);
            index_ += step_;
        }

        bool hasNext() const {
            return owner_ != nullptr && index_ >= 0 && index_ < owner_->size_;
        }

    private:
        const Array* owner_{nullptr};
        int index_{0};
        int step_{1};
    };
};

