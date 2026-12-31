#include "bench_template.hpp"
#include <complex>
#include <iostream>
#include <random>
#include <selus/fft.hpp>
#include <selus/matrix.hpp>
#include <selus/vector.hpp>
using namespace selus;
using std::complex;

double profile_fft(std::size_t N, std::mt19937 gen,
                   std::uniform_real_distribution<double> dist) {
  Vector<complex<double>> v(N), u(N);
  for (std::size_t i = 0; i < N; ++i) {
    v[i] = dist(gen);
  }
  return bench_ms([&] {
    u = fft(v);
    do_not_optimize(u[0]);
  });
}
double profile_dft(std::size_t N, std::mt19937 gen,
                   std::uniform_real_distribution<double> dist) {
  Vector<complex<double>> v(N), u(N);
  for (std::size_t i = 0; i < N; ++i) {
    v[i] = dist(gen);
  }
  return bench_ms([&] {
    u = dft(v);
    do_not_optimize(u[0]);
  });
}

int main() {

  std::size_t sample_sizes[8] = {2, 4, 8, 16, 32, 64, 256, 512};
  for (std::size_t i{0}; i < 4; ++i) {
    std::mt19937 gen(42);
    std::uniform_real_distribution<double> dist(-1.0, 1.0);

    double t_dft = profile_dft(sample_sizes[i], gen, dist);
    double t_fft = profile_fft(sample_sizes[i], gen, dist);
    std::cout << "Sample Size " << sample_sizes[i] << "| time taken: " << t_dft
              << "| time fft: " << t_fft << "\n";
  }
}
