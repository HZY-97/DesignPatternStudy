// Iterator 设计模式 (外部迭代器)
// ================================================================
// 意图：提供一种方法顺序访问一个聚合对象中的各个元素，而又不暴露其内部表示。
// C++ STL 风格：begin()/end() + ++/!=/*。
// ================================================================

#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

template <typename T>
class Container {
public:
    void add(T x) {
        data_.push_back(std::move(x));
    }

    // 简易 iterator (符合 STL 接口)
    class iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator(typename std::vector<T>::iterator it) : it_(it) {
        }
        reference operator*() const {
            return *it_;
        }
        pointer operator->() const {
            return &(*it_);
        }
        iterator& operator++() {
            ++it_;
            return *this;
        }
        iterator operator++(int) {
            auto t = *this;
            ++it_;
            return t;
        }
        bool operator==(const iterator& o) const {
            return it_ == o.it_;
        }
        bool operator!=(const iterator& o) const {
            return it_ != o.it_;
        }

    private:
        typename std::vector<T>::iterator it_;
    };

    iterator begin() {
        return iterator(data_.begin());
    }
    iterator end() {
        return iterator(data_.end());
    }

private:
    std::vector<T> data_;
};

int main() {
    std::cout << "===== Iterator (External) =====\n";
    Container<std::string> c;
    c.add("a");
    c.add("b");
    c.add("c");
    for (auto it = c.begin(); it != c.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
    return 0;
}
