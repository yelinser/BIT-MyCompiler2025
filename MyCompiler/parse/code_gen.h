#pragma once
#include "parse.h"
#include <unordered_set>
#include <regex>

class CodeGenerator {
private:
    bool is_in_func;
    string func_id;
    int index;
    vector<Quaternary> push_quaternary_table;
public:
	void gen_dst_code();
    void get_one_arg_to_reg(Value arg,string dst_reg);
    void gen_push_arg_code(const Quaternary& curr_quaternary);
    void gen_jump_label_code(const Quaternary& curr_quaternary);
    void gen_jmp_code(const Quaternary& curr_quaternary);
    void gen_jz_code(const Quaternary& curr_quaternary);
    void gen_func_define_code(const Quaternary& curr_quaternary);
    void gen_single_expr_code(const Quaternary& curr_quaternary);
    void gen_assign_code(const Quaternary& curr_quaternary);
    void gen_expression_code(const Quaternary& curr_quaternary);
    void gen_return_code(const Quaternary& curr_quaternary);
    void gen_func_call_code(const Quaternary& curr_quaternary);
};