#include "parse.h"

int Parser::label_counter = 0;  // 定义并初始化静态成员变量
int Parser::jump_counter = 0;
QuaternaryTable quaternary_table;
FuncTable func_table;
Value yylval;
SymbolTable symbol_table;
int symbol_offset = 0;


string Parser::new_lable() {
    std::ostringstream label_stream;
    label_stream << "L" << label_counter++;  // 格式化为 "L1", "L2", ...
    return label_stream.str();
}

string Parser::new_jump_lable()
{
    std::ostringstream label_stream;
    label_stream << ".jump" << jump_counter++;  // 格式化为 ".jump1", ".jump2", ...
    return label_stream.str();
}

void Parser::s() { 
    if (token == TokenType2::INT) {
        token = (TokenType2)yylex();
        s1();
    }
    else if (token == TokenType2::VOID) {
        token = (TokenType2)::yylex();
        s2();
    }
    if (token != TokenType2::TOKEN_EOF) { 
        error("parser end error");
    } 
}

void Parser::s1()
{
    if (token == TokenType2::MAIN) {
        main_func();
    }
    else if (token == TokenType2::IDENTIFIER) {
        func_define();
        s();
    }
    else {
        error("s1 error");
    }
}

void Parser::s2()
{
    if (token == TokenType2::IDENTIFIER) {
        func_define();
        s();
    }
    else {
        error("s2 error");
    }
}

void Parser::func_define()
{
    if (token != TokenType2::IDENTIFIER) {
        error("func_define error need id");
    }
    Value func_id = yylval;
    //四元式标记函数声明
    quaternary_table.gen(TokenType2::FUNC_DEFINE, func_id.get_str());
    //创建函数的符号表
    func_table.gen_func(func_id.get_str());
    is_in_func = true;
    curr_func = func_id.get_str();
    symbol_offset = 0;
    token = (TokenType2)yylex();
    // 检查是否是 '('
    if (token != TokenType2::LPAREN) {
        printf("Expected '(' after 'func_id'");
        return;
    }
    token = (TokenType2)yylex(); // 消耗 '('

    // 处理 <func_args>（可能为空）
    func_args(); // 调用解析参数的函数

    // 检查是否是 ')'
    if (token != TokenType2::RPAREN) {
        printf("Expected ')' after main function arguments");
        return;
    }
    token = (TokenType2)yylex(); // 消耗 ')'

    // 检查是否是 '{'
    if (token != TokenType2::LBRACE) {
        printf("Expected '{' at the start of main function body");
        return;
    }
    token = (TokenType2)yylex(); // 消耗 '{'
    symbol_offset = 0;
    // 处理 <statement_list>（函数体）
    statement_list("",""); // 调用解析语句列表的函数

    // 检查是否是 '}'
    if (token != TokenType2::RBRACE) {
        printf("Expected '}' at the end of main function body\n");
        cout << "current token " << (int)token << endl;
        return;
    }
    token = (TokenType2)yylex(); // 消耗 '}'
}

void Parser::func_args()
{
    if (token == (TokenType2::INT)) {
        declaration_func_arg();
    }
}

void Parser::declaration_func_arg()
{
    if (token != (TokenType2::INT)) {
        error("func arg define need int");
    }
    token = (TokenType2)yylex();
    if (token != TokenType2::IDENTIFIER) {
        error("func arg define need id");
    }
    string sym = yylval.get_str();
    SymbolAttribute attr = { TokenType2::INT,symbol_offset ,true};
    symbol_offset += 4;
    func_table.insert_sym_by_funcid(curr_func, sym, attr);
    token = (TokenType2)yylex(); //消耗掉ID
    declaration_func_arg_list();
}

void Parser::declaration_func_arg_list()
{
    if (token == (TokenType2::COMMA)) {
        token = (TokenType2)yylex();
        declaration_func_arg();
    }
}

void Parser::main_func() {

    // 检查是否是 'main'
    if (token != TokenType2::MAIN) {
        printf("Expected 'main' after 'int'");
        return;
    }
    token = (TokenType2)yylex(); // 消耗 'main'

    // 检查是否是 '('
    if (token != TokenType2::LPAREN) {
        printf("Expected '(' after 'main'");
        return;
    }
    token = (TokenType2)yylex(); // 消耗 '('

    // 处理 <main_func_args>（可能为空）
    main_func_args(); // 调用解析参数的函数

    // 检查是否是 ')'
    if (token != TokenType2::RPAREN) {
        printf("Expected ')' after main function arguments");
        return;
    }
    token = (TokenType2)yylex(); // 消耗 ')'

    // 检查是否是 '{'
    if (token != TokenType2::LBRACE) {
        printf("Expected '{' at the start of main function body");
        return;
    }
    token = (TokenType2)yylex(); // 消耗 '{'

    quaternary_table.gen(TokenType2::FUNC_DEFINE, "main");
    symbol_offset = 0;
    is_in_func = false;
    // 处理 <statement_list>（函数体）
    statement_list("",""); // 调用解析语句列表的函数

    // 检查是否是 '}'
    if (token != TokenType2::RBRACE) {
        printf("Expected '}' at the end of main function body\n");
        cout << "current token " << (int)token << endl;
        return;
    }
    token = (TokenType2)yylex(); // 消耗 '}'
}

void Parser::main_func_args() {
    // 检查是否是 "int IDENTIFIER , int IDENTIFIER" 的情况
    if (token == TokenType2::INT) {
        token = (TokenType2)yylex(); // 消耗 'int'

        // 检查第一个 <IDENTIFIER>（必须是 "argc"）
        if (token != TokenType2::IDENTIFIER) {
            error("Expected identifier after 'int' in main function arguments");
            return;
        }
        std::string argc_name = yylval.get_str(); // 保存第一个 IDENTIFIER 的值（应为 "argc"）
        if (argc_name != "argc") {
            error("First argument of main() must be 'argc'");
            return;
        }
        token = (TokenType2)yylex(); // 消耗第一个 <IDENTIFIER>

        // 检查 ','
        if (token != TokenType2::COMMA) {
            error("Expected ',' after first argument in main function");
            return;
        }
        token = (TokenType2)yylex(); // 消耗 ','

        // 检查第二个 'int'
        if (token != TokenType2::INT) {
            error("Expected 'int' before second argument in main function");
            return;
        }
        token = (TokenType2)yylex(); // 消耗 'int'

        // 检查第二个 <IDENTIFIER>（必须是 "argv"）
        if (token != TokenType2::IDENTIFIER) {
            error("Expected identifier after 'int' in main function arguments");
            return;
        }
        std::string argv_name = yylval.get_str(); // 保存第二个 IDENTIFIER 的值（应为 "argv"）
        if (argv_name != "argv") {
            error("Second argument of main() must be 'argv'");
            return;
        }
        token = (TokenType2)yylex(); // 消耗第二个 <IDENTIFIER>
    }
    // 否则可能是空参数（$），无需处理
}

void Parser::statement_list(string while_begin, string while_end) {
    if (token == TokenType2::IDENTIFIER || token == TokenType2::NUMBER 
        || token == TokenType2::INT || token == TokenType2::RETURN
        || token == TokenType2::IF || token == TokenType2::WHILE
        || token == TokenType2::BREAK || token == TokenType2::CONTINUE) {
        statement(while_begin, while_end); // 解析单个语句
        statements(while_begin, while_end);
    }
    else {
        error("parse error statement_list");
    }
}

void Parser::statements(string while_begin, string while_end) {
    if (token == TokenType2::IDENTIFIER || token == TokenType2::NUMBER 
        || token == TokenType2::INT || token == TokenType2::RETURN
        || token == TokenType2::IF || token == TokenType2::WHILE
        || token == TokenType2::BREAK || token == TokenType2::CONTINUE) {
        statement(while_begin, while_end); // 解析单个语句
        statements(while_begin, while_end);
    }
    //else if (token == TokenType2::RBRACE) {
    //    //cout << "end statements" << endl;
    //    //statements();
    //}
}

void Parser::statement(string while_begin, string while_end) {
    switch (token) {
    case TokenType2::IDENTIFIER: {
        // 情况1: <IDENTIFIER><temp_state>;
        Value id_name = yylval;// 保存当前IDENTIFIER的名称
        token = (TokenType2)yylex();      // 消耗IDENTIFIER
        temp_state(id_name);             // 处理后续状态（赋值或函数调用）
        if (token != TokenType2::SEMICOLON) {
            error("Expected \';\' after statement");
            cout << "current token" << (int)token << endl;
        }
        token = (TokenType2)yylex(); // 消耗 ';'
        break;
    }
    case TokenType2::RETURN: {
        // 情况2: <return>;
        //token = (TokenType2)yylex(); // 消耗 'return'
        return_statement();
        if (token != TokenType2::SEMICOLON) {
            error("Expected ';' after return statement");
        }
        token = (TokenType2)yylex(); // 消耗 ';'
        break;
    }
    case TokenType2::INT: {
        // 情况3: <declaration>;
        //token = (TokenType2)yylex(); //消耗 INT
        declaration();
        if (token != TokenType2::SEMICOLON) {
            error("Expected ';' after declaration");
        }
        token = (TokenType2)yylex(); // 消耗 ';'
        break;
    }
    case TokenType2::IF: {
        if_state(while_begin,while_end);
        break;
    }
    case TokenType2::WHILE: {
        while_state();
        break;
    }
    case TokenType2::BREAK: {
        token = (TokenType2)yylex();
        quaternary_table.gen(TokenType2::JMP, while_end);
        if (token != TokenType2::SEMICOLON) {
            error("Expected ';' after break");
        }
        token = (TokenType2)yylex(); // 消耗 ';'
        break;
    }
    case TokenType2::CONTINUE: {
        token = (TokenType2)yylex();
        quaternary_table.gen(TokenType2::JMP, while_begin);
        if (token != TokenType2::SEMICOLON) {
            error("Expected ';' after continue");
        }
        token = (TokenType2)yylex(); // 消耗 ';'
        break;
    }
    default:
        error("Unexpected token in statement");
        cout << "current token statement: " << (int)token << endl;
        // 可选：跳过当前语句尝试恢复
        // skip_to_next_statement();
        token = (TokenType2)yylex();
        break;
    }
}

void Parser::temp_state(Value id_val) {
    if (token == TokenType2::ASSIGN) {
        Value dst = id_val;
        token = (TokenType2)yylex();
        Value expression_val = expression();
        quaternary_table.gen(TokenType2::ASSIGN, expression_val, dst.get_str());
    }
    else if (token == TokenType2::LPAREN) {
        Value func_name = id_val;
        token = (TokenType2)yylex();
        arg_count = 0;
        arg_list();
        if (token != TokenType2::RPAREN) {
            error("expect ) but not");
        }
        token = (TokenType2)yylex();
        Value arg1(arg_count);
        quaternary_table.gen(TokenType2::FUNC_CALL, arg1,func_name.get_str());
    }
}

void Parser::if_state(string while_begin, string while_end)
{
    if (token != TokenType2::IF) {
        error("expect if but not");
    }
    token = (TokenType2)yylex();
    if (token != TokenType2::LPAREN) {
        error("expect ( after if");
    }
    token = (TokenType2)yylex();
    string jump1 = new_jump_lable();
    Value val = expression();
    quaternary_table.gen(TokenType2::JZ, val, jump1);
    if (token != TokenType2::RPAREN) {
        error("expect ) after if expression");
    }
    token = (TokenType2)yylex();
    if (token != TokenType2::LBRACE) {
        error("expect { after if expression");
    }
    token = (TokenType2)yylex();
    statement_list(while_begin,while_end);
    if (token != TokenType2::RBRACE) {
        error("expect } after if expression");
        cout << "current token if: " << (int)token << endl;
    }
    token = (TokenType2)yylex();
    string jump2 = new_jump_lable();
    if (token == TokenType2::ELSE) {
        quaternary_table.gen(TokenType2::JMP, jump2);
        quaternary_table.gen(TokenType2::JUMP_LABLE, jump1);
        else_state(jump2,while_begin,while_end);
    }
    else {
        quaternary_table.gen(TokenType2::JUMP_LABLE, jump1);
    }
    
}

void Parser::else_state(string jump_lable, string while_begin, string while_end)
{
    if (token == TokenType2::ELSE) {
        token = (TokenType2)yylex();
        if (token != TokenType2::LBRACE) {
            error("expect { after else expression");
        }
        token = (TokenType2)yylex();
        statement_list(while_begin,while_end);
        if (token != TokenType2::RBRACE) {
            error("expect } after else expression");
        }
        token = (TokenType2)yylex();
        quaternary_table.gen(TokenType2::JUMP_LABLE, jump_lable);
    }
}

void Parser::while_state()
{
    if (token != TokenType2::WHILE) {
        error("expect while but not");
    }
    token = (TokenType2)yylex();
    if (token != TokenType2::LPAREN) {
        error("expect ( after while");
    }
    token = (TokenType2)yylex();
    string jump_begin = new_jump_lable();
    quaternary_table.gen(TokenType2::JUMP_LABLE, jump_begin);
    string jump_end = new_jump_lable();
    Value val = expression();
    quaternary_table.gen(TokenType2::JZ, val, jump_end);
    if (token != TokenType2::RPAREN) {
        error("expect ) after while expression");
    }
    token = (TokenType2)yylex();
    if (token != TokenType2::LBRACE) {
        error("expect { after if expression");
    }
    token = (TokenType2)yylex();
    statement_list(jump_begin,jump_end);
    if (token != TokenType2::RBRACE) {
        error("expect } after if expression");
    }
    token = (TokenType2)yylex();
    quaternary_table.gen(TokenType2::JMP, jump_begin);
    quaternary_table.gen(TokenType2::JUMP_LABLE, jump_end);
}

Value Parser::func_call()
{
    if (token != TokenType2::IDENTIFIER) {
        error("expect id to call func");
    }
    string func_id = yylval.get_str();
    if (!func_table.is_func(func_id)) {
        error("undefine func_id when call");
    }
    token = (TokenType2)yylex();
    if (token != TokenType2::LPAREN) {
        error("expect ( after func_id");
    }
    token = (TokenType2)yylex();
    arg_list();
    if (token != TokenType2::RPAREN) {
        error("expect ) after func_call");
    }
    token = (TokenType2)yylex();
    string t = new_lable();
    Value return_val(t);
    quaternary_table.gen(TokenType2::FUNC_CALL,arg_count,return_val,func_id);//func_call,参数数目，返回值，函数名
    return return_val;
}

void Parser::arg_list()
{
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        return;
    }  
    arg_count = 0;
    Value arg = expression();
    quaternary_table.gen(TokenType2::PUSH_ARG, arg,"push");
    arg_count += 1;
    args();
}

void Parser::args()
{
    if (token == TokenType2::COMMA) {
        token = (TokenType2)yylex();
        if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
            && token != TokenType2::NUMBER && token != TokenType2::NOT
            && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
            return;
        }
        Value arg = expression();
        quaternary_table.gen(TokenType2::PUSH_ARG, arg,"push");
        arg_count += 1;
        args();
    }
}

void Parser::declaration() {
    TokenType2 t_type = type();
    declaration_list();
    //if (token != TokenType2::IDENTIFIER) {
    //    error("parse error declaration");
    //    return;
    //}
    //Value id_val = yylval;
    //token = (TokenType2)yylex();
    ////vector<string> pos;
    ////pos.push_back("[ebp-" + to_string(symbol_offset + 4) + "]");
    //SymbolAttribute symbol_attr = { TokenType2::INT,symbol_offset};
    //symbol_table.insertSymbol(id_val.get_str(), symbol_attr);
    //symbol_offset += 4;
    // 实现代码...
}

void Parser::declaration_list()
{
    if (token == TokenType2::IDENTIFIER) {
        declaration_state();
        declarations();
    }
}

void Parser::declarations()
{
    if (token == TokenType2::COMMA) {
        token = (TokenType2)yylex();
        declaration_state();
        declarations();
    }
}

void Parser::declaration_state()
{
    if (token == TokenType2::IDENTIFIER) {
        Value left_id = yylval;
        SymbolAttribute attr = { TokenType2::INT,symbol_offset,false };
        if (is_in_func) {
            func_table.insert_sym_by_funcid(curr_func, left_id.get_str(), attr);
        }
        else {
            symbol_table.insertSymbol(left_id.get_str(), attr);
        }
        symbol_offset += 4;
        token = (TokenType2)yylex();
        assign_state(left_id);
    }
}

void Parser::assign_state(Value left_id)
{
    if (token == TokenType2::ASSIGN) {
        token = (TokenType2)yylex();
        Value val = expression();
        quaternary_table.gen(TokenType2::ASSIGN, val, left_id.get_str());
    }
}

TokenType2 Parser::type() {
    TokenType2 t = type_a();
    //type_c();
    return t;
}

TokenType2 Parser::type_a() {
    if (token == TokenType2::INT) {
        token = (TokenType2)yylex();
        return TokenType2::INT;
    }
    else {
        error("parse error type_a");
    }
    return TokenType2::INT;
}

Value Parser::expression() {
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER 
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value expression_val;
    //if (token == TokenType2::IDENTIFIER && func_table.is_func(yylval.get_str())) {
    //    expression_val = func_call();
    //}
    //else {
    Value temp_val = temp_expr01();
    Value expr_val = logical_or_expr(temp_val);
    expression_val = expr_val;
    //}
    // 实现代码...
    return expression_val;
}

Value Parser::temp_expr01()
{
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value this_val;
    Value temp_val = temp_expr02();
    Value expr_val = logical_and_expr(temp_val);
    this_val = expr_val;
    // 实现代码...
    return this_val;
}

Value Parser::temp_expr02()
{
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value this_val;
    Value temp_val = temp_expr0();
    Value expr_val = bit_expr0(temp_val);
    this_val = expr_val;
    // 实现代码...
    return this_val;
}

Value Parser::temp_expr0()
{
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value temp_expr1_val = temp_expr1();
    Value bit_expr1_val = bit_expr1(temp_expr1_val);
    Value temp_expr0_val = bit_expr1_val;
    // 实现代码...
    return temp_expr0_val;
}

Value Parser::temp_expr1() {
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value temp_expr2_val = temp_expr2();
    Value bit_expr2_val = bit_expr2(temp_expr2_val);
    Value temp_expr1_val = bit_expr2_val;
    // 实现代码...
    return temp_expr1_val;
}

Value Parser::temp_expr2() {
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value temp_expr3_val = temp_expr3();
    Value equal_expr_val = equal_expr(temp_expr3_val);
    Value temp_expr2_val = equal_expr_val;
    // 实现代码...
    return temp_expr2_val;
}

Value Parser::temp_expr3() {
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value temp_expr4_val = temp_expr4();
    Value relation_expr_val = relation_expr(temp_expr4_val);
    Value temp_expr3_val = relation_expr_val;
    // 实现代码...
    return temp_expr3_val;
}

Value Parser::temp_expr4() {
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value temp_expr5_val = temp_expr5();
    Value additive_expr_val = additive_expr(temp_expr5_val);
    Value temp_expr4_val = additive_expr_val;
    // 实现代码...
    return temp_expr4_val;
}

Value Parser::temp_expr5() {
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value temp_expr6_val = temp_expr6();
    Value mul_expr_val = mul_expr(temp_expr6_val);
    Value temp_expr5_val = mul_expr_val;
    // 实现代码...
    return temp_expr5_val;
}

Value Parser::temp_expr6() {
    if (token != TokenType2::LPAREN && token != TokenType2::IDENTIFIER
        && token != TokenType2::NUMBER && token != TokenType2::NOT
        && token != TokenType2::BIT_NOT && token != TokenType2::MINUS) {
        Value error_val("invalid expression");
        error("invalid expression");
        return error_val;
    }
    Value temp_expr6_val;
    Value temp_expr7_val;
    if (token == TokenType2::BIT_NOT) {
        token = (TokenType2)yylex();
        temp_expr7_val = temp_expr7();
        temp_expr6_val = new_lable();
        quaternary_table.gen(TokenType2::BIT_NOT, temp_expr7_val, temp_expr6_val.get_str());
    }
    else if (token == TokenType2::MINUS) {
        token = (TokenType2)yylex();
        temp_expr7_val = temp_expr7();
        temp_expr6_val = new_lable();
        quaternary_table.gen(TokenType2::MINUS, temp_expr7_val, temp_expr6_val.get_str());
    }
    else if (token == TokenType2::NOT) {
        token = (TokenType2)yylex();
        temp_expr7_val = temp_expr7();
        temp_expr6_val = new_lable();
        quaternary_table.gen(TokenType2::NOT, temp_expr7_val, temp_expr6_val.get_str());
    }
    else {
        temp_expr7_val = temp_expr7();
        temp_expr6_val = temp_expr7_val;
    }
    return temp_expr6_val;
}

Value Parser::temp_expr7()
{
    Value temp_expr7_val;
    if (token == TokenType2::LPAREN) {
        token = (TokenType2)yylex();
        temp_expr7_val = expression();
        if (token != TokenType2::RPAREN) {
            error("expect ) but not");
        }
        token = (TokenType2)yylex();
    }
    else if (token == TokenType2::IDENTIFIER) {
        if (func_table.is_func(yylval.get_str())) {
            temp_expr7_val = func_call();
        }
        else {
            temp_expr7_val = yylval;
            token = (TokenType2)yylex();
        }
    }
    else if (token == TokenType2::NUMBER) {
        temp_expr7_val = yylval;
        token = (TokenType2)yylex();
    }
    return temp_expr7_val;
}

Value Parser::mul_expr(Value left_val) {
    Value mul_expr_val;
    if (token == TokenType2::MULT || token == TokenType2::DIV || token == TokenType2::MOD) {
        TokenType2 token_temp = token;
        token = (TokenType2)yylex();
        Value temp_expr6_val = temp_expr6();
        string t = new_lable();
        quaternary_table.gen(token_temp, left_val, temp_expr6_val, t);
        Value mul_left_value(t);
        mul_expr_val = mul_expr(mul_left_value);
    }
    else if (token == TokenType2::PLUS || token == TokenType2::MINUS
          || token == TokenType2::BIT_AND || token == TokenType2::BIT_OR || token == TokenType2::BIT_XOR
          || token == TokenType2::EQ || token == TokenType2::NE
          || token == TokenType2::GE || token == TokenType2::GT || token == TokenType2::LE || token == TokenType2::LT
          || token == TokenType2::RPAREN || token == TokenType2::SEMICOLON || token == TokenType2::COMMA
          || token == TokenType2::LOGICAL_AND || token == TokenType2::LOGICAL_OR) {
        mul_expr_val = left_val;
    }
    else { error("id exist 1 return mul");
    cout << "current token ex: " << (int)token << endl;
    }
    return mul_expr_val;
}

Value Parser::additive_expr(Value left_val) {
    Value additive_expr_val;
    if (token == TokenType2::PLUS || token == TokenType2::MINUS) {
        TokenType2 token_temp = token;
        token = (TokenType2)yylex();
        Value temp_expr5_val = temp_expr5();
        string t = new_lable();
        quaternary_table.gen(token_temp, left_val, temp_expr5_val, t);
        Value additive_left_value(t);
        additive_expr_val = additive_expr(additive_left_value);
    }
    else if (token == TokenType2::BIT_AND || token == TokenType2::BIT_OR || token == TokenType2::BIT_XOR
        || token == TokenType2::EQ || token == TokenType2::NE
        || token == TokenType2::GE || token == TokenType2::GT || token == TokenType2::LE || token == TokenType2::LT
        || token == TokenType2::RPAREN || token == TokenType2::SEMICOLON || token == TokenType2::COMMA
        || token == TokenType2::LOGICAL_AND || token == TokenType2::LOGICAL_OR) {
        additive_expr_val = left_val;
    }
    else { error("id exist 1 return add");
    cout << "current token ex: " << (int)token << endl;
    }
    return additive_expr_val;
}

Value Parser::relation_expr(Value left_val) {
    Value relation_expr_val;
    if (token == TokenType2::GE || token == TokenType2::GT || token == TokenType2::LE || token == TokenType2::LT) {
        TokenType2 token_temp = token;
        token = (TokenType2)yylex();
        Value temp_expr4_val = temp_expr4();
        string t = new_lable();
        quaternary_table.gen(token_temp, left_val, temp_expr4_val, t);
        Value relation_left_value(t);
        relation_expr_val = relation_expr(relation_left_value);
    }
    else if (token == TokenType2::BIT_AND || token == TokenType2::BIT_OR || token == TokenType2::BIT_XOR
        || token == TokenType2::EQ || token == TokenType2::NE
        || token == TokenType2::RPAREN || token == TokenType2::SEMICOLON || token == TokenType2::COMMA
        || token == TokenType2::LOGICAL_AND || token == TokenType2::LOGICAL_OR) {
        relation_expr_val = left_val;
    }
    else { error("id exist 1 return relation");
    cout << "current token ex: " << (int)token << endl;
    }
    return relation_expr_val;
}

Value Parser::equal_expr(Value left_val) {
    Value equal_expr_val;
    if (token == TokenType2::EQ || token == TokenType2::NE) {
        TokenType2 token_temp = token;
        token = (TokenType2)yylex();
        Value temp_expr3_val = temp_expr3();
        string t = new_lable();
        quaternary_table.gen(token_temp, left_val, temp_expr3_val, t);
        Value equal_left_value(t);
        equal_expr_val = equal_expr(equal_left_value);
    }
    else if (token == TokenType2::BIT_AND || token == TokenType2::BIT_OR || token == TokenType2::BIT_XOR
        || token == TokenType2::RPAREN || token == TokenType2::SEMICOLON || token == TokenType2::COMMA
        || token == TokenType2::LOGICAL_AND || token == TokenType2::LOGICAL_OR) {
        equal_expr_val = left_val;
    }
    else { error("id exist 1 return equal");
    cout << "current token ex: " << (int)token << endl;
    }
    return equal_expr_val;
}


Value Parser::bit_expr2(Value left_val) {
    Value bit_expr2_val;
    if (token == TokenType2::BIT_AND) {
        TokenType2 token_temp = token;
        token = (TokenType2)yylex();
        Value temp_expr2_val = temp_expr2();
        string t = new_lable();
        quaternary_table.gen(token_temp, left_val, temp_expr2_val, t);
        Value bit2_left_value(t);
        bit_expr2_val = bit_expr2(bit2_left_value);
    }
    else if (token == TokenType2::BIT_OR || token == TokenType2::BIT_XOR
        || token == TokenType2::RPAREN || token == TokenType2::SEMICOLON || token == TokenType2::COMMA
        || token == TokenType2::LOGICAL_AND || token == TokenType2::LOGICAL_OR) {
        bit_expr2_val = left_val;
    }
    else { error("id exist 1 return bit2"); 
    cout << "current token ex: " << (int)token << endl;
    }
    return bit_expr2_val;
}

Value Parser::bit_expr1(Value left_val) {
    Value bit_expr1_val;
    if (token == TokenType2::BIT_XOR) {
        TokenType2 token_temp = token;
        token = (TokenType2)yylex();
        Value temp_expr1_val = temp_expr1();
        string t = new_lable();
        quaternary_table.gen(token_temp, left_val, temp_expr1_val, t);
        Value bit1_left_value(t);
        bit_expr1_val = bit_expr1(bit1_left_value);
    }
    else if (token == TokenType2::BIT_OR
        || token == TokenType2::RPAREN || token == TokenType2::SEMICOLON || token == TokenType2::COMMA
        || token == TokenType2::LOGICAL_AND || token == TokenType2::LOGICAL_OR) {
        bit_expr1_val = left_val;
    }
    else { error("id exist 1 return bit1"); 
    cout << "current token ex: " << (int)token << endl;
    }
    return bit_expr1_val;
}

Value Parser::bit_expr0(Value left_val)
{
    Value bit_expr0_val;
    if (token == TokenType2::BIT_OR) {
        TokenType2 token_temp = token;
        token = (TokenType2)yylex();
        Value temp_expr0_val = temp_expr0();
        string t = new_lable();
        quaternary_table.gen(token_temp, left_val, temp_expr0_val, t);
        Value bit1_left_value(t);
        bit_expr0_val = bit_expr0(bit1_left_value);
    }
    else if (token == TokenType2::RPAREN || token == TokenType2::SEMICOLON || token == TokenType2::COMMA
        || token == TokenType2::LOGICAL_AND || token == TokenType2::LOGICAL_OR) {
        bit_expr0_val = left_val;
    }
    else { error("id exist 1 return bit0");
    cout << "current token ex: " << (int)token << endl;
    }
    return bit_expr0_val;
}

Value Parser::logical_or_expr(Value left_val)
{
    Value this_val;
    if (token == TokenType2::LOGICAL_AND) {
        TokenType2 token_temp = token;
        token = (TokenType2)yylex();
        Value temp_val = temp_expr02();
        string t = new_lable();
        quaternary_table.gen(token_temp, left_val, temp_val, t);
        Value left_value(t);
        this_val = logical_and_expr(left_value);
    }
    else if (token == TokenType2::RPAREN || token == TokenType2::SEMICOLON || token == TokenType2::COMMA
        || token == TokenType2::LOGICAL_OR) {
        this_val = left_val;
    }
    else { error("id exist 1 return logic_or");
    cout << "current token ex: " << (int)token << endl;
    }
    return this_val;
}

Value Parser::logical_and_expr(Value left_val)
{
    Value this_val;
    if (token == TokenType2::LOGICAL_OR) {
        TokenType2 token_temp = token;
        token = (TokenType2)yylex();
        Value temp_val = temp_expr01();
        string t = new_lable();
        quaternary_table.gen(token_temp, left_val, temp_val, t);
        Value left_value(t);
        this_val = logical_or_expr(left_value);
    }
    else if (token == TokenType2::RPAREN || token == TokenType2::SEMICOLON || token == TokenType2::COMMA) {
        this_val = left_val;
    }
    else {
        error("id exist 1 return logic_and");
        cout << "current token ex: " << (int)token << endl;
    }
    return this_val;
}

void Parser::return_statement(){
    token = (TokenType2)yylex();
    Value return_val = expression();
    string result = "return";
    quaternary_table.gen(TokenType2::RETURN, return_val, result);
}


// 简单的语法分析函数
void Parser::parse() {
    token = (TokenType2)yylex();
    s();
    //quaternary_table.print();
    //symbol_table.print();
    //func_table.print();
    //TokenType token1;
    //while ((token1 = (TokenType)yylex()) != TOKEN_EOF) {  // 调用 yylex() 获取下一个 token
    //    switch (token1) {
    //        // 关键字
    //    case INT:
    //        cout << "Token: INT\n";
    //        break;
    //    case RETURN:
    //        cout << "Token: RETURN\n";
    //        break;
    //    case MAIN:
    //        cout << "Token: MAIN\n";
    //        break;
    //    case VOID:
    //        cout << "Token: VOID\n";
    //        break;
    //    case IF:
    //        cout << "Token: IF\n";
    //        break;
    //    case ELSE:
    //        cout << "Token: ELSE\n";
    //        break;
    //    case WHILE:
    //        cout << "Token: WHILE\n";
    //        break;
    //    case CONTINUE:
    //        cout << "Token: CONTINUE\n";
    //        break;
    //    case BREAK:
    //        cout << "Token: BREAK\n";
    //        break;

    //        // 标识符和常量
    //    case IDENTIFIER:
    //        cout << "Token: IDENTIFIER, Value: " << yylval.get_str() << endl;
    //        break;
    //    case NUMBER:
    //        cout << "Token: NUMBER, Value: " << yylval.get_int() << endl;
    //        break;

    //        // 赋值操作符
    //    case ASSIGN:
    //        cout << "Token: ASSIGN\n";
    //        break;

    //        // 一元运算符
    //    case NOT:
    //        cout << "Token: NOT\n";
    //        break;
    //    case BIT_NOT:
    //        cout << "Token: BIT_NOT\n";
    //        break;

    //        // 二元运算符
    //    case PLUS:
    //        cout << "Token: PLUS\n";
    //        break;
    //    case MINUS:
    //        cout << "Token: MINUS\n";
    //        break;
    //    case MULT:
    //        cout << "Token: MULT\n";
    //        break;
    //    case DIV:
    //        cout << "Token: DIV\n";
    //        break;
    //    case MOD:
    //        cout << "Token: MOD\n";
    //        break;
    //    case LT:
    //        cout << "Token: LT\n";
    //        break;
    //    case LE:
    //        cout << "Token: LE\n";
    //        break;
    //    case GT:
    //        cout << "Token: GT\n";
    //        break;
    //    case GE:
    //        cout << "Token: GE\n";
    //        break;
    //    case EQ:
    //        cout << "Token: EQ\n";
    //        break;
    //    case NE:
    //        cout << "Token: NE\n";
    //        break;
    //    case BIT_AND:
    //        cout << "Token: BIT_AND\n";
    //        break;
    //    case BIT_OR:
    //        cout << "Token: BIT_OR\n";
    //        break;
    //    case BIT_XOR:
    //        cout << "Token: BIT_XOR\n";
    //        break;
    //    case LOGICAL_AND:
    //        cout << "Token: LOGICAL_AND\n";
    //        break;
    //    case LOGICAL_OR:
    //        cout << "Token: LOGICAL_OR\n";
    //        break;

    //        // 标点符号
    //    case SEMICOLON:
    //        cout << "Token: SEMICOLON\n";
    //        break;
    //    case LBRACE:
    //        cout << "Token: LBRACE\n";
    //        break;
    //    case RBRACE:
    //        cout << "Token: RBRACE\n";
    //        break;
    //    case LPAREN:
    //        cout << "Token: LPAREN\n";
    //        break;
    //    case RPAREN:
    //        cout << "Token: RPAREN\n";
    //        break;
    //    case COMMA:
    //        cout << "Token: COMMA\n";
    //        break;

    //        // 未知 token
    //    default:
    //        cout << "Unknown token: " << to_string(int(token1)) << endl;
    //        break;
    //    }
    //}
}
