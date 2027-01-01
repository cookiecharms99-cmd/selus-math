#include "bench_template.hpp"
#include <chrono>
#include <complex>
#include <iostream>
#include <random>
#include <selus/matrix.hpp>
using std::cout;
using namespace selus;

double profile_det(std::size_t N, std::mt19937 gen,
                   std::uniform_real_distribution<double> dist) {
  Matrix<double> M(N, N);
  for (std::size_t i = 0; i < N; ++i) {
    for (std::size_t j = 0; j < N; ++j) {
      M[i][j] = dist(gen);
    }
  }
  return bench_ms([&] {
    double d = M.determinant();
    do_not_optimize(d);
  });
}

int main() {
  std::mt19937 gen(1234);
  std::uniform_real_distribution<double> dist(-10, 10);
  cout << "N,t\n";
  std::vector<std::size_t> N_list{1,  2,  3,  4,  5,   6,   7,   8,
                                  9,  10, 11, 12, 13,  14,  15,  20,
                                  30, 40, 50, 75, 100, 150, 200, 250};
  for (std::size_t i = 0; i < N_list.size(); ++i) {
    double t = profile_det(N_list[i], gen, dist);
    if (t >= 80)
      break;
    cout << N_list[i] << "," << t << "\n";
  }
}
