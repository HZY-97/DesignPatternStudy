// Template Method 设计模式
// ================================================================
// 意图：定义一个操作中的算法骨架，将一些步骤延迟到子类中。
// 关键：基类用 final 修饰模板方法, 防止子类改写算法结构。
// 适用：框架、生命周期流程。
// ================================================================

#include <iostream>
#include <string>

class DataProcessor {
public:
    // 模板方法 - 不可重写
    void process() {
        readData();
        parseData();
        analyze();
        saveResult();
    }
    virtual ~DataProcessor() = default;

protected:
    virtual std::string readData() = 0;
    virtual void parseData() = 0;
    // 共用步骤可不抽象
    void analyze() {
        std::cout << "  -> analyzed\n";
    }
    void saveResult() {
        std::cout << "  -> saved\n";
    }
};

class CsvProcessor : public DataProcessor {
protected:
    std::string readData() override {
        return "a,b,c\n1,2,3";
    }
    void parseData() override {
        std::cout << "CSV parsed\n";
    }
};
class JsonProcessor : public DataProcessor {
protected:
    std::string readData() override {
        return R"({"a":1})";
    }
    void parseData() override {
        std::cout << "JSON parsed\n";
    }
};

int main() {
    std::cout << "===== Template Method =====\n";
    CsvProcessor csv;
    csv.process();
    JsonProcessor js;
    js.process();
    return 0;
}
