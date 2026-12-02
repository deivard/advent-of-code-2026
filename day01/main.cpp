#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

int main(int argc, char* argv[]) {
  std::ifstream in(argv[1]);
  std::string line_str;
  std::unordered_map<int, int> map;
  // Read the lines and store frequency in a hash map
  while (getline(in, line_str)) {
    int line = std::stoi(line_str);
    map[line] = map[line] ? ++map[line] : 1;
  }

  // Create a vector and insert the items sorted based on value
  std::vector<std::pair<int, int>> pairs;
  pairs.reserve(map.size());
  std::cout << "Before sorted insert: " << std::endl;
  for (auto& it : map) {
    std::cout << it.first << " " << it.second << std::endl;
    auto pos = std::lower_bound(pairs.begin(), pairs.end(), it,
                                [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
                                  return a.second > b.second;
                                });
    pairs.insert(pos, it);
  }

  // Debug print
  std::cout << "After sorted insert: " << std::endl;
  for (auto& p : pairs) {
    std::cout << p.first << " " << p.second << std::endl;
  }

  // Calculate answers
  int p1_answer = pairs[0].first * pairs[1].first * pairs[2].first;
  size_t size = pairs.size();
  int p2_answer = pairs[size - 1].first * pairs[size - 2].first * pairs[size - 3].first;

  std::cout << "P1 answer: " << p1_answer << std::endl;
  std::cout << "P2 answer: " << p2_answer << std::endl;

  return 0;
}
