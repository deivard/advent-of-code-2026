#include <assert.h>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <vector>

typedef std::vector<std::vector<char>> Grid;
typedef std::pair<int, int> Point;

// For P1, non rotated squares
bool corners_occupied(const int square_size, const Grid& grid, const int row, const int col) {
  const int side_step = square_size - 1;
  return (grid[row][col] == '#' && grid[row + side_step][col] == '#' &&
          grid[row][col + side_step] == '#' && grid[row + side_step][col + side_step] == '#');
}

// For P2, both non-rotated and rotated squares
int corners_occupied_for_rotations(const int square_size, const Grid& grid, const int row,
                                   const int col) {
  const int side_step = square_size - 1;
  int occupations = 0;
  // Check up to, but not including, 1/4th of a clockwise rotation to get all squares
  for (int i = 0; i < square_size - 1; ++i) {
    if (grid[row][col + i] == '#' && grid[row + side_step - i][col] == '#' &&
        grid[row + i][col + side_step] == '#' &&
        grid[row + side_step][col + side_step - i] == '#') {
      occupations++;
    }
  }

  return occupations;
}

std::vector<int> create_kernels(const Grid& grid) {
  int side_len = std::min(grid.size(), grid[0].size());
  std::vector<int> kernels(side_len);
  std::iota(kernels.begin(), kernels.end(), 2);
  return kernels;
}

void p1(const Grid& grid) {
  std::vector<int> corner_kernels = create_kernels(grid);
  int complete_squares = 0;
  for (int kernel : corner_kernels) {
    for (int row = 0; row + kernel <= grid.size(); row++) {
      for (int col = 0; col + kernel <= grid[0].size(); col++) {
        if (corners_occupied(kernel, grid, row, col)) {
          complete_squares++;
        }
      }
    }
  }

  std::cout << "P1 answer: " << complete_squares << std::endl;
}

void p2(const Grid& grid) {
  std::vector<int> corner_kernels = create_kernels(grid);
  int complete_squares = 0;
  for (int kernel : corner_kernels) {
    for (int row = 0; row + kernel <= grid.size(); row++) {
      for (int col = 0; col + kernel <= grid[0].size(); col++) {
        complete_squares += corners_occupied_for_rotations(kernel, grid, row, col);
      }
    }
  }

  std::cout << "P2 answer: " << complete_squares << std::endl;
}

int main(int argc, char* argv[]) {
  std::ifstream input_file(argv[1]);
  std::string input;
  Grid grid;

  while (getline(input_file, input)) {
    grid.push_back({input.begin(), input.end()});
  }

  p1(grid);
  p2(grid);

  return 0;
}
