#include "command.h"
#include "launch.h"
#include "redirect.h"
#include <cstdlib>
#include <iostream>
#include <string>
#include <unistd.h>
#include <vector>

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// jee_read_line —— 读取标准输入单行文本
// ps: 如果是早期C语言，需要考虑用户输入内容是否超出预分配的界限
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
std::string jee_read_line() {
  std::string line;

  if (!std::getline(std::cin, line)) {
    // 读取失败：可能是 EOF，也可能是其他错误
    if (std::cin.eof()) {
      std::exit(EXIT_SUCCESS);
    } else {
      std::cerr << "readline error\n";
      std::exit(EXIT_FAILURE);
    }
  }
  return line;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// jee_split_line —— 分隔用户输入中的命令和参数
// TODO: 目前是按空格分隔命令和参数（简化设计）,后续考虑按引号分隔参数
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// std::vector<std::string> jee_split_line(const std::string &line) {
//   std::vector<std::string> tokens;
//   std::string word;
//   // 字符串包装为标准输入
//   std::istringstream iss(line);
//   // 输入流 >> 遇到空白字符会自动分隔
//   while (iss >> word) {
//     tokens.push_back(word);
//   }
//   return tokens;
// }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// jee_split_line —— 分隔用户输入中的命令和参数
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
std::vector<std::string> jee_split_line(const std::string &line) {
  std::vector<std::string> args;
  std::string current; // 正在构建的当前 args
  bool in_quotes = false;

  for (char c : line) {
    if (c == '"') {
      in_quotes = !in_quotes; // 翻转状态，引号本身不加入 current
    } else if (c == ' ' && !in_quotes) {
      // 不在引号内的空格：是分隔符
      if (!current.empty()) {
        args.push_back(current);
        current.clear();
      }
    } else {
      current += c; // 普通字符，或者引号内的空格
    }
  }

  if (!current.empty()) {
    args.push_back(current); // 最后一个参数入队
  }
  return args;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// jee_execute —— 执行指令
// ps: shell内置一部分命令，shell之外的命令，通过jee_launch启动子进程执行
//     之所以要内置命令，是因为部分命令会改动当前shell进程的属性，例如cd，会改变当前进程的目录
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool jee_execute(std::vector<std::string> args) {
  // 调试，打印args中的参数
  // for (const auto &arg : args) {
  //   std::cout << arg << std::endl;
  // }
  RedirectInfo redirectInfo = extract_redirects(args);

  if (args.size() == 0) {
    return 1;
  }
  // 遍历内建命令字典，如果有则执行
  for (const auto &cmd : command) {
    if (args[0] == cmd.first) {
      apply_redirect(redirectInfo);
      return cmd.second(args);
    }
  }
  return jee_launch(args, redirectInfo);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// jee_loop —— 主循环
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
std::string get_cwd() {
  char *buf = getcwd(nullptr, 0); // 传 nullptr, 0，表示让系统自己分配合适大小
  if (buf == nullptr) {
    perror("getcwd");
    return "";
  }
  std::string result(buf);
  free(buf); // getcwd 内部是用 malloc 分配的，用完必须手动 free
  return result;
}

void jee_loop() {
  std::string line;
  std::vector<std::string> args;
  int status;

  do {
    // 1. 打印每行基础提示符
    std::cout << "jee-shell =w= " << get_cwd() << ">";
    // 2. 读取输入
    line = jee_read_line();
    // 3. 分隔参数
    args = jee_split_line(line);
    // 4. 执行指令，指令返回0即停止主循环
    status = jee_execute(args);
  } while (status);
}

int main(int argc, char **argv) {
  // 加载配置文件

  // 执行主循环
  jee_loop();

  // 主循环结束后收尾工作

  return EXIT_SUCCESS;
}
