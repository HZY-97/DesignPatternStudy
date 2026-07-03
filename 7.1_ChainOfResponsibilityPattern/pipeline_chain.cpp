// Chain of Responsibility (Pipeline 风格)
// ================================================================
// 与"经典"区别：每个 handler 必然处理（加工），数据沿 pipeline 流转。
// 适用：数据处理 pipeline（日志、压缩、加密、加水印）。
// 关键：handler 既处理也向后传，结果可累积/转换。
// ================================================================

#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Pipeline {
public:
    using Step = std::function<std::string(const std::string&)>;

    Pipeline& addStep(Step s) {
        steps_.push_back(std::move(s));
        return *this;
    }

    std::string run(std::string data) const {
        for (auto& s : steps_)
            data = s(data);
        return data;
    }

private:
    std::vector<Step> steps_;
};

int main() {
    std::cout << "===== Chain of Responsibility (Pipeline) =====\n";
    Pipeline p;
    p.addStep([](const std::string& s) { return "[" + s + "]"; })  // 包围
        .addStep([](const std::string& s) { return "raw=" + s; })  // 加前缀
        .addStep([](const std::string& s) { return s + " (signed)"; })  // 加后缀
        .addStep([](const std::string& s) { return s + " v1"; });  // 签名版本

    auto out = p.run("Hello");
    std::cout << out << "\n";
    return 0;
}
