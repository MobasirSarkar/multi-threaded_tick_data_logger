#include "./queue.cpp"
#include <ctime>
#include <iostream>
#include <ostream>
#include <thread>

int main() {
  std::thread pt(producer);
  std::thread ct(consumer);
  std::thread ctj(consumerJson);
  pt.join();
  ct.join();
  ctj.join();
  std::cout << "finished" << std::endl;
  return 0;
}
