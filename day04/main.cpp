#include <assert.h>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <numeric>
#include <set>
#include <vector>

std::vector<std::pair<char, int>> get_char_positions(std::string barcode) {
  std::vector<std::pair<char, int>> char_positions;
  for (int i = 0; i < barcode.size(); ++i) {
    char c = barcode[i];
    if (c != '?') {
      char_positions.push_back({c, i});  //
    }
  }
#ifdef DEBUG
  std::cout << "\n----------\n" << barcode << "\n";
  for (auto& item : char_positions) {
    std::cout << item.first << ": " << item.second << std::endl;
  }
#endif  // DEBUG
  return char_positions;
}

int get_unique_chars(std::string barcode) {
  std::set<char> uniques = std::set<char>(barcode.begin(), barcode.end());
  return barcode.find('?') == std::string::npos ? uniques.size() : uniques.size() - 1;
}

std::string get_shortest_instruction(std::string incomplete_barcode) {
  std::vector<std::pair<char, int>> char_positions = get_char_positions(incomplete_barcode);
  // int min_i_len = get_unique_characters(incomplete_barcode);
  int unique_chars = get_unique_chars(incomplete_barcode);
  if (unique_chars == 0) {
    return "x";  // any letter will do
  }
  char* shortest_instruction = nullptr;
  // Smallest candidate length is num unique characters (not including '?')
  for (int i_len = unique_chars; i_len <= incomplete_barcode.size(); ++i_len) {
    char candidate_instruction[i_len];
    std::fill(candidate_instruction, candidate_instruction + i_len, '?');
    shortest_instruction = candidate_instruction;

    for (auto& pair : char_positions) {
      char c = pair.first;
      int c_i = (pair.second) % i_len;  // + 1 to compensate for 0 indexed positions
      // Candidate position must be '?' or the same character as the one being checked
      if (candidate_instruction[c_i] == '?' || candidate_instruction[c_i] == c) {
        candidate_instruction[c_i] = c;
      } else {
        shortest_instruction = nullptr;
        break;
      }
    }
    if (shortest_instruction != nullptr) {
      return std::string(shortest_instruction, shortest_instruction + i_len);
    }
  }
  return {};
}

void p1(std::vector<std::string> incomplete_barcodes) {
  std::vector<int> instruction_lengths(incomplete_barcodes.size());
  for (auto& barcode : incomplete_barcodes) {
    std::string shortest_instruction = get_shortest_instruction(barcode);
    instruction_lengths.push_back(shortest_instruction.size());
#ifdef DEBUG
    std::cout << "Shortest instruction length for " << barcode << " is "
              << shortest_instruction.size() << " (" << shortest_instruction << ")" << std::endl;
#endif  // DEBUG
  }

  int sum = std::reduce(instruction_lengths.begin(), instruction_lengths.end(), 0);
  std::cout << "P1 - Sum of shortest lengths: " << sum << std::endl;
}

void p2(std::vector<std::string> incomplete_barcodes) {
  // P2 - get shortest instruction for the join of all barcodes
  std::string joined_barcodes;
  for (auto& barcode : incomplete_barcodes) {
    joined_barcodes += barcode;
  }
  std::string shortest_p2 = get_shortest_instruction(joined_barcodes);
  std::cout << "P1 - Shortest length of joined barcode: " << shortest_p2.size() << " ("
            << shortest_p2 << ")" << std::endl;
}

int main(int argc, char* argv[]) {
  std::ifstream input_file(argv[1]);
  std::string input;
  std::vector<std::string> incomplete_barcodes;

  while (getline(input_file, input)) {
    incomplete_barcodes.push_back(input);
  }
  using std::chrono::high_resolution_clock;
  auto tic = high_resolution_clock::now();
  p1(incomplete_barcodes);
  auto toc = high_resolution_clock::now();
  auto us_p1 = std::chrono::duration_cast<std::chrono::microseconds>(toc - tic);

  tic = high_resolution_clock::now();
  p2(incomplete_barcodes);
  toc = high_resolution_clock::now();
  auto us_p2 = std::chrono::duration_cast<std::chrono::microseconds>(toc - tic);

  std::cout << "P1 execution time: " << us_p1.count() << " us." << std::endl;
  std::cout << "P2 execution time: " << us_p2.count() << " us." << std::endl;

  return 0;
}
