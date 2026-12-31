#include "bench_template.hpp"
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

double profile_fft_mat(std::size_t n, std::mt19937 &gen,
                       std::uniform_real_distribution<double> &dist) {
  selus::Matrix<std::complex<double>> M(n, n), A(n, n);
  for (std::size_t i = 0; i < n; ++i) {
    for (std::size_t j = 0; j < n; ++j) {
      M[i][j] = {dist(gen), dist(gen)};
    }
  }

  return bench_ms([&] {
    A = selus::fft(M);
    do_not_optimize(A[0][0]);
  });
}

double profile_fft_mat_inplace(std::size_t n, std::mt19937 &gen,
                               std::uniform_real_distribution<double> &dist) {
  selus::Matrix<std::complex<double>> M(n, n);
  for (std::size_t i = 0; i < n; ++i) {
    for (std::size_t j = 0; j < n; ++j) {
      M[i][j] = {dist(gen), dist(gen)};
    }
  }

  return bench_ms([&] {
    fft_inplace(M);
    do_not_optimize(M[0][0]);
  });
}

double profile_ifft_mat_inplace(std::size_t n, std::mt19937 &gen,
                                std::uniform_real_distribution<double> &dist) {
  selus::Matrix<std::complex<double>> M(n, n);
  for (std::size_t i = 0; i < n; ++i) {
    for (std::size_t j = 0; j < n; ++j) {
      M[i][j] = {dist(gen), dist(gen)};
    }
  }

  return bench_ms([&] {
    ifft_inplace(M);
    do_not_optimize(M[0][0]);
  });
}

double profile_ifft_mat(std::size_t n, std::mt19937 &gen,
                        std::uniform_real_distribution<double> &dist) {
  selus::Matrix<std::complex<double>> M(n, n), A(n, n);
  for (std::size_t i = 0; i < n; ++i) {
    for (std::size_t j = 0; j < n; ++j) {
      M[i][j] = {dist(gen), dist(gen)};
    }
  }

  return bench_ms([&] {
    A = selus::ifft(M);
    do_not_optimize(A[0][0]);
  });
}
double profile_fft_vec(std::size_t N, std::mt19937 gen,
                       std::uniform_real_distribution<double> dist) {
  Vector<complex<double>> v(N * N), u(N * N);
  for (std::size_t i = 0; i < N * N; ++i) {
    v[i] = {dist(gen), dist(gen)};
  }
  return bench_ms([&] {
    u = fft(v);
    do_not_optimize(u[0]);
  });
}

double profile_ifft_vec(std::size_t N, std::mt19937 gen,
                        std::uniform_real_distribution<double> dist) {
  Vector<complex<double>> v(N * N), u(N * N);
  for (std::size_t i = 0; i < N * N; ++i) {
    v[i] = {dist(gen), dist(gen)};
  }
  return bench_ms([&] {
    u = ifft(v);
    do_not_optimize(u[0]);
  });
}

double profile_fft_vec_inplace(std::size_t N, std::mt19937 gen,
                               std::uniform_real_distribution<double> dist) {
  Vector<complex<double>> v(N * N);
  for (std::size_t i = 0; i < N * N; ++i) {
    v[i] = {dist(gen), dist(gen)};
  }
  return bench_ms([&] {
    fft_inplace(v.span());
    do_not_optimize(v[0]);
  });
}
double profile_ifft_vec_inplace(std::size_t N, std::mt19937 gen,
                                std::uniform_real_distribution<double> dist) {
  Vector<complex<double>> v(N * N);
  for (std::size_t i = 0; i < N * N; ++i) {
    v[i] = {dist(gen), dist(gen)};
  }
  return bench_ms([&] {
    ifft_inplace(v.span());
    do_not_optimize(v[0]);
  });
}

int main() {
  cout << "Compare fft for a matrix to an equivalently sized N^2 vector! "
          ":3\n";
  std::mt19937 gen(42);
  std::uniform_real_distribution<double> dist(-1.0, 1.0);
  std::size_t sample_sizes[8]{1, 2, 4, 8, 32, 64, 256, 1024};
  for (std::size_t i = 0; i < 8; ++i) {
    std::size_t N = sample_sizes[i];
    auto t_mat_fft = profile_fft_mat(N, gen, dist);
    auto t_vec_fft = profile_fft_vec(N, gen, dist);
    auto t_mat_ifft = profile_ifft_mat(N, gen, dist);
    auto t_vec_ifft = profile_ifft_vec(N, gen, dist);
    auto t_mat_fft_inplace = profile_fft_mat_inplace(N, gen, dist);
    auto t_mat_ifft_inplace = profile_ifft_mat_inplace(N, gen, dist);
    auto t_vec_fft_inplace = profile_fft_vec_inplace(N, gen, dist);
    auto t_vec_ifft_inplace = profile_ifft_vec_inplace(N, gen, dist);
    cout << "------------------N: " << N << "------------\n\n";
    cout << "\nCopy Times (ms)----\n"
         << "Vector Times: " << "(fft)" << t_vec_fft << "| (ifft)" << t_vec_ifft
         << "\n Matrix Times: " << "(fft)" << t_mat_fft << "| (ifft)"
         << t_mat_ifft << "\n\n Inplace Times(ms)----\n"
         << "Vector Times: " << "(fft)" << t_vec_fft_inplace << "| (ifft)"
         << t_vec_ifft_inplace << "\n Matrix Times: " << "(fft)"
         << t_mat_fft_inplace << "| (ifft)" << t_mat_ifft_inplace << "\n";
  }
  return 0;
}
