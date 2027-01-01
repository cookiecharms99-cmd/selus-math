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

  template <std::size_t B = 8> void transpose_inplace_blocked() {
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

  // Helper struct for LU decomposition! :3
  struct LU {
    Matrix<T> lu;
    std::vector<std::size_t> perm_vec;
    int sign = 1;
    bool singular = false;
  };

  LU lu_decompose() const {
    if (n_rows != n_cols)
      throw std::invalid_argument("must be square matrix pls :(\n");
    const std::size_t n = n_rows;
    LU result{Matrix<T>(*this), std::vector<std::size_t>(n), 1, false};

    for (std::size_t i = 0; i < n; ++i)
      result.perm_vec[i] = i;

    // Now loop through column vectors c_i of LU's lower half (copied as A rn).
    for (std::size_t col = 0; col < n; ++col) {
      std::size_t pivot_row = col;
      auto max_val = std::abs(result.lu[col][col]);
      for (std::size_t row = col + 1; row < n; ++row) {
        auto val = std::abs(result.lu[row][col]);
        if (val > max_val) {
          max_val = val;
          pivot_row = row;
        }
      }
      // now we have the max of this column, and have identified the pivot row!

      if (max_val == decltype(max_val){0}) {
        result.singular = true;
        return result;
      }

      // If need to swap, swap! (entire thing throughout!)
      if (pivot_row != col) {
        for (std::size_t c = 0; c < n; ++c)
          std::swap(result.lu[col][c], result.lu[pivot_row][c]);

        // mark the permutation!
        std::swap(result.perm_vec[col], result.perm_vec[pivot_row]);
        result.sign = -result.sign;
      }
      // now uh i don't follow lol
      const T pivot = result.lu[col][col]; // Q: why const for local almost
                                           // literal value thingies?
      for (std::size_t row = col + 1; row < n; ++row) {
        const T factor =
            result.lu[row][col] / pivot; // hm normalize by this max?
        result.lu[row][col] = factor;
        for (std::size_t c = col + 1; c < n; ++c) {
          result.lu[row][c] -= factor * result.lu[col][c];
        }
      }
    }
    return result;
  }

  // TODO: eigenvalues/vector
  T determinant() const {
    // Lu decomposition! Idea, get the LU decomposition and just product :3

    if (n_rows != n_cols)
      throw std::invalid_argument("cannot take det of a nonsquare sowwy :(\n");
    std::size_t n = n_rows;
    if (n == 0)
      return T{1};

    if (n == 1)
      return (*this)[0][0];
    if (n == 2)
      return (((*this)[0][0] * (*this)[1][1]) -
              ((*this)[1][0] * (*this)[0][1]));

    LU f = lu_decompose();
    if (f.singular)
      return T{0};

    T det = static_cast<T>(f.sign);
    for (std::size_t i = 0; i < n; ++i) {
      det *= f.lu[i][i];
    }
    return det;
  }
  Vector<T> solve_lu(const LU &f, const Vector<T> &b) const {
    // Solve Ax = B using previously computed LU decomposition!
    const std::size_t n = f.lu.n_rows;
    if (b.size() != n)
      throw std::invalid_argument("solve_lu: dimension mismatch");

    if (f.singular)
      throw std::runtime_error("solve_lu: matrix is singular");

    // apply the permutation
    Vector<T> y(n);
    for (std::size_t i = 0; i < n; ++i) {
      T sum = b[f.perm_vec[i]];
      for (std::size_t j = 0; j < n; ++j) {
        sum -= f.lu[i][j] * y[j];
      }
      y[i] = sum;
    }
    // 2. Back-substitute U*x = y
    Vector<T> x(n);
    for (std::size_t i = n; i-- > 0;) {
      T sum = y[i];
      for (std::size_t j = i + 1; j < n; ++j) {
        sum -= f.lu[i][j] * x[j];
      }
      x[i] = sum / f.lu[i][i];
    }

    return x;
  }

  // Public wrapper
  Vector<T> solve(const Vector<T> &b) const {
    return solve_lu(lu_decompose(), b);
  }

  Matrix<T> inverse_lu(const LU &f) const {
    if (f.singular)
      throw std::invalid_argument("cannot invert a singular matrix sowwy :3\n");
    if (n_rows != n_cols)
      throw std::invalid_argument("must be sq pls\n");

    const std::size_t n = n_rows;
    Matrix<T> inv(n, n);
    Vector<T> e(n);

    for (std::size_t j = 0; j < n; ++j) {
      e[j] = T{1};
      Vector<T> col = solve_lu(f, e);
      for (std::size_t i = 0; i < n; ++i) {
        inv[i][j] = col[i];
      }
    }
    return inv;
  }

  Matrix<T> cofactor_matrix_lu(const LU &f) const {
    if (n_rows != n_cols) {
      throw std::invalid_argument("cofactor_matrix requires a square matrix");
    }
    const std::size_t n = n_rows;
    if (f.singular) {
      throw std::runtime_error(
          "cofactor_matrix: singular matrix not yet handled");
    }

    T det = static_cast<T>(f.sign);
    for (std::size_t i = 0; i < n; ++i) {
      det *= f.lu[i][i];
    }

    Matrix<T> cof(n, n);
    Vector<T> e(n, T{0});

    for (std::size_t j = 0; j < n; ++j) {
      e[j] = T{1};
      Vector<T> col = solve_lu(f, e);
      for (std::size_t i = 0; i < n; ++i) {
        cof[j][i] = det * col[i];
      }
      e[j] = T{0};
    }

    return cof;
  }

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

template <Scalar T> T trace(const Matrix<T> &m) {
  std::size_t stop = std::min({m.rows(), m.cols()});
  T trace{0};
  for (std::size_t j = 0; j < stop; ++j) {
    trace += m[j][j];
  }
  return trace;
}

} // namespace selus
