#include "ExpressionGenerator.h"
#include <iostream>
#include <vector>
#include <string>
#include <bits/stdc++.h> 
void printHelp() {
    std::cout << "Usage: Myapp.exe -n <number> -r <range>" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -n <number>    Number of expressions to generate" << std::endl;
    std::cout << "  -r <range>     Range of values (must be provided)" << std::endl;
    std::cout << "Example: Myapp.exe -n 10 -r 10" << std::endl;
}
int main(int argc, char* argv[]) {
	srand((unsigned int)time(NULL));
    int n = 0;
    int r = 0;
    bool hasR = false;
    // 解析命令行参数
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-n" && i + 1 < argc) {
            n = std::stoi(argv[++i]);
        } else if (arg == "-r" && i + 1 < argc) {
            r = std::stoi(argv[++i]);
            hasR = true;
        } else if (arg == "-h" || arg == "--help") {
            printHelp();
            return 0;
        }
    }
    
    // 检查必要参数
    if (!hasR) {
        std::cerr << "Error: -r parameter is required!" << std::endl;
        printHelp();
        return 1;
    }
    
    if (n <= 0) {
        std::cerr << "Error: -n parameter must be positive!" << std::endl;
        printHelp();
        return 1;
    }
    
    if (r <= 1) {
        std::cerr << "Error: -r parameter must be greater than 1!" << std::endl;
        printHelp();
        return 1;
    }
    
    // 生成表达式
    ExpressionGenerator generator(r);
    std::vector<Expression*> expressions = generator.generateExpressions(n);
    
    // 输出结果（新格式：没有等号）
    for (size_t i = 0; i < expressions.size(); ++i) {
        std::cout << expressions[i]->toString() << std::endl;
    }
    
    // 清理内存
    for (Expression* expr : expressions) {
        delete expr;
    }
    
    return 0;
}
