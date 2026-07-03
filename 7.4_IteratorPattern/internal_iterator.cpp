// Iterator 设计模式 (内部迭代器 / 函数式)
// ================================================================
// 内部迭代器：由容器自身控制遍历, 通过回调通知元素。
// 适用：并行遍历、链式函数式操作。
// ================================================================

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
class Collection {
public:
    void add(T x) {
        data_.push_back(std::move(x));
    }

    // 内部迭代器: 容器自己遍历, 每元素调一次 cb
    void forEach(std::function<void(const T&)> cb) const {
        for (auto& x : data_)
            cb(x);
    }

    // 链式风格
    template <typename U>
    Collection<U> map(std::function<U(const T&)> f) const {
        Collection<U> out;
        for (auto& x : data_)
            out.add(f(x));
        return out;
    }

    Collection<T> filter(std::function<bool(const T&)> pred) const {
        Collection<T> out;
        for (auto& x : data_)
            if (pred(x))
                out.add(x);
        return out;
    }

private:
    std::vector<T> data_;
};

int main() {
    std::cout << "===== Iterator (Internal / Functional) =====\n";
    Collection<int> nums;
    for (int i = 1; i <= 5; ++i)
        nums.add(i);

    // 内部迭代
    nums.forEach([](int x) { std::cout << x << " "; });
    std::cout << "\n";

    // 链式: filter + map
    auto result =
        nums.filter([](int x) { return x % 2 == 1; }).map<std::string>([](int x) {
            return "n=" + std::to_string(x);
        });
    result.forEach([](const std::string& s) { std::cout << s << " "; });
    std::cout << "\n";
    return 0;
}
