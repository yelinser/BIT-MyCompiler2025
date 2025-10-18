#pragma once
#include <stdio.h>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;
extern int yylex();

enum class TokenType2 {
    // 关键字
    INT,
    RETURN,
    MAIN,
    VOID,
    IF,
    ELSE,
    WHILE,
    CONTINUE,
    BREAK,

    // 标识符和常量
    IDENTIFIER,  // 变量名
    NUMBER,      // 数字字面量

    // 赋值操作符
    ASSIGN,      // '='

    // 一元运算符
    NOT,         // '!'
    BIT_NOT,     // '~'

    // 二元运算符
    PLUS,        // '+'
    MINUS,       // '-'
    MULT,        // '*'
    DIV,         // '/'
    MOD,         // '%'
    LT,          // '<'
    LE,          // '<='
    GT,          // '>'
    GE,          // '>='
    EQ,          // '=='
    NE,          // '!='
    BIT_AND,     // '&'
    BIT_OR,      // '|'
    BIT_XOR,     // '^'
    LOGICAL_AND, // '&&'
    LOGICAL_OR,  // '||'

    // 标点符号
    SEMICOLON,   // ';'
    LBRACE,      // '{'
    RBRACE,      // '}'
    LPAREN,      // '('
    RPAREN,      // ')'
    COMMA,       // ','

    // 文件结束
    TOKEN_EOF,

    // TokenType2特有的辅助枚举值放在最后
    FUNC_CALL,    // 函数调用标记
    FUNC_DEFINE,
    PUSH_ARG,
    JZ,
    JUMP_LABLE,
    JMP
};

typedef enum {
    // 关键字
    INT,
    RETURN,
    MAIN,
    VOID,
    IF,
    ELSE,
    WHILE,
    CONTINUE,
    BREAK,

    // 标识符和常量
    IDENTIFIER,  // 变量名
    NUMBER,      // 数字字面量

    // 赋值操作符
    ASSIGN,      // '='

    // 一元运算符
    NOT,         // '!'
    BIT_NOT,     // '~'

    // 二元运算符
    PLUS,        // '+'
    MINUS,       // '-'
    MULT,        // '*'
    DIV,         // '/'
    MOD,         // '%'
    LT,          // '<'
    LE,          // '<='
    GT,          // '>'
    GE,          // '>='
    EQ,          // '=='
    NE,          // '!='
    BIT_AND,     // '&'
    BIT_OR,      // '|'
    BIT_XOR,     // '^'
    LOGICAL_AND, // '&&'
    LOGICAL_OR,  // '||'

    // 标点符号
    SEMICOLON,   // ';'
    LBRACE,      // '{'
    RBRACE,      // '}'
    LPAREN,      // '('
    RPAREN,      // ')'
    COMMA,       // ','

    // 文件结束
    TOKEN_EOF,

    // TokenType2特有的辅助枚举值放在最后
    FUNC_CALL    // 函数调用标记
} TokenType;

class Value {
private:
    bool is_int_;
    int num_;      // 用于存储整数（如常量）
    string str_;    // 用于存储字符串（如标识符）
    // 可以在这里添加其他类型，如果需要的话
public:
    Value() : is_int_(false), num_(0), str_("") {}
    // 整数构造函数
    Value(int num) : is_int_(true), num_(num), str_("") {}
    Value(const std::string str) : is_int_(false), num_(0), str_(str) {}
    Value(const char *str) : is_int_(false),num_(0),str_(str){}
    bool is_int() { return is_int_; }
    int get_int() { return num_; }
    string get_str() { return str_; }
    // 新增：判断 Value 是否为空
    bool is_empty() const {
        if (is_int_) {
            return num_ == 0; // 整数类型，默认 0 视为空
        }
        else {
            return str_.empty(); // 字符串类型，空字符串 "" 视为空
        }
    }
};

typedef struct {
    TokenType2 op;
    Value arg1, arg2;
    string result;
} Quaternary;

class QuaternaryTable {
private:
    std::vector<Quaternary> table; // 存储四元式的动态数组

public:
    QuaternaryTable(){}

    // 添加四元式到表中
    void gen(TokenType2 op,Value arg1,Value arg2,string result) {
        table.push_back({ op, arg1, arg2, result });
    }

    // 重载：自动处理操作数为空的情况
    void gen(TokenType2 op, string result) {
        Value empty_arg;
        gen(op, empty_arg, empty_arg, result);
    }

    // 重载：单操作数（如 RETURN, NOT）
    void gen(TokenType2 op, Value arg1, string result) {
        Value empty_arg;
        gen(op, arg1, empty_arg, result);
    }

    // 打印所有四元式（用于调试）
    void print(){
        std::cout << "Quaternary Table:\n";
        for (size_t i = 0; i < table.size(); ++i) {
            Quaternary q = table[i];
            std::cout << i << ": (" << token_to_string(q.op) << ", ";

            if (q.arg1.is_int()) cout << q.arg1.get_int();
            else cout<<q.arg1.get_str();

            std::cout << ", ";

            if (q.arg2.is_int()) cout << q.arg2.get_int();
            else cout << q.arg2.get_str();

            std::cout << ", " << q.result << ")\n";
        }
    }

    // 获取当前四元式数量（用于跳转指令的目标地址）
    size_t size() const { return table.size(); }

    // 获取指定位置的quad（用于回填）
    Quaternary& get(size_t index) { return table[index]; }

private:
    // 辅助函数：将 TokenType2 转为字符串（需根据实际枚举定义）
    std::string token_to_string(TokenType2 op) const {
        switch (op) {
            // 关键字
        case TokenType2::INT:        return "int";
        case TokenType2::RETURN:     return "return";
        case TokenType2::MAIN:       return "main";
        case TokenType2::VOID:       return "void";
        case TokenType2::IF:         return "if";
        case TokenType2::ELSE:       return "else";
        case TokenType2::WHILE:      return "while";
        case TokenType2::CONTINUE:   return "continue";
        case TokenType2::BREAK:      return "break";

            // 标识符和常量
        case TokenType2::IDENTIFIER: return "identifier";
        case TokenType2::NUMBER:     return "number";

            // 赋值操作符
        case TokenType2::ASSIGN:     return "=";

            // 一元运算符
        case TokenType2::NOT:        return "!";
        case TokenType2::BIT_NOT:    return "~";

            // 二元运算符
        case TokenType2::PLUS:       return "+";
        case TokenType2::MINUS:      return "-";
        case TokenType2::MULT:       return "*";
        case TokenType2::DIV:        return "/";
        case TokenType2::MOD:        return "%";
        case TokenType2::LT:         return "<";
        case TokenType2::LE:         return "<=";
        case TokenType2::GT:         return ">";
        case TokenType2::GE:         return ">=";
        case TokenType2::EQ:         return "==";
        case TokenType2::NE:         return "!=";
        case TokenType2::BIT_AND:    return "&";
        case TokenType2::BIT_OR:     return "|";
        case TokenType2::BIT_XOR:    return "^";
        case TokenType2::LOGICAL_AND: return "&&";
        case TokenType2::LOGICAL_OR:  return "||";

            // 标点符号
        case TokenType2::SEMICOLON:  return ";";
        case TokenType2::LBRACE:     return "{";
        case TokenType2::RBRACE:     return "}";
        case TokenType2::LPAREN:     return "(";
        case TokenType2::RPAREN:     return ")";
        case TokenType2::COMMA:      return ",";

            // 文件结束
        case TokenType2::TOKEN_EOF:  return "EOF";

            // TokenType2特有的辅助枚举值
        case TokenType2::FUNC_CALL:   return "call";
        case TokenType2::FUNC_DEFINE: return "func_def";
        case TokenType2::PUSH_ARG:    return "push_arg";
        case TokenType2::JZ:          return "jz";
        case TokenType2::JUMP_LABLE:  return "label";  // 注意：原枚举名可能是拼写错误（应为 JUMP_LABEL）
        case TokenType2::JMP:         return "jmp";

        default: return "unknown_token"; // 未知标记（防御性编程）
        }
    }
};

class Parser {
private:
    TokenType2 token;
    static int label_counter;  // 静态计数器，用于生成唯一标签
    static int jump_counter;
    int arg_count;
    string curr_func;
    bool is_in_func;
public:
    Parser() { arg_count = 0; is_in_func = false;}
    void parse();
    void error(const char* str) { cout << str << endl; }
    void s();
    void s1();
    void s2();
    void func_define();
    void func_args();
    void declaration_func_arg();
    void declaration_func_arg_list();
    void main_func();
    void main_func_args();
    void statement_list(string while_begin,string while_end);
    void statements(string while_begin,string while_end);
    void statement(string while_begin,string while_end);
    void temp_state(Value id_val);
    void if_state(string while_begin, string while_end);
    void else_state(string jump_lable, string while_begin, string while_end);
    void while_state();
    Value func_call();
    void arg_list();
    void args();
    void declaration();
    void declaration_list();
    void declarations();
    void declaration_state();
    void assign_state(Value left_id);
    TokenType2 type();
    TokenType2 type_a();
    //void type_c();
    Value expression();
    Value temp_expr01();    
    Value temp_expr02();
    Value temp_expr0();
    Value temp_expr1();
    Value temp_expr2();
    Value temp_expr3();
    Value temp_expr4();
    Value temp_expr5();
    Value temp_expr6();
    Value temp_expr7();
    Value mul_expr(Value left_val);
    Value additive_expr(Value left_val);
    Value relation_expr(Value left_val);
    Value equal_expr(Value left_val);
    Value bit_expr2(Value left_val);
    Value bit_expr1(Value left_val);
    Value bit_expr0(Value left_val);
    Value logical_or_expr(Value left_val);
    Value logical_and_expr(Value left_val);
    void return_statement();
    string new_lable();
    string new_jump_lable();
};

// 符号属性结构体
struct SymbolAttribute {
    TokenType2 type;               // 符号类型
    //std::string dataType;         // 数据类型（如 "int", "float"）
    //int scopeLevel;               // 作用域层级（0=全局，1=局部，...）
    int offset;                   // 内存偏移量（可选）
    bool is_arg;
    //vector<string> position;  //当前值存放在哪个位置
   // std::vector<std::string> params; // 如果是函数，存储参数类型（可选）
};

// 符号表类
class SymbolTable {
public:
    std::vector<std::unordered_map<std::string, SymbolAttribute>> tableStack; // 作用域栈
    // 进入新作用域（如 { ）
    void enterScope() {
        tableStack.push_back({});
    }

    // 退出当前作用域（如 } ）
    void exitScope() {
        if (!tableStack.empty()) {
            tableStack.pop_back();
        }
    }

    // 插入符号
    bool insertSymbol(string name, SymbolAttribute attr) {
        if (tableStack.empty()) {
            enterScope(); // 默认至少有一个全局作用域
        }
        auto& currentScope = tableStack.back();
        if (currentScope.find(name) != currentScope.end()) {
            return false; // 符号已存在
        }
        currentScope[name] = attr;
        return true;
    }

    // 查找符号（从当前作用域向上查找）
    SymbolAttribute* lookupSymbol(const std::string& name) {
        for (auto it = tableStack.rbegin(); it != tableStack.rend(); ++it) {
            auto& scope = *it;
            if (scope.find(name) != scope.end()) {
                return &scope[name];
            }
        }
        return nullptr; // 未找到
    }

    // 打印当前符号表（调试用）
    void print() {
        for (size_t i = 0; i < tableStack.size(); ++i) {
            cout << "Scope " << i << ":\n";
            for (auto& [name, attr] : tableStack[i]) {
                cout << "  " << name << ": { type= " << static_cast<int>(attr.type)
                 << "}" << endl;
            }
        }
    }
};

class FuncTable {
private:
    unordered_map<string, SymbolTable> func_table_;
public:
    void gen_func(string func_id) {
        SymbolTable func_sym_table;
        func_table_.insert(pair(func_id, func_sym_table));
    }

    void insert_sym_by_funcid(string func_id, string sym_name, SymbolAttribute attr) {
        auto it = func_table_.find(func_id);
        if (it != func_table_.end()) {
            it->second.insertSymbol(sym_name, attr);
        }
        else {
            cout << "undefine funcid" << endl;
        }
    }

    SymbolAttribute* get_sym_attr(string func_id, string sym_name) {
        auto it = func_table_.find(func_id);
        if (it != func_table_.end()) {
            SymbolAttribute* temp_attr = it->second.lookupSymbol(sym_name);
            if (temp_attr != nullptr) {
                return temp_attr;
            }
        }
        return nullptr;
    }

    int get_sym_offset(string func_id, string sym_name) {
        auto it = func_table_.find(func_id);
        if (it != func_table_.end()) {
            SymbolAttribute* temp_attr = it->second.lookupSymbol(sym_name);
            if (temp_attr != nullptr) {
                return temp_attr->offset;
            }
        }
        else {
            cout << "undefine funcid" << endl;
        }
        return -1;
    }

    bool is_func(string func_id) {
        if (func_table_.find(func_id) != func_table_.end()) {
            return true; // 符号存在
        }
        return false;
    }
    void print() {
        for (auto& [func_id, symbol_table] : func_table_) {
            cout << "Function: " << func_id << "\n";
            cout << "{\n";

            // 打印当前函数的符号表
            for (size_t i = 0; i < symbol_table.tableStack.size(); ++i) {
                cout << "  Scope " << i << ":\n";
                for (auto& [name, attr] : symbol_table.tableStack[i]) {
                    cout << "    " << name << ": { type=" << static_cast<int>(attr.type)
                        << ", offset=" << attr.offset << " }\n";
                }
            }

            cout << "}\n";
        }
    }
};

extern SymbolTable symbol_table;
extern FuncTable func_table;
//extern vector<Quaternary> quaternarys;
extern QuaternaryTable quaternary_table;
extern Value yylval;
extern int symbol_offset;