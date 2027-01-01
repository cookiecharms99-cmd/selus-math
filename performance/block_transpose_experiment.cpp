#include "bench_template.hpp"
#include <complex>
#include <iostream>
#include <random>
#include <selus/matrix.hpp>
#include <string_view>
#include <vector>

using namespace selus;

template <typename T, std::size_t B>
double profile_transpose(std::size_t N, std::mt19937 &gen,
                         std::uniform_real_distribution<double> &dist) {
  Matrix<T> M(N, N);
  for (std::size_t i = 0; i < N; ++i) {
    for (std::size_t j = 0; j < N; ++j) {
      M[i][j] = static_cast<T>(dist(gen));
    }
  }
  return bench_ms([&] {
    M.template transpose_inplace_blocked<B>();
    do_not_optimize(M[0][0]);
  });
}

template <typename T>
void run_for_type(std::string_view type_name,
                  const std::vector<std::size_t> &N_list, std::mt19937 &gen,
                  std::uniform_real_distribution<double> &dist) {
  // Unroll compile-time block sizes using a helper lambda
  auto sweep_B = [&]<std::size_t B>() {
    for (std::size_t N : N_list) {
      double ms = profile_transpose<T, B>(N, gen, dist);
      std::cout << type_name << ',' << B << ',' << N << ',' << ms << '\n';
    }
  };

  sweep_B.template operator()<4>();
  sweep_B.template operator()<8>();
  sweep_B.template operator()<16>();
  sweep_B.template operator()<32>();
  sweep_B.template operator()<64>();
}

int main() {
  std::mt19937 gen(1234);
  std::uniform_real_distribution<double> dist(-500.0, 500.0);
  std::vector<std::size_t> N_list{32, 64, 128, 256, 512, 1024, 2048};

  // CSV header!
  std::cout << "type,B,N,ms\n";

  run_for_type<char>("char", N_list, gen, dist);
  run_for_type<short>("short", N_list, gen, dist);
  run_for_type<int>("int", N_list, gen, dist);
  run_for_type<double>("long", N_list, gen, dist);
  run_for_type<std::complex<double>>("complex_double", N_list, gen, dist);
}
