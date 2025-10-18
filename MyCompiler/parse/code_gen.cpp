#include "code_gen.h"

void CodeGenerator::gen_dst_code() {
	cout << ".intel_syntax noprefix" << endl;
	cout << ".extern printf" << endl;
	cout << ".data" << endl;
	cout << "format_str:" << endl;
	cout << ".asciz \"%d\\n\"" << endl;
	cout << ".text" << endl;
	for (index = 0; index < quaternary_table.size(); index++) {
		Quaternary curr_quaternary = quaternary_table.get(index);
		//cout << "quaternary " << index << ":" << endl;
		TokenType2 op = curr_quaternary.op;
		switch (op)
		{
		case TokenType2::PUSH_ARG:
			gen_push_arg_code(curr_quaternary);
			break;
		case TokenType2::FUNC_DEFINE:
			gen_func_define_code(curr_quaternary);
			break;
		case TokenType2::JUMP_LABLE:
			gen_jump_label_code(curr_quaternary);
			break;
		case TokenType2::JMP:
			gen_jmp_code(curr_quaternary);
			break;
		case TokenType2::JZ:
			gen_jz_code(curr_quaternary);
			break;
		case TokenType2::PLUS:
		case TokenType2::MULT:
		case TokenType2::DIV:
		case TokenType2::MOD:
		case TokenType2::LT:
		case TokenType2::LE:
		case TokenType2::GT:
		case TokenType2::GE:
		case TokenType2::EQ:
		case TokenType2::NE:
		case TokenType2::BIT_AND:
		case TokenType2::BIT_OR:
		case TokenType2::BIT_XOR:
		case TokenType2::LOGICAL_AND:
		case TokenType2::LOGICAL_OR:
			gen_expression_code(curr_quaternary);
			break;
		case TokenType2::NOT:
		case TokenType2::BIT_NOT:
		case TokenType2::MINUS:
			gen_single_expr_code(curr_quaternary);
			break;
		case TokenType2::ASSIGN:
			gen_assign_code(curr_quaternary);
			break;
		case TokenType2::RETURN:
			gen_return_code(curr_quaternary);
			break;
		case TokenType2::FUNC_CALL:
			gen_func_call_code(curr_quaternary);
			break;
		default:
			break;
		}
	}
}

void CodeGenerator::get_one_arg_to_reg(Value arg, string dst_reg)
{
	if (arg.is_int()) {
		cout << "mov " << dst_reg << ", " << arg.get_int() << endl;
	}
	else {
		if (is_in_func) {
			SymbolAttribute* attr = func_table.get_sym_attr(func_id,arg.get_str());
			if (attr != nullptr) {
				if (attr->is_arg) {
					cout << "mov " << dst_reg << ", DWORD PTR[ebp+" << attr->offset + 8 << "]" << endl;
				}
				else {
					cout << "mov " << dst_reg << ", DWORD PTR[ebp-" << attr->offset + 4 << "]" << endl;
				}
			}
			else {
				cout << "pop " << dst_reg << endl;
			}
		}
		else {
			SymbolAttribute* attr = symbol_table.lookupSymbol(arg.get_str());
			if (attr != nullptr) {
				cout << "mov " << dst_reg << ", DWORD PTR[ebp-" << attr->offset + 4 << "]" << endl;
			}
			else {
				cout << "pop " << dst_reg << endl;
			}
		}
	}
}

void CodeGenerator::gen_push_arg_code(const Quaternary& curr_quaternary)
{
	push_quaternary_table.push_back(curr_quaternary);
}

void CodeGenerator::gen_jump_label_code(const Quaternary& curr_quaternary)
{
	string dst_label = curr_quaternary.result;
	cout << dst_label << ":" << endl;
}

void CodeGenerator::gen_jmp_code(const Quaternary& curr_quaternary)
{
	string dst_label = curr_quaternary.result;
	cout << "jmp " << dst_label << endl;
}

void CodeGenerator::gen_jz_code(const Quaternary& curr_quaternary)
{
	Value test_arg = curr_quaternary.arg1;
	string dst_label = curr_quaternary.result;
	get_one_arg_to_reg(test_arg,"eax");
	cout << "test eax, eax" << endl;
	cout << "jz " << dst_label << endl;
}

void CodeGenerator::gen_func_define_code(const Quaternary& curr_quaternary)
{
	string func_name = curr_quaternary.result;
	func_id = func_name;
	if (func_name == "main") {
		is_in_func = false;
	}
	else {
		is_in_func = true;
	}
	cout << ".global " << func_name << endl;
	cout << func_name << ":" << endl;
	cout << "push ebp" << endl;
	cout << "mov ebp, esp" << endl;
	cout << "sub esp, 0x100" << endl;
}

void CodeGenerator::gen_single_expr_code(const Quaternary& curr_quaternary)
{
	TokenType2 op = curr_quaternary.op;
	Value arg1 = curr_quaternary.arg1;
	Value arg2 = curr_quaternary.arg2;
	string result = curr_quaternary.result;
	if (op == TokenType2::MINUS) {
		if (!arg2.is_empty()) {
			if (is_in_func) {
				int offset1 = func_table.get_sym_offset(func_id, arg1.get_str());
				int offset2 = func_table.get_sym_offset(func_id, arg2.get_str());
				if (offset1 == -1 && offset2 == -1 
					&& !arg1.is_int() && !arg2.is_int()) {
					//如果两个都是语义处理生成的临时变量，
					//那么参数2在栈顶，参数1在次栈顶
					//先加载参数2到ebx
					get_one_arg_to_reg(arg2, "ebx");
					get_one_arg_to_reg(arg1, "eax");
				}
				else {
					get_one_arg_to_reg(arg1, "eax");
					get_one_arg_to_reg(arg2, "ebx");
				}
			}
			else {
				SymbolAttribute* attr1 = symbol_table.lookupSymbol(arg1.get_str());
				SymbolAttribute* attr2 = symbol_table.lookupSymbol(arg2.get_str());
				if (attr1 == nullptr && attr2 == nullptr
					&& !arg1.is_int() && !arg2.is_int()) {
					get_one_arg_to_reg(arg2, "ebx");
					get_one_arg_to_reg(arg1, "eax");
				}
				else {
					get_one_arg_to_reg(arg1, "eax");
					get_one_arg_to_reg(arg2, "ebx");
				}
			}
		}
		else {
			cout << "mov eax, 0" << endl;
			get_one_arg_to_reg(arg1, "ebx");
		}
		cout << "sub eax, ebx" << endl;
		cout << "push eax" << endl;
	}
	else if (op == TokenType2::NOT) {
		get_one_arg_to_reg(arg1, "eax");
		cout << "test eax, eax" << endl;
		cout << "setz bl" << endl;
		cout << "movzx ebx, bl" << endl;
		cout << "push ebx" << endl;
	}
	else if (op == TokenType2::BIT_NOT) {
		get_one_arg_to_reg(arg1, "eax");
		cout << "not eax" << endl;
		cout << "push eax" << endl;
	}
}

void CodeGenerator::gen_assign_code(const Quaternary& curr_quaternary)
{
	Value arg1 = curr_quaternary.arg1;
	string result = curr_quaternary.result;
	SymbolAttribute* result_attr;
	if (is_in_func) {
		result_attr = func_table.get_sym_attr(func_id, result);
	}
	else {
		result_attr = symbol_table.lookupSymbol(result);
	}
	get_one_arg_to_reg(arg1, "eax");
	if (result_attr != nullptr) {
		if (result_attr->is_arg) {
			string result_addr = "[ebp+" + to_string(result_attr->offset + 8) + "]";
			cout << "mov DWORD PTR" << result_addr << ", eax" << endl;
		}
		else {
			string result_addr = "[ebp-" + to_string(result_attr->offset + 4) + "]";
			cout << "mov DWORD PTR" << result_addr << ", eax" << endl;
		}
	}
	//SymbolAttribute* arg1_attr = symbol_table.lookupSymbol(arg1.get_str());
	//if (result_attr != nullptr) {
	//	string result_addr = "[ebp-" + to_string(result_attr->offset + 4) + "]";
	//	if (arg1.is_int()) {
	//		cout << "mov DWORD PTR " << result_addr << ", " << to_string(arg1.get_int()) << endl;
	//	}
	//	else if (!arg1.is_int() && arg1_attr != nullptr) {
	//		string arg1_addr = "[ebp-" + to_string(arg1_attr->offset + 4) + "]";
	//		cout << "mov eax, " << arg1_addr << endl;
	//		cout << "mov DWORD PTR" << result_addr << ", eax" << endl;
	//	}
	//	else {
	//		cout << "pop eax" << endl;
	//		cout << "mov DWORD PTR" << result_addr << ", eax" << endl;
	//	}	
	//}
	//if (arg1.is_int()) {
	//	result_reg = reg_manager.get_reg(result, true, "");
	//	string offset_addr = "[ebp-" + to_string(symbol_table.lookupSymbol(result)->offset + 4) + "]";
	//	cout << "mov " << result_reg << ", " << to_string(arg1.get_int()) << endl;
	//	cout << "mov DWORD PTR " << offset_addr << ", " << result_reg << endl;
	//	reg_manager.set_reg_descriptor_only(getRegisterFromString(result_reg), result);
	//	reg_manager.set_addr_descriptor_only(result, result_reg);
	//	reg_manager.delete_addr_except_sym(result_reg, result);
	//	reg_manager.delete_sym_except_addr(result, result_reg);
	//}
	//else {
	//	//result和arg1用一个寄存器
	//	string arg1_reg = load_arg_to_reg(arg1, "");
	//	result_reg = arg1_reg;
	//	reg_manager.set_reg_descriptor_add(getRegisterFromString(result_reg), result);
	//	reg_manager.set_addr_descriptor_only(result, result_reg);
	//	reg_manager.delete_addr_except_sym(result_reg, result);
	//	reg_manager.delete_sym_except_addr(result, result_reg);
	//	SymbolAttribute* attr = symbol_table.lookupSymbol(result);
	//	if (attr != nullptr) {
	//		string offset_addr = "[ebp-" + to_string(attr->offset + 4) + "]";
	//		cout << "mov DWORD PTR " << offset_addr << ", " << result_reg << endl;
	//	}
	//}
	return;
}

void CodeGenerator::gen_expression_code(const Quaternary& curr_quaternary)
{
	TokenType2 op = curr_quaternary.op;
	Value arg1 = curr_quaternary.arg1;
	Value arg2 = curr_quaternary.arg2;
	if (is_in_func) {
		int offset1 = func_table.get_sym_offset(func_id, arg1.get_str());
		int offset2 = func_table.get_sym_offset(func_id, arg2.get_str());
		if (offset1 == -1 && offset2 == -1
			&& !arg1.is_int() && !arg2.is_int()) {
			//如果两个都是语义处理生成的临时变量，
			//那么参数2在栈顶，参数1在次栈顶
			//先加载参数2到ebx
			get_one_arg_to_reg(arg2, "ebx");
			get_one_arg_to_reg(arg1, "eax");
		}
		else {
			get_one_arg_to_reg(arg1, "eax");
			get_one_arg_to_reg(arg2, "ebx");
		}
	}
	else {
		SymbolAttribute* attr1 = symbol_table.lookupSymbol(arg1.get_str());
		SymbolAttribute* attr2 = symbol_table.lookupSymbol(arg2.get_str());
		if (attr1 == nullptr && attr2 == nullptr
			&& !arg1.is_int() && !arg2.is_int()) {
			get_one_arg_to_reg(arg2, "ebx");
			get_one_arg_to_reg(arg1, "eax");
		}
		else {
			get_one_arg_to_reg(arg1, "eax");
			get_one_arg_to_reg(arg2, "ebx");
		}
	}
	//准备两个运算数
	//string arg1_str, arg2_str;
	//SymbolAttribute* arg1_attr = symbol_table.lookupSymbol(arg1.get_str());
	//SymbolAttribute* arg2_attr = symbol_table.lookupSymbol(arg2.get_str());
	//if (arg1_attr != nullptr) {
	//	arg1_str = "DWORD PTR[ebp-" + to_string(arg1_attr->offset + 4) + "]";
	//	cout << "mov eax, " << arg1_str << endl;
	//}
	//else {
	//	if (arg1.is_int()) {
	//		arg1_str = to_string(arg1.get_int());
	//		cout << "mov eax, " << arg1_str << endl;
	//	}
	//	else if(!arg2.is_int() && arg2_attr == nullptr){
	//		cout << "pop ebx" << endl;
	//	}
	//	else {
	//		cout << "pop eax" << endl;
	//	}
	//}
	//if (arg2_attr != nullptr) {
	//	arg2_str = "DWORD PTR[ebp-" + to_string(arg2_attr->offset + 4) + "]";
	//	cout << "mov ebx, " << arg2_str << endl;
	//}
	//else {
	//	if (arg2.is_int()) {
	//		arg2_str = to_string(arg2.get_int());
	//		cout << "mov ebx, " << arg2_str << endl;
	//	}
	//	else if(!arg1.is_int() && arg1_attr == nullptr){
	//		cout << "pop eax" << endl;
	//	}
	//	else {
	//		cout << "pop ebx" << endl;
	//	}
	//}
	switch (op)
	{
	case TokenType2::PLUS: {
		cout << "add eax, ebx" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::MULT: {
		cout << "imul eax, ebx" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::DIV: {
		cout << "cdq" << endl;
		cout << "idiv ebx" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::MOD: {
		cout << "cdq" << endl;
		cout << "idiv ebx" << endl;
		cout << "push edx" << endl;
		break;
	}
	case TokenType2::LT: {
		cout << "cmp eax, ebx" << endl;
		cout << "setl al" << endl;
		cout << "movzx eax, al" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::LE: {
		cout << "cmp eax, ebx" << endl;
		cout << "setle al" << endl;
		cout << "movzx eax, al" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::GT: {
		cout << "cmp eax, ebx" << endl;
		cout << "setg al" << endl;
		cout << "movzx eax, al" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::GE: {
		cout << "cmp eax, ebx" << endl;
		cout << "setge al" << endl;
		cout << "movzx eax, al" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::EQ: {
		cout << "cmp eax, ebx" << endl;
		cout << "sete al" << endl;
		cout << "movzx eax, al" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::NE: {
		cout << "cmp eax, ebx" << endl;
		cout << "setne al" << endl;
		cout << "movzx eax, al" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::BIT_AND: {
		cout << "and eax, ebx" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::BIT_OR: {
		cout << "or eax, ebx" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::BIT_XOR: {
		cout << "xor eax, ebx" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::LOGICAL_AND: {
		cout << "test eax, eax" << endl;
		cout << "setnz al" << endl;
		cout << "test ebx, ebx" << endl;
		cout << "setnz dl" << endl;
		cout << "and al, dl" << endl;
		cout << "movzx eax, al" << endl;
		cout << "push eax" << endl;
		break;
	}
	case TokenType2::LOGICAL_OR: {
		cout << "test eax, eax" << endl;
		cout << "setnz al" << endl;
		cout << "test ebx, ebx" << endl;
		cout << "setnz dl" << endl;
		cout << "or al, dl" << endl;
		cout << "movzx eax, al" << endl;
		cout << "push eax" << endl;
		break;
	}
	default:
		break;
	}
}

void CodeGenerator::gen_return_code(const Quaternary& curr_quaternary)
{
	Value return_arg = curr_quaternary.arg1;
	get_one_arg_to_reg(return_arg, "eax");
	//if (return_arg.is_int()) {
	//	cout << "mov eax, " << to_string(return_arg.get_int()) << endl;
	//}
	//else {
	//	string ret_str = return_arg.get_str();
	//	if (is_in_func) {
	//		int offset = func_table.get_sym_offset(func_id, ret_str);
	//		if (offset != -1) {
	//			cout << "mov eax, DWORD PTR[ebp-" << offset + 4 << "]" << endl;
	//		}
	//		else {
	//			cout << "pop eax" << endl;
	//		}
	//	}
	//	else {
	//		SymbolAttribute* attr = symbol_table.lookupSymbol(ret_str);
	//		if (attr != nullptr) {
	//			int offset = attr->offset;
	//			cout << "mov eax, DWORD PTR[ebp-" << offset + 4 << "]" << endl;
	//		}
	//		else {
	//			cout << "pop eax" << endl;
	//		}
	//	}
	//}
	cout << "leave" << endl;
	cout << "ret" << endl;
}

void CodeGenerator::gen_func_call_code(const Quaternary& curr_quaternary)
{
	Value arg_num = curr_quaternary.arg1;
	Value return_addr = curr_quaternary.arg2;
	string func_name = curr_quaternary.result;
	if (func_name == "println_int") {
		Quaternary push_quaternary = quaternary_table.get(index - 1);
		Value arg1 = push_quaternary.arg1;
		get_one_arg_to_reg(arg1, "eax");
		cout << "push eax" << endl;
		cout << "push offset format_str" << endl;
		cout << "call printf" << endl;
		cout << "add esp, 8" << endl;
	}
	else {
		if (arg_num.get_int() == 1) {
			Quaternary push_arg1 = quaternary_table.get(index - 1);
			Value arg1 = push_arg1.arg1;
			get_one_arg_to_reg(arg1,"eax");
			cout << "push eax" << endl;
		}
		else if (arg_num.get_int() == 2) {
			//cout << "address push" << endl;
			//cout << "push_quaternary_table" << endl;
			//for (size_t i = 0; i < push_quaternary_table.size(); ++i) {
			//	Quaternary q = push_quaternary_table[i];
			//	std::cout << i << ": (" << (int)q.op << ", ";

			//	if (q.arg1.is_int()) cout << q.arg1.get_int();
			//	else cout << q.arg1.get_str();

			//	std::cout << ", ";

			//	if (q.arg2.is_int()) cout << q.arg2.get_int();
			//	else cout << q.arg2.get_str();

			//	std::cout << ", " << q.result << ")\n";
			//}
			Quaternary push_arg2 = push_quaternary_table[1];
			Value arg2 = push_arg2.arg1;
			get_one_arg_to_reg(arg2, "ebx");
			Quaternary push_arg1 = push_quaternary_table[0];
			Value arg1 = push_arg1.arg1;
			get_one_arg_to_reg(arg1, "eax");
			cout << "push ebx" << endl; //参数逆序入栈
			cout << "push eax" << endl;	
		}
		cout << "call " << func_name << endl;
		cout << "add esp, " << arg_num.get_int() * 4 << endl;
	}
	cout << "push eax" << endl;
	push_quaternary_table.clear();
}


