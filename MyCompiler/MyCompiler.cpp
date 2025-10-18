// MyCompiler.cpp: 定义应用程序的入口点。
//

#include "MyCompiler.h"
#include "parse/parse.h"
#include "parse/code_gen.h"

extern FILE* yyin;

using namespace std;


int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // 打开输入文件
    FILE* input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Unable to open file");
        return 1;
    }
    //std::ifstream file(argv[1]);
    //std::string line;
    //while (std::getline(file, line)) {
    //    std::cout << line << std::endl;
    //}

    // 将 yyin 设置为输入文件
    yyin = input_file;
    Parser parser;

    parser.parse();

    CodeGenerator code_generator;

    code_generator.gen_dst_code();

    // 关闭文件
    fclose(input_file);

    return 0;
}
