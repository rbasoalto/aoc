#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char** argv) {
  std::istream* input = &std::cin;
  if (argc > 1) {
    input = new std::fstream(argv[1]);
  }

  int nshapes = 0;
  std::string line;
  while (std::getline(*input, line)) {
    if (!line.ends_with(':'))  // not a shape, starting with trees now
      break;
    ++nshapes;
    for (int i = 0; i < 4; ++i) {  // 3 lines for the shape, one for empty line
      std::getline(*input, line);
    }
  }

  int areas_that_fit = 0;

  do {
    std::stringstream ss(line);

    int h, w;
    char c;
    ss >> h >> c >> w >> c;
    int total_count = 0;
    for (int i = 0; i < nshapes; ++i) {
      int count;
      ss >> count;
      total_count += count;
    }

    if (total_count <= (h / 3) * (w / 3)) {
      ++areas_that_fit;
    }

  } while (std::getline(*input, line));

  std::cout << areas_that_fit << std::endl;

  if (argc > 1) {
    delete input;
  }
}
