#pragma once
#include <string>
#include <vector>

struct RedirectInfo {
  bool isOutRedirect = false;
  bool isAppending = false;
  std::string outRedirectFile;
  bool isInRedirect = false;
  std::string inRedirectFile;
};
RedirectInfo extract_redirects(std::vector<std::string> &args);
void apply_redirect(const RedirectInfo &redirect);
