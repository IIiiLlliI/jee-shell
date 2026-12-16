#pragma once
#include <map>
#include <string>
#include <vector>

// 函数类型，为命令字典command提供泛型定义
using builtin_func = int (*)(std::vector<std::string> &);
extern std::map<std::string, builtin_func> command;

int jee_cd(std::vector<std::string> &args);
int jee_help(std::vector<std::string> &args);
int jee_exit(std::vector<std::string> &args);
