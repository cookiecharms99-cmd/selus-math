#include "matrix.hpp"
#include "vector.hpp"
#include <bit>
#include <complex>
#include <numbers>
namespace selus {

// Prototypes for reading!
//

// Standard fourier transform into exp(ikx) form.
// Makes a kernel matrix and computes the matrix product using our previous code
// for Matrix and Vector objects! :D
Vector<std::complex<double>> dft(Vector<std::complex<double>> x);

// Same idea but for an inverse transform!
Vector<std::complex<double>> idft(Vector<std::complex<double>> x);

// Takes in an index and the total number of bits and reverses it
// So say we had 4 on 4 bits. 0100 -> 0010. = 2. Meant for the in place radix
// swapping fft
std::size_t bit_reversed(std::size_t idx, std::size_t bits);

// Operates on the data itself in place!
void fft_inplace(std::span<std::complex<double>> data, bool inverse);

// Wrapper which operates on a Vector object, by operating on its data in place
// and creating a new vector
Vector<std::complex<double>> fft(Vector<std::complex<double>> v);

// inverse version (just a wrapper hehe)
void ifft_inplace(std::span<std::complex<double>> data);

// vector wrapper version
Vector<std::complex<double>> ifft(Vector<std::complex<double>> v);

// 2D fft! :D
// not sure if should call it fft overloaded or a separate fft2
void fft_inplace(Matrix<std::complex<double>> &m);

// Similarly an inverse version!
void ifft_inplace(Matrix<std::complex<double>> &m);

// Create copy matrix fft

Matrix<std::complex<double>> fft(Matrix<std::complex<double>> m);

// Create copy matrix ifft

Matrix<std::complex<double>> ifft(Matrix<std::complex<double>> m);
// ------------------------------------ Implementations

Vector<std::complex<double>> dft(selus::Vector<std::complex<double>> x) {

  std::size_t N = x.size();

  // make the exponential kernel!
  //
  //
  Matrix<std::complex<double>> kernel(N, N);
  for (std::size_t n{}; n < N; ++n) {
    for (std::size_t k{}; k < N; ++k) {
      double angle = -2.0 * k * n * std::numbers::pi / N;
      kernel[k][n] = std::exp(std::complex<double>(0.0, angle));
    }
  }
  return kernel * x;
}

Vector<std::complex<double>> idft(Vector<std::complex<double>> x) {

  std::size_t N = x.size();

  // make the exponential kernel!
  //
  //
  Matrix<std::complex<double>> kernel(N, N);
  for (std::size_t n = 0; n < N; ++n) {
    for (std::size_t k = 0; k < N; ++k) {
      double angle = 2.0 * k * n * std::numbers::pi / N;
      kernel[k][n] = std::exp(std::complex<double>(0.0, angle)) * 1.0 /
                     (static_cast<double>(N));
    }
  }
  return kernel * x;
}

std::size_t bit_reversed(std::size_t idx, std::size_t bits) {
  std::size_t rev{0};
  for (std::size_t i{0}; i < bits; ++i) {
    rev <<= 1;
    rev = (rev | (idx & 1));
    idx >>= 1;
  }
  return rev;
}

void fft_inplace(std::span<std::complex<double>> data, bool inverse = false) {

  std::size_t n = data.size();
  if (!std::has_single_bit(n)) {
    throw std::invalid_argument("FFT size must be a power of 2 :D");
  }
  if (n == 1)
    return;

  std::size_t bits = std::countr_zero(n);
  // Swap all of x to construct the tree :3

  for (std::size_t i{0}; i < n; ++i) {
    std::size_t rev = bit_reversed(i, bits);
    if (i < rev)
      std::swap(data[i], data[rev]);
  }
  // With the tree now constructed, go in various stages for each length, then
  // traverse each block, then conduct the fft trick step inside :)
  for (std::size_t length{2}; length <= n; length <<= 1) {
    std::size_t half = length >> 1;

    double angle = -2.0 * std::numbers::pi / length;
    if (inverse) {
      angle *= -1;
    }
    std::complex<double> w_step = std::polar(1.0, angle);

    for (std::size_t i{0}; i < n; i += length) {
      std::complex<double> w = 1.0;
      for (std::size_t j{0}; j < half; ++j) {
        auto u = data[i + j];
        auto v = w * data[i + j + half];
        data[i + j] = u + v;
        data[i + j + half] = u - v;
        w *= w_step;
      }
    }
  }
}

void ifft_inplace(std::span<std::complex<double>> data) {
  fft_inplace(data, true);
  std::size_t n = data.size();
  for (std::size_t i{0}; i < n; ++i) {
    data[i] /= n;
  }
}

// Create new fft'd vector

Vector<std::complex<double>> fft(Vector<std::complex<double>> v) {
  fft_inplace(v.span()); // calls your existing span version on the copy!
  return v;              // hands back the transformed Vector
}

Vector<std::complex<double>> ifft(Vector<std::complex<double>> v) {
  ifft_inplace(v.span()); // calls your existing span version on the copy!
  return v;               // hands back the transformed Vector
}

void fft_inplace(Matrix<std::complex<double>> &m) {
  std::size_t r = m.rows(), c = m.cols();

  if (!std::has_single_bit(r) || !std::has_single_bit(c)) {
    throw std::invalid_argument("FFT size must be a power of 2 :D");
  }
  for (std::size_t i = 0; i < r; ++i) {
    // aha since i wish to call fft perhaps it makes sense
    fft_inplace(m[i]);
  }
  m = m.transpose();
  for (std::size_t j = 0; j < c; ++j) {
    fft_inplace(m[j]);
  }
  m = m.transpose();
}

void ifft_inplace(Matrix<std::complex<double>> &m) {
  std::size_t r = m.rows(), c = m.cols();
  if (!std::has_single_bit(r) || !std::has_single_bit(c)) {
    throw std::invalid_argument("FFT size must be a power of 2 :D");
  }

  for (std::size_t i = 0; i < r; ++i) {
    // aha since i wish to call fft perhaps it makes sense
    ifft_inplace(m[i]);
  }
  m = m.transpose();
  for (std::size_t j = 0; j < c; ++j) {
    ifft_inplace(m[j]);
  }
  m = m.transpose();
}

Matrix<std::complex<double>> fft(Matrix<std::complex<double>> m) {
  fft_inplace(m);
  return m;
}

Matrix<std::complex<double>> ifft(Matrix<std::complex<double>> m) {
  ifft_inplace(m);
  return m;
}

}; // namespace selus
