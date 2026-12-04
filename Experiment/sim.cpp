
#include <iostream>
using namespace std;
int main() {
  int p = 17;
  int *strp = &p;
  cout << *strp + 3;
}