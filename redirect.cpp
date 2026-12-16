#include "redirect.h"
#include <cstdio>   // perror
#include <fcntl.h>  // open, O_WRONLY, O_CREAT 等标志位
#include <unistd.h> // dup2, close, STDOUT_FILENO 等
#include <vector>
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// extract_redirects —— 重定向参数解析
// ps: 多个输出重定向或多个输入重定向，最右边的重定向符号生效
// ps2：使用while不使用for遍历，因为中间会摘除一些元素，使用for要计算下标有点麻烦
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
RedirectInfo extract_redirects(std::vector<std::string> &args) {
  RedirectInfo info; // 创建一个局部的结构体变量

  size_t i = 0;
  while (i < args.size()) {
    if (args[i] == ">>" && i + 1 < args.size()) {
      info.isOutRedirect = true;
      info.isAppending = true;
      info.outRedirectFile = args[i + 1];
      args.erase(args.begin() + i,
                 args.begin() + i + 2); // 从参数中摘除重定向符号和重定向目标
      // 不自增 i！因为删除之后，原来 i+2 位置的元素现在挪到了
      // i，需要继续从这个位置检查
    } else if (args[i] == ">" && i + 1 < args.size()) {
      info.isOutRedirect = true;
      info.isAppending = false;
      info.outRedirectFile = args[i + 1];
      args.erase(args.begin() + i, args.begin() + i + 2);
    } else if (args[i] == "<" && i + 1 < args.size()) {
      info.isInRedirect = true;
      info.inRedirectFile = args[i + 1];
      args.erase(args.begin() + i, args.begin() + i + 2);
    } else {
      i++;
    }
  }

  return info; // 把整个结构体变量返回出去
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// apply_redirect —— 应用重定向
// ps: 本质是修改当前标准输入、标准输出流
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void apply_redirect(const RedirectInfo &redirect) {
  // 处理输出重定向（> 或 >>）
  if (redirect.isOutRedirect) {
    int flags = O_WRONLY | O_CREAT;
    flags |= redirect.isAppending ? O_APPEND : O_TRUNC;

    int fd = open(redirect.outRedirectFile.c_str(), flags, 0644);
    if (fd == -1) {
      perror("jee: open (out)");
      exit(EXIT_FAILURE); // 子进程里打开失败，直接退出，别继续往下走
    }
    if (dup2(fd, STDOUT_FILENO) == -1) {
      perror("jee: dup2 (out)");
      exit(EXIT_FAILURE);
    }
    close(fd); // dup2 之后，这个多余的 fd 可以关掉了
  }

  // 处理输入重定向（<）
  if (redirect.isInRedirect) {
    int fd = open(redirect.inRedirectFile.c_str(), O_RDONLY);
    if (fd == -1) {
      perror("jee: open (in)");
      exit(EXIT_FAILURE);
    }
    if (dup2(fd, STDIN_FILENO) == -1) {
      perror("jee: dup2 (in)");
      exit(EXIT_FAILURE);
    }
    close(fd);
  }
}
