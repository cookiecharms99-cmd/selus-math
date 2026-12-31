#include "matrix.hpp"
#include "template_settings.hpp"
#include "vector.hpp"
#include <bit>
#include <complex>
#include <numbers>
namespace selus {

// ------------------------------------ Implementations
template <Scalar T> auto dft(const Vector<T> &x) -> Vector<complex_type_t<T>> {
  using C = complex_type_t<T>;
  using R = real_type_t<T>;
  std::size_t N = x.size();

  // make the exponential kernel!
  //
  //
  Matrix<C> kernel(N, N);
  Vector<C> x_complex(N);
  for (std::size_t n = 0; n < N; ++n) {
    x_complex[n] = static_cast<C>(x[n]);
  }

  for (std::size_t n{}; n < N; ++n) {
    for (std::size_t k{}; k < N; ++k) {
      R angle = -2.0 * k * n * std::numbers::pi_v<R> / N;
      kernel[k][n] = std::polar(R{1}, angle);
    }
  }
  return kernel * x_complex;
}
template <Scalar T> auto idft(const Vector<T> &x) -> Vector<complex_type_t<T>> {

  using C = complex_type_t<T>;
  using R = real_type_t<T>;
  std::size_t N = x.size();
  const R inv_N = R{1} / static_cast<R>(N);
  // make the exponential kernel!
  //
  //
  Matrix<C> kernel(N, N);
  Vector<C> x_complex(N);
  for (std::size_t n = 0; n < N; ++n) {
    x_complex[n] = static_cast<C>(x[n]);
  }

  for (std::size_t n{}; n < N; ++n) {
    for (std::size_t k{}; k < N; ++k) {
      R angle = 2.0 * k * n * std::numbers::pi_v<R> / N;
      kernel[k][n] = std::polar(inv_N, angle);
    }
  }

  return kernel * x_complex;
}

inline std::size_t bit_reversed(std::size_t idx, std::size_t bits) {
  std::size_t rev{0};
  for (std::size_t i{0}; i < bits; ++i) {
    rev <<= 1;
    rev = (rev | (idx & 1));
    idx >>= 1;
  }
  return rev;
}
template <ComplexFloat C>
void fft_inplace(std::span<C> data, bool inverse = false) {
  using R = real_type_t<C>;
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

    R angle = -2.0 * std::numbers::pi_v<R> / length;
    if (inverse) {
      angle *= -1;
    }
    C w_step = std::polar(R{1.0}, angle);

    for (std::size_t i{0}; i < n; i += length) {
      C w{R{1}, R{0}};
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
template <ComplexFloat C> void ifft_inplace(std::span<C> data) {
  using R = real_type_t<C>;
  fft_inplace(data, true);
  const R scale = static_cast<R>(data.size());
  for (auto &val : data) {
    val /= scale;
  }
}

template <Scalar T> auto fft(const Vector<T> &v) -> Vector<complex_type_t<T>> {
  using C = complex_type_t<T>;
  Vector<C> out(v.size());

  for (std::size_t i = 0; i < out.size(); ++i) {
    out[i] = static_cast<C>(v[i]);
  }
  fft_inplace(out.span());
  return out;
}

template <Scalar T> auto ifft(const Vector<T> &v) -> Vector<complex_type_t<T>> {
  using C = complex_type_t<T>;
  Vector<C> out(v.size());
  for (std::size_t i = 0; i < out.size(); ++i) {
    out[i] = static_cast<C>(v[i]);
  }
  ifft_inplace(out.span());
  return out;
}

template <ComplexFloat C> void fft_inplace(Matrix<C> &m) {
  std::size_t r = m.rows(), c = m.cols();

  if (!std::has_single_bit(r) || !std::has_single_bit(c)) {
    throw std::invalid_argument("FFT size must be a power of 2 :D");
  }
  for (std::size_t i = 0; i < r; ++i) {
    // aha since i wish to call fft perhaps it makes sense
    fft_inplace(m[i]);
  }
  m.transpose_inplace_blocked();
  for (std::size_t j = 0; j < c; ++j) {
    fft_inplace(m[j]);
  }
  m.transpose_inplace_blocked();
}

template <ComplexFloat C> void ifft_inplace(Matrix<C> &m) {
  std::size_t r = m.rows(), c = m.cols();
  if (!std::has_single_bit(r) || !std::has_single_bit(c)) {
    throw std::invalid_argument("FFT size must be a power of 2 :D");
  }

  for (std::size_t i = 0; i < r; ++i) {
    // aha since i wish to call fft perhaps it makes sense
    ifft_inplace(m[i]);
  }
  m.transpose_inplace_blocked();
  for (std::size_t j = 0; j < c; ++j) {
    ifft_inplace(m[j]);
  }
  m.transpose_inplace_blocked();
}
template <Scalar T> auto fft(const Matrix<T> &m) -> Matrix<complex_type_t<T>> {
  using C = complex_type_t<T>;
  Matrix<C> out(m.rows(), m.cols());
  for (std::size_t i = 0; i < m.rows(); ++i) {
    for (std::size_t j = 0; j < m.cols(); ++j) {
      out[i][j] = static_cast<C>(m[i][j]);
    }
  }
  fft_inplace(out);
  return out;
}
template <Scalar T> auto ifft(const Matrix<T> &m) -> Matrix<complex_type_t<T>> {
  using C = complex_type_t<T>;
  Matrix<C> out(m.rows(), m.cols());
  for (std::size_t i = 0; i < m.rows(); ++i) {
    for (std::size_t j = 0; j < m.cols(); ++j) {
      out[i][j] = static_cast<C>(m[i][j]);
    }
  }
  ifft_inplace(out);
  return out;
}
}; // namespace selus
