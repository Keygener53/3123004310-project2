#ifndef EXPRESSION_GENERATOR_H
#define EXPRESSION_GENERATOR_H

#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <random>
#include <sstream>
#include <algorithm>
#include <bits/stdc++.h>
class Fraction {
private:
    int numerator;
    int denominator;
    
    void simplify() {
        int gcd_val = gcd(numerator, denominator);
        numerator /= gcd_val;
        denominator /= gcd_val;
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
    }
    
    int gcd(int a, int b) {
        return b == 0 ? a : gcd(b, a % b);
    }
    
public:
    Fraction(int num = 0, int den = 1) : numerator(num), denominator(den) {
        simplify();
    }
    
    Fraction operator+(const Fraction& other) const {
        return Fraction(numerator * other.denominator + other.numerator * denominator,
                       denominator * other.denominator);
    }
    
    Fraction operator-(const Fraction& other) const {
        return Fraction(numerator * other.denominator - other.numerator * denominator,
                       denominator * other.denominator);
    }
    
    Fraction operator*(const Fraction& other) const {
        return Fraction(numerator * other.numerator,
                       denominator * other.denominator);
    }
    
    Fraction operator/(const Fraction& other) const {
        return Fraction(numerator * other.denominator,
                       denominator * other.numerator);
    }
    
    bool operator<(const Fraction& other) const {
        return numerator * other.denominator < other.numerator * denominator;
    }
    
    bool operator==(const Fraction& other) const {
        return numerator == other.numerator && denominator == other.denominator;
    }
    
    bool operator>=(const Fraction& other) const {
        return !(*this < other);
    }
    
    bool isProper() const {
        return abs(numerator) < denominator;
    }
    
    bool isInteger() const {
        return denominator == 1;
    }
    
    bool isNegative() const {
        return numerator < 0;
    }
    
    std::string toString() const {
        if (denominator == 1) {
            return std::to_string(numerator);
        } else {
            return std::to_string(numerator) + "/" + std::to_string(denominator);
        }
    }
    
    int getNumerator() const { return numerator; }
    int getDenominator() const { return denominator; }
};

class Expression {
private:
    Fraction value;
    Expression* left;
    Expression* right;
    char op;
    bool isValueNode;
    
    // 规范化表达式结构以避免重复
    void normalize() {
        if (!isValueNode) {
            // 确保加法和乘法满足交换律时的规范形式
            if (op == '+' || op == '*') {
                std::string leftStr = left->toString();
                std::string rightStr = right->toString();
                
                // 按字符串排序确保规范形式
                if (leftStr > rightStr) {
                    std::swap(left, right);
                }
            }
            
            // 递归规范化子树
            if (left) left->normalize();
            if (right) right->normalize();
        }
    }
    
    // 计算表达式的值
    Fraction evaluate() const {
        if (isValueNode) {
            return value;
        }
        
        Fraction leftVal = left->evaluate();
        Fraction rightVal = right->evaluate();
        
        switch (op) {
            case '+': return leftVal + rightVal;
            case '-': return leftVal - rightVal;
            case '*': return leftVal * rightVal;
            case '%': return leftVal / rightVal;
            default: return Fraction(0, 1);
        }
    }
    
    // 检查表达式是否有效（无负数，除法结果为真分数）
    bool isValid() const {
        if (isValueNode) {
            return !value.isNegative();
        }
        
        Fraction result = evaluate();
        if (result.isNegative()) {
            return false;
        }
        
        // 检查减法：被减数不小于减数
        if (op == '-') {
            if (left->evaluate() < right->evaluate()) {
                return false;
            }
        }
        
        // 检查除法：结果必须是真分数
        if (op == '%') {
            Fraction divResult = left->evaluate() / right->evaluate();
            if (!divResult.isProper()) {
                return false;
            }
        }
        
        return left->isValid() && right->isValid();
    }
    
    // 检查是否需要为子表达式添加括号
    bool needsParentheses(const Expression* child, bool isLeft) const {
        if (!child->isValueNode) {
            int childPrecedence = child->getPrecedence(child->op);
            int currentPrecedence = getPrecedence(op);
            
            // 如果子运算符优先级较低，需要括号
            if (childPrecedence < currentPrecedence) {
                return true;
            }
            
            // 相同优先级时的特殊情况
            if (childPrecedence == currentPrecedence) {
                // 减法和除法：右结合时需要特别注意
                if ((op == '-' || op == '%') && !isLeft) {
                    return true;
                }
                // 对于左结合的运算符，左子节点不需要括号，右子节点需要
                if (!isLeft && (op == '+' || op == '*')) {
                    return true;
                }
            }
        }
        return false;
    }
    
public:
    // 构造函数：值节点
    Expression(const Fraction& val) : value(val), left(nullptr), right(nullptr), 
                                     op('\0'), isValueNode(true) {}
    
    // 构造函数：操作节点
    Expression(Expression* l, Expression* r, char operation) : 
        value(0, 1), left(l), right(r), op(operation), isValueNode(false) {
        normalize();
    }
    
    ~Expression() {
        delete left;
        delete right;
    }
    
    // 生成表达式的字符串表示（新格式：每个元素间都有空格，除号用%表示）
    std::string toString() const {
        if (isValueNode) {
            return value.toString();
        }
        
        std::string leftStr = left->toString();
        std::string rightStr = right->toString();
        
        // 根据运算符优先级和结合性添加括号和空格
        bool leftNeedsParen = needsParentheses(left, true);
        bool rightNeedsParen = needsParentheses(right, false);
        
        if (leftNeedsParen) {
            leftStr = "( " + leftStr + " )";
        }
        if (rightNeedsParen) {
            rightStr = "( " + rightStr + " )";
        }
        
        // 确保每个元素间都有空格，除号用%表示
        std::string opStr = (op == '%') ? "%" : std::string(1, op);
        return leftStr + " " + opStr + " " + rightStr;
    }
    
    // 获取运算符优先级
    int getPrecedence(char operation) const {
        switch (operation) {
            case '+': case '-': return 1;
            case '*': case '%': return 2;
            default: return 0;
        }
    }
    
    // 检查表达式是否有效
    bool checkValidity() const {
        return isValid();
    }
    
    // 获取规范化后的字符串表示（用于去重）
    std::string getCanonicalForm() const {
        return toString();
    }
    
    // 获取运算符数量
    int getOperatorCount() const {
        if (isValueNode) {
            return 0;
        }
        return 1 + left->getOperatorCount() + right->getOperatorCount();
    }
};

class ExpressionGenerator {
private:
    int range;
    srand((unsigned int)time(NULL));
    std::mt19937 rng;
    std::set<std::string> generatedExpressions;
    
    // 生成随机分数
    Fraction generateRandomFraction() {
        std::uniform_int_distribution<int> dist(1, range - 1);
        int num = dist(rng);
        int den = dist(rng);
        
        // 50%概率生成整数，50%概率生成真分数
        if (dist(rng) % 2 == 0) {
            return Fraction(num, 1);
        } else {
            // 确保是真分数
            if (num >= den) {
                std::swap(num, den);
            }
            return Fraction(num, den);
        }
    }
    
    // 递归生成表达式
    Expression* generateExpression(int depth, int maxDepth) {
        if (depth >= maxDepth || (depth > 0 && (rng() % 3 == 0))) {
            return new Expression(generateRandomFraction());
        }
        
        char operators[] = {'+', '-', '*', '%'};  // 除号改为%
        char op = operators[rng() % 4];
        
        Expression* left = generateExpression(depth + 1, maxDepth);
        Expression* right = generateExpression(depth + 1, maxDepth);
        
        return new Expression(left, right, op);
    }
    
public:
    ExpressionGenerator(int r) : range(r) {
        std::random_device rd;
        rng.seed(rd());
    }
    
    // 生成一个唯一的表达式
    Expression* generateUniqueExpression() {
        const int maxAttempts = 1000;
        
        for (int attempt = 0; attempt < maxAttempts; ++attempt) {
            Expression* expr = generateExpression(0, 3); // 最多3层，对应最多3个运算符
            
            // 检查有效性
            if (!expr->checkValidity()) {
                delete expr;
                continue;
            }
            
            // 检查运算符数量
            if (expr->getOperatorCount() > 3) {
                delete expr;
                continue;
            }
            
            std::string canonicalForm = expr->getCanonicalForm();
            
            // 检查是否重复
            if (generatedExpressions.find(canonicalForm) == generatedExpressions.end()) {
                generatedExpressions.insert(canonicalForm);
                return expr;
            }
            
            delete expr;
        }
        
        return nullptr; // 无法生成唯一表达式
    }
    
    // 生成多个表达式
    std::vector<Expression*> generateExpressions(int count) {
        std::vector<Expression*> expressions;
        
        for (int i = 0; i < count; ++i) {
            Expression* expr = generateUniqueExpression();
            if (expr) {
                expressions.push_back(expr);
            } else {
                std::cerr << "Warning: Could not generate unique expression after multiple attempts" << std::endl;
                break;
            }
        }