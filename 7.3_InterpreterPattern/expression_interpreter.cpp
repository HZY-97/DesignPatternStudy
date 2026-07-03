// Interpreter 设计模式
// ================================================================
// 意图：给定一个语言，定义其文法的一种表示，并定义一个解释器。
// 适用：SQL、正则、DSL、算术表达式。
// 关键：AbstractExpression + TerminalExpression + NonterminalExpression。
// ================================================================

#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

class Expression {
public:
    virtual ~Expression() = default;
    virtual int interpret() const = 0;
};

// 终结符：数字
class Number : public Expression {
public:
    explicit Number(int v) : v_(v) {
    }
    int interpret() const override {
        return v_;
    }

private:
    int v_;
};

// 非终结符：加法
class Add : public Expression {
public:
    Add(std::unique_ptr<Expression> l, std::unique_ptr<Expression> r)
        : l_(std::move(l)), r_(std::move(r)) {
    }
    int interpret() const override {
        return l_->interpret() + r_->interpret();
    }

private:
    std::unique_ptr<Expression> l_, r_;
};

// 非终结符：减法
class Sub : public Expression {
public:
    Sub(std::unique_ptr<Expression> l, std::unique_ptr<Expression> r)
        : l_(std::move(l)), r_(std::move(r)) {
    }
    int interpret() const override {
        return l_->interpret() - r_->interpret();
    }

private:
    std::unique_ptr<Expression> l_, r_;
};

// 极简 parser: 把 "1+2-3" 解析成表达式树
std::unique_ptr<Expression> parse(const std::string& s) {
    std::istringstream iss(s);
    int v;
    iss >> v;
    std::unique_ptr<Expression> expr = std::make_unique<Number>(v);
    char op;
    while (iss >> op >> v) {
        std::unique_ptr<Expression> right = std::make_unique<Number>(v);
        if (op == '+')
            expr = std::make_unique<Add>(std::move(expr), std::move(right));
        else
            expr = std::make_unique<Sub>(std::move(expr), std::move(right));
    }
    return expr;
}

int main() {
    std::cout << "===== Interpreter =====\n";
    std::vector<std::string> tests = {"1+2", "10-3-2", "100+200-50"};
    for (auto& s : tests) {
        auto tree = parse(s);
        std::cout << s << " = " << tree->interpret() << "\n";
    }
    return 0;
}
