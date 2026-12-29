#include <stdint.h>

extern int exit(int code);
extern int fork();
extern int read(int fd, void* buf, unsigned size);
extern int write(int fd, void* buf, unsigned size);
extern int execve(const void* bytecode, unsigned size);

unsigned strlen(const char* str) {
  unsigned size = 0;
  while (str[size] != 0)
    ++size;
  return size;
}

int main() {
  const char* str = "Welcome from C user program\n";
  write(0, str, strlen(str));
  exit(0);
}