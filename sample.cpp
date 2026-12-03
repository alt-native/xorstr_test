
#include <stdio.h>
#include <string>

//#include "xorstr.h"
#include "logger.hpp"
#include "sysutil.hpp"

int main() 
{
    printf("Hello, World!\n");

    std::string exe_name = sysutil::get_executable_name();

    logger myLogger(exe_name + ".log");

    // xorstr公式サンプルコード
    // https://github.com/qis/xorstr/tree/master
    //const std::string str = xorstr("xorstr_test_verify_error"); 
    // これだと暗号化されない（最適化で消えるけど）

    //2026/12/2 検証コード
    //const std::string str1 = "xorstr_";
    //const std::string str2 = "test_verify_error";
    //std::string str3 = str1 + str2;
    //const std::string str = xorstr(str3.c_str());

    // geminiの自作サンプルコード
    std::string str5 =UTIL_XORSTR("xorstr_test_verify_error");


    myLogger.log(" DBG: str=" + str5);

    //std::cout << str << std::endl;

    return 0;
}
