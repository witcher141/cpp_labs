#include "io.h"
#include "util.h"
#include "algorithm.h"
// void foo();  // Для undefined reference
int main() {
  int a = doComputation(5, 7.0);
  int b = 5;
  max(a, b);
  logDebug('!');
  // foo(); // Для undefined reference
}
