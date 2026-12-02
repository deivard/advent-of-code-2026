#include <assert.h>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

typedef std::unordered_map<char, std::unordered_map<char, int>> DistancesMap;

DistancesMap create_distances_map(std::string waypoints) {
  DistancesMap distances;
  for (int start_i = 0; start_i < waypoints.size(); ++start_i) {
    char start_c = waypoints[start_i];
    for (int target_i = 0; target_i < waypoints.size(); ++target_i) {
      char target_c = waypoints[target_i];
      // std::cout << "Computing steps needed from " << start_c << " to " << target_c << std::endl;
      int steps = 0;
      while (waypoints[(start_i + ++steps) % (waypoints.size())] != target_c) {}

      distances[start_c][target_c] = steps;
      // std::cout << "Steps " << start_c << " to " << target_c << ": " << steps << std::endl;
    }
  }

  return distances;
}

int compute_steps_for_program(std::string program, DistancesMap& distances) {
  int total = 0;
  char current = 'r';
  for (auto& target : program) {
    total += distances[current][target];
    current = target;
  }

  return total;
}

int main(int argc, char* argv[]) {
  std::ifstream input_file(argv[1]);
  std::string input;
  std::string waypoints = "roygbv";
  DistancesMap distances = create_distances_map(waypoints);

  // P1 Tests
  assert(compute_steps_for_program("roygbv", distances) == 11);
  assert(compute_steps_for_program("vbgyor", distances) == 30);
  assert(compute_steps_for_program("vvvvvv", distances) == 35);

  getline(input_file, input);

  int p1_answer = compute_steps_for_program(input, distances);

  // P2
  // Create the sort order, which should be the reverse of waypoints order, except for the r
  std::string sort_order = waypoints;
  std::reverse(sort_order.begin() + 1, sort_order.end());

  std::string reordered_input = input;
  std::sort(reordered_input.begin(), reordered_input.end(),
            [sort_order](char a, char b) { return sort_order.find(a) < sort_order.find(b); });

  int p2_answer = compute_steps_for_program(
      std::string(reordered_input.begin(), reordered_input.end()), distances);

  std::cout << "P1 answer: " << p1_answer << std::endl;
  std::cout << "P2 answer: " << p2_answer << std::endl;

  return 0;
}
