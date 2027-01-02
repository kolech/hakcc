#include "builtin_tokens.hpp"
#include "exceptions.hpp"
#include "lexer.hpp"
#include <cerrno>
#include <cstdio>
#include <iostream>
#include <iterator>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {

bool preprocess(const char* source_path, std::string& output) {
  int pipe_fds[2];
  if (pipe(pipe_fds) == -1) {
    return false;
  }

  const pid_t child = fork();
  if (child == -1) {
    close(pipe_fds[0]);
    close(pipe_fds[1]);
    return false;
  }

  if (child == 0) {
    close(pipe_fds[0]);
    if (dup2(pipe_fds[1], STDOUT_FILENO) == -1) {
      _exit(127);
    }
    close(pipe_fds[1]);

    char* const args[] = {const_cast<char*>("gcc"), const_cast<char*>("-E"), const_cast<char*>("-P"),
                          const_cast<char*>(source_path), nullptr};
    execvp(args[0], args);
    std::perror("gcc");
    _exit(127);
  }

  close(pipe_fds[1]);
  char buffer[4096];
  bool read_ok = true;
  for (;;) {
    const ssize_t count = read(pipe_fds[0], buffer, sizeof(buffer));
    if (count > 0) {
      output.append(buffer, static_cast<std::size_t>(count));
    } else if (count == 0) {
      break;
    } else if (errno != EINTR) {
      read_ok = false;
      break;
    }
  }
  close(pipe_fds[0]);

  int status = 0;
  while (waitpid(child, &status, 0) == -1) {
    if (errno != EINTR) {
      return false;
    }
  }

  return read_ok && WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

} // namespace

int main(int argc, char* argv[]) {
  if (argc < 2) {
    return 1;
  }

  std::string input;
  if (!preprocess(argv[argc - 1], input)) {
    return 1;
  }

  std::vector<hakcc::details::Token> tokens;
  hakcc::details::BuiltInTokens builtinTokens;
  try {
    hakcc::details::tokenize(builtinTokens, input.begin(), input.end(), std::back_inserter(tokens));
  } catch (const hakcc::details::InvalidToken& error) {
    std::cerr << error.what() << " at position " << error.position() << '\n';
    return 1;
  }
  return 0;
}