#include "launch.h"
#include "redirect.h"
#include <cstdio>  // perror
#include <cstdlib> // exit, EXIT_FAILURE
#include <string>
#include <sys/wait.h> // waitpid, WIFEXITED 等宏
#include <unistd.h>   // fork, execvp

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// jee_launch —— 启动子进程执行命令
// ps: POSIX规范下，fork当前进程，exec替换fork进程为目标进程
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int jee_launch(std::vector<std::string> &args, RedirectInfo redirectInfo) {
  // 1. 把 vector<string> 转成 execvp 需要的 char*[]
  std::vector<char *> c_args;
  for (auto &s : args) {
    c_args.push_back(s.data()); // data() 返回字符串的 char* 形式
  }
  c_args.push_back(nullptr); // execvp 要求数组以 nullptr 结尾

  pid_t pid = fork();
  switch (pid) {
  case -1:
    // fork 失败
    perror("jee");
    break;
  case 0:
    // 子进程（fork 在子进程里返回 0）

    // 1. 应用重定向
    apply_redirect(redirectInfo);
    // 2. 使用exec将当前进程替换为命令进程
    if (execvp(c_args[0], c_args.data()) == -1) {
      perror("jee");
    }
    exit(EXIT_FAILURE);
    break;
  default:
    // 父进程（fork 在父进程里返回子进程的正数 PID）
    // 使用wait监控子进程，以便后续响应子进程状态
    int status;
    pid_t wpid;
    do {
      wpid = waitpid(pid, &status, WUNTRACED);
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    break;
  }

  return 1;
}
