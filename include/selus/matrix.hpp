#pragma once
#include "template_settings.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>
namespace selus {

// template <typename T>
// concept Scalar = requires(T a, T b)
// {
//
//   {a + b} -> std::convertible_to<T>;
//   {a-b}   -> std::convertible_to<T>;
//   {a*b}   -> std::convertible_to<T>;
//   {a / b} -> std::convertible_to<T>;
//
//   T{0};
// };
//
template <Scalar T = double> class Matrix {
  std::size_t n_rows{0};
  std::size_t n_cols{0};
  std::vector<T> elements{};

public:
  // Constructors -------------------------------------------------------------
  Matrix() = default;

  Matrix(std::size_t rows, std::size_t cols)
      : n_rows{rows}, n_cols{cols}, elements(rows * cols, T{}) {}

  Matrix(std::vector<std::vector<T>> mat) {
    if (mat.empty()) {
      n_rows = 0;
      n_cols = 0;
      return;
    }

    n_rows = mat.size();
    n_cols = mat[0].size();
    elements.resize(n_rows * n_cols);

    for (std::size_t i{0}; i < n_rows; ++i) {
      if (mat[i].size() != n_cols) {
        throw std::invalid_argument("all rows must be equally sized pls :)");
      }
      for (std::size_t j{0}; j < n_cols; ++j) {
        elements[flat_idx(i, j)] = std::move(mat[i][j]);
      }
    }
  }

  Matrix(std::size_t rows, std::size_t cols, std::vector<T> flat)
      : n_rows{rows}, n_cols{cols}, elements(std::move(flat)) {
    if (elements.size() != rows * cols) {
      throw std::invalid_argument("must match pls!");
    }
  }

  Matrix(std::initializer_list<std::vector<T>> list)
      : Matrix(std::vector<std::vector<T>>(list)) {}

  // Access operations --------------------------------------------------------
  T &operator()(std::size_t row, std::size_t col) {
    return elements[flat_idx(row, col)];
  }

  const T &operator()(std::size_t row, std::size_t col) const {
    return elements[flat_idx(row, col)];
  }

  std::span<T> operator[](std::size_t row) {
    return std::span<T>(elements.data() + row * n_cols, n_cols);
  }

  std::span<const T> operator[](std::size_t row) const {
    return std::span<const T>(elements.data() + row * n_cols, n_cols);
  }

  // Equivalence --------------------------------------------------------------
  bool operator==(const Matrix<T> &other) const {
    return (n_rows == other.n_rows) && (n_cols == other.n_cols) &&
           (elements == other.elements);
  }

  // Compound matrix operations -----------------------------------------------
  Matrix<T> &operator+=(const Matrix<T> &other) {
    if ((n_rows != other.n_rows) || (n_cols != other.n_cols)) {
      throw std::invalid_argument("eep dimension mismatch!");
    }
    for (std::size_t idx{0}; idx < n_rows * n_cols; ++idx) {
      elements[idx] += other.elements[idx];
    }
    return *this;
  }

  Matrix<T> &operator-=(const Matrix<T> &other) {
    if ((n_rows != other.n_rows) || (n_cols != other.n_cols)) {
      throw std::invalid_argument("eep dimension mismatch!");
    }
    for (std::size_t idx{0}; idx < n_rows * n_cols; ++idx) {
      elements[idx] -= other.elements[idx];
    }
    return *this;
  }

  Matrix<T> &operator*=(const Matrix<T> &other) {
    if (n_cols != other.n_rows) {
      throw std::invalid_argument("eep dimension mismatch for matrix product!");
    }
    Matrix<T> result(n_rows, other.n_cols);
    //
    // i-k-j loop order streams row k of `other` and row i of `result`
    // sequentially
    // Recall formula (AB)_ij = Sum{k} Aik * Bkj
    for (std::size_t i{0}; i < n_rows; ++i) {
      for (std::size_t k{0}; k < n_cols; ++k) {
        for (std::size_t j{0}; j < other.n_cols; ++j) {
          result[i][j] += (*this)[i][k] * other[k][j];
        }
      }
    }
    return *this = std::move(result);
  }

  Matrix<T> &elem_mul(const Matrix<T> &other) {
    if ((n_rows != other.n_rows) || (n_cols != other.n_cols)) {
      throw std::invalid_argument("eep dimension mismatch!");
    }
    for (std::size_t idx{0}; idx < n_rows * n_cols; ++idx) {
      elements[idx] *= other.elements[idx];
    }
    return *this;
  }

  // Compound scalar operations -----------------------------------------------
  Matrix<T> &operator*=(const T &scalar) {
    for (std::size_t idx{0}; idx < n_rows * n_cols; ++idx) {
      elements[idx] *= scalar;
    }
    return *this;
  }

  Matrix<T> &operator/=(const T &scalar) {
    for (std::size_t idx{0}; idx < n_rows * n_cols; ++idx) {
      elements[idx] /= scalar;
    }
    return *this;
  }

  // Transformations & metadata -----------------------------------------------
  Matrix<T> transpose() const {
    // todo: figure out how to get local reads and local writes
    // the current code has distant writes but close reads because it's better
    // than the reverse! :)
    Matrix<T> result(n_cols, n_rows);
    for (std::size_t r{0}; r < n_rows; ++r) {
      for (std::size_t c{0}; c < n_cols; ++c) {
        result[c][r] = (*this)[r][c];
      }
    }
    return result;
  }

  // Optimization: process in 16x16 blocks for cache locality!

  void transpose_inplace() {
    if (n_rows != n_cols) {
      throw std::invalid_argument("req square matrix for inplace tranpsoe!!");
    }
    for (std::size_t r{0}; r < n_rows; ++r) {
      for (std::size_t c{r + 1}; c < n_cols; ++c) {
        std::swap((*this)[r][c], (*this)[c][r]);
      }
    }
  }
  std::size_t rows() const { return n_rows; }
  std::size_t cols() const { return n_cols; }
  const std::vector<T> &data() const { return elements; }

  std::size_t flat_idx(std::size_t row, std::size_t col) const {
    return n_cols * row + col;
  }

  template <std::size_t B = 16> void transpose_inplace_blocked() {
    if (n_rows != n_cols)
      throw std::invalid_argument(
          "req square matrix for inplace transpose!!\n");

    std::size_t n = n_rows;
    for (std::size_t br = 0; br < n; br += B) {
      std::size_t r_end = std::min({br + B, n});
      for (std::size_t bc = br; bc < n; bc += B) {
        std::size_t c_end = std::min({bc + B, n});
        // if on a diagonal block, swap inside of it, and only do the upper
        // triangle!
        if (br == bc) {
          for (std::size_t r = br; r < r_end; ++r) {
            for (std::size_t c = r + 1; c < c_end; ++c) {
              std::swap((*this)[r][c], (*this)[c][r]);
            }
          }
        }
        // otherwise, block swap to the other block! :D
        else {
          for (std::size_t r = br; r < r_end; ++r) {
            for (std::size_t c = bc; c < c_end; ++c) {
              std::swap((*this)[r][c], (*this)[c][r]);
            }
          }
        }
      }
    }
  }

  void print_matrix() const {
    for (std::size_t i{0}; i < n_rows; ++i) {
      std::cout << "|";
      for (std::size_t j{0}; j < n_cols; ++j) {
        std::cout << (*this)[i][j];
        if (j != n_cols - 1) {
          std::cout << ", ";
        }
      }
      std::cout << "|\n";
    }
  }

  // TODO: determinant(), trace(), eigenvalues/vector

}; // namespace selus

// Free binary operators ------------------------------------------------------
template <Scalar T> Matrix<T> operator+(Matrix<T> m1, const Matrix<T> &m2) {
  m1 += m2;
  return m1;
}

template <Scalar T> Matrix<T> operator-(Matrix<T> m1, const Matrix<T> &m2) {
  m1 -= m2;
  return m1;
}

template <Scalar T> Matrix<T> operator*(Matrix<T> m1, const Matrix<T> &m2) {
  m1 *= m2;
  return m1;
}

template <Scalar T> Matrix<T> elem_mul(Matrix<T> m1, const Matrix<T> &m2) {
  m1.elem_mul(m2);
  return m1;
}

template <Scalar T>
Matrix<T> operator*(Matrix<T> m, const std::type_identity_t<T> &scalar) {
  m *= scalar;
  return m;
}

template <Scalar T>
Matrix<T> operator*(const std::type_identity_t<T> &scalar, Matrix<T> m) {
  m *= scalar;
  return m;
}

template <Scalar T>
Matrix<T> operator/(Matrix<T> m, const std::type_identity_t<T> &scalar) {
  m /= scalar;
  return m;
}

template <Scalar T>
Vector<T> operator*(const Matrix<T> &m, const Vector<T> &v) {
  if (m.cols() != v.size()) {
    throw std::invalid_argument("eep dimensions much match better pls!\n");
  }
  Vector<T> result(m.rows());
  for (std::size_t i{0}; i < m.rows(); ++i) {
    for (std::size_t j{0}; j < m.cols(); ++j) {
      result[i] += m[i][j] * v[j];
    }
  }
  return result;
}
template <Scalar T> auto frobenius_norm(const Matrix<T> &m) -> real_type_t<T> {
  using R = real_type_t<T>;
  R result{0};
  for (std::size_t i = 0; i < m.rows(); ++i) {
    for (std::size_t j = 0; j < m.cols(); ++j) {
      if constexpr (is_complex<T>::value) {
        result += std::norm(m[i][j]);
      } else {
        result += (m[i][j]) * (m[i][j]);
      }
    }
  }
  return std::sqrt(result);
}

template <Scalar T>
Matrix<T> cofactor(const Matrix<T> &m, std::size_t r_skip, std::size_t c_skip) {
  // helper function for determinant and well other things!
  // TODO: this explodes! Optimize later :3
  std::size_t rows_0 = m.rows(), cols_0 = m.cols();
  Matrix<T> C(rows_0 - 1, cols_0 - 1); // allocate result matrix!
  // naive copy loop!
  for (std::size_t r{0}; r < rows_0; ++r) {
    if (r == r_skip)
      continue;
    for (std::size_t c{0}; c < cols_0; ++c) {
      if (c == c_skip)
        continue;
      int c_delta = 0, r_delta = 0;
      if (r > r_skip) {
        r_delta = 1;
      }
      if (c > c_skip) {
        c_delta = 1;
      }
      C[r - r_delta][c - c_delta] = m[r][c];
    }
  }
  return C;
}

template <Scalar T> T determinant(const Matrix<T> &m) {
  // naive recursion!
  // todo: optimize!
  std::size_t m_r = m.rows(), m_c = m.cols();
  if (m_r != m_c) {
    throw std::invalid_argument("must be square pls!\n");
  }
  if (m_r == 0) {
    return T{1};
    // it does nothing to the object in the space per se no objects are
    // distinguishable
  }
  if ((m_r == 1) && (m_c == 1)) {
    return m[0][0];
  }
  T result{0};
  int sign = 1;
  for (std::size_t i = 0; i < m_c; ++i) {
    result += static_cast<T>(sign) * m[0][i] * determinant(cofactor(m, 0, i));
    sign = -sign;
  }
  return result;
}
template <Scalar T> T trace(const Matrix<T> &m) {
  std::size_t stop = std::min({m.rows(), m.cols()});
  T trace{0};
  for (std::size_t j = 0; j < stop; ++j) {
    trace += m[j][j];
  }
  return trace;
}
} // namespace selus
