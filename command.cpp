#include "command.h"
#include <iostream>
#include <map>
#include <string>
#include <unistd.h>
#include <vector>

// 命令数组
std::map<std::string, builtin_func> command = {
    {"cd", jee_cd}, {"help", jee_help}, {"exit", jee_exit}};

int jee_cd(std::vector<std::string> &args) {
  if (args.size() < 2) {
    std::cerr << "jee: expected argument to \"cd\"" << std::endl;
  } else {
    if (chdir(args[1].c_str()) != 0) {
      perror("jee");
    }
  }
  return 1;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// jee_help —— 帮助命令
// 1 参数：打印所有命令
// 2 参数：打印 对应命令 的帮助文档
// n 参数：打印 help 的帮助文档
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int jee_help(std::vector<std::string> &args) {
  if (args.size() == 1) {
    std::cout << "jee-shell 帮助文档" << std::endl;
    std::cout << "help [命令]" << std::endl;
    std::cout << "     [命令] - 提供该命令的帮助信息" << std::endl;

    for (const auto &cmd : command) {
      std::cout << cmd.first << "\t" << "帮助文档" << std::endl;
    }
  } else if (args.size() == 2) {
    std::cout << args[1] << ":帮助文档" << std::endl;
  } else {
    std::cout << "help" << ":帮助文档" << std::endl;
  }
  return 1;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// jee_exit —— 退出命令
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int jee_exit(std::vector<std::string> &args) { return 0; }
