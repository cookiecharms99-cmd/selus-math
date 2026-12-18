#include <cassert>
#include <complex>
#include <iostream>
#include <selus/fft.hpp>
#include <selus/matrix.hpp>
#include <selus/vector.hpp>
#include <vector>
using namespace selus;
using std::complex;
int main()

{
  Vector<complex<double>> x = {1, 2, 3, 4, 5, 6, 7, 8};
  Vector<complex<double>> u = dft(x);
  assert(fabs(u.squared_norm() / (x.size()) - x.squared_norm()) <
         1e-6); // need to implement a separate squared norm for complex numbers
  Vector<complex<double>> t = idft(u);
  assert(distance(x, t) < 1e-6);

  Vector<complex<double>> x_copy = {1, 2, 3, 4, 5, 6, 7, 8};
  ifft_inplace(x_copy.span());
  fft_inplace(x_copy.span());
  assert(distance(x_copy, x) < 1e-6);

  // Test on matrix FFT! :D
  std::vector<complex<double>> mat_els;
  mat_els.resize(64);
  for (std::size_t i = 0; i < 64; ++i)
    mat_els[i] = i;

  Matrix m(8, 8, mat_els);
  Matrix F_m = fft(m);
  Matrix I_m = ifft(F_m);

  // Test! Im ~ m;
  Matrix D_m = I_m - m;
  std::cout << frobenius_norm(D_m);
  assert(frobenius_norm(D_m) < (64 * 0.01));
  // Test! F_m ~ 8 * m
  auto scale = frobenius_norm(F_m) / frobenius_norm(m);
  assert((scale - 8) < 0.1);
}
