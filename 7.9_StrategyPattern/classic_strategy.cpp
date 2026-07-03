// Strategy 设计模式 (经典版)
// ================================================================
// 意图：定义一系列算法，把它们一个个封装起来，并使它们可互相替换。
// 适用：排序策略、压缩算法、支付方式、税率计算。
// ================================================================

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual void sort(std::vector<int>& v) const = 0;
    virtual const char* name() const = 0;
};

class BubbleSort : public SortStrategy {
public:
    void sort(std::vector<int>& v) const override {
        for (size_t i = 0; i < v.size(); ++i)
            for (size_t j = 0; j + 1 < v.size() - i; ++j)
                if (v[j] > v[j + 1])
                    std::swap(v[j], v[j + 1]);
    }
    const char* name() const override {
        return "BubbleSort";
    }
};
class StdSort : public SortStrategy {
public:
    void sort(std::vector<int>& v) const override {
        std::sort(v.begin(), v.end());
    }
    const char* name() const override {
        return "StdSort";
    }
};

class Sorter {
public:
    explicit Sorter(std::unique_ptr<SortStrategy> s) : strategy_(std::move(s)) {
    }
    void setStrategy(std::unique_ptr<SortStrategy> s) {
        strategy_ = std::move(s);
    }
    void doSort(std::vector<int>& v) {
        std::cout << "Using " << strategy_->name() << " ...\n";
        strategy_->sort(v);
    }

private:
    std::unique_ptr<SortStrategy> strategy_;
};

int main() {
    std::cout << "===== Strategy (Classic) =====\n";
    std::vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
    Sorter s(std::make_unique<BubbleSort>());
    s.doSort(a);
    for (int x : a)
        std::cout << x << " ";
    std::cout << "\n";

    std::vector<int> b = {5, 2, 8, 1, 9, 3};
    s.setStrategy(std::make_unique<StdSort>());
    s.doSort(b);
    for (int x : b)
        std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
