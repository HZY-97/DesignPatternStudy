// Strategy 设计模式 (现代 std::function 版)
// ================================================================
// 特点：用 std::function 替代抽象基类，传入 lambda / 普通函数即可。
// 适用：算法轻量、只需切换行为的小型代码。
// ================================================================

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

class Sorter {
public:
    using Strategy = std::function<void(std::vector<int>&)>;

    explicit Sorter(Strategy s) : strategy_(std::move(s)) {
    }
    void setStrategy(Strategy s) {
        strategy_ = std::move(s);
    }
    void doSort(std::vector<int>& v) {
        strategy_(v);
    }

private:
    Strategy strategy_;
};

int main() {
    std::cout << "===== Strategy (Modern std::function) =====\n";
    Sorter asc([](std::vector<int>& v) { std::sort(v.begin(), v.end()); });
    Sorter desc([](std::vector<int>& v) {
        std::sort(v.begin(), v.end(), std::greater<int>());
    });

    std::vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
    asc.doSort(a);
    std::cout << "asc:  ";
    for (int x : a)
        std::cout << x << " ";
    std::cout << "\n";

    desc.doSort(a);
    std::cout << "desc: ";
    for (int x : a)
        std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
