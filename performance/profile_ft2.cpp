#include <chrono>
#include <complex>
#include <iostream>
#include <random>
#include <selus/fft.hpp>
#include <selus/matrix.hpp>
#include <selus/vector.hpp>
using std::complex;
using namespace selus;
using std::cout;
using std::chrono::steady_clock;
double profile_fft_mat(std::size_t N, std::mt19937 gen,
                       std::uniform_real_distribution<double> dist) {
  Matrix<complex<double>> M(N, N), A(N, N);
  for (std::size_t i = 0; i < N; ++i) {
    for (std::size_t j = 0; j < N; ++j)

      M[i][j] = {dist(gen), dist(gen)};
  }
  // forward time!
  auto t_0 = steady_clock::now();
  A = fft(M);
  auto t_1 = steady_clock::now();
  auto fft2_time = t_1 - t_0;
  // inv time!
  auto t2 = steady_clock::now();
  M = ifft(A);
  auto t3 = steady_clock::now();

  auto ifft2_time = t3 - t2;

  cout << "Inverse FT time: " << ifft2_time.count() << "s\n"
       << "FFT time: " << fft2_time.count() << "s\n";
  cout << "sample check: " << A[0][0] << M[0][0] << "\n";

  return (ifft2_time + fft2_time).count();
}

double profile_fft_vec(std::size_t N, std::mt19937 gen,
                       std::uniform_real_distribution<double> dist) {
  Vector<complex<double>> v(N * N), u(N * N);
  for (std::size_t i = 0; i < N * N; ++i) {
    v[i] = {dist(gen), dist(gen)};
  }

  // forward time!
  auto t_0 = steady_clock::now();
  u = fft(v);
  auto t_1 = steady_clock::now();
  auto fft2_time = t_1 - t_0;
  // inv time!
  auto t2 = steady_clock::now();
  v = ifft(u);
  auto t3 = steady_clock::now();

  auto ifft2_time = t3 - t2;

  cout << "Inverse FT time: " << ifft2_time.count() << "s\n"
       << "FFT time: " << fft2_time.count() << "s\n";
  cout << "sample check: " << u[0] << v[0] << "\n";

  return (ifft2_time + fft2_time).count();
}

int main() {
  cout << "Compare fft for a matrix to an equivalently sized N^2 vector! "
          ":3\n";
  std::mt19937 gen(42);
  std::uniform_real_distribution<double> dist(-1.0, 1.0);
  std::size_t sample_sizes[8]{1, 2, 4, 8, 32, 64, 256, 1024};
  for (std::size_t i = 0; i < 8; ++i) {
    std::size_t N = sample_sizes[i];
    auto t_mat = profile_fft_mat(N, gen, dist);
    auto t_vec = profile_fft_vec(N, gen, dist);
    std::cout << "Sample Size " << sample_sizes[i] << "| time matrix: " << t_mat
              << "| time vector: " << t_vec << "\n";
  }
  return 0;
}
