#include <cassert>
#include <complex>
#include <selus/fft.hpp>
#include <selus/matrix.hpp>
#include <selus/vector.hpp>
#include <vector>
using namespace selus;
using std::complex;
int main()

{
  Vector<complex<double>> x = {1, 2, 3, 4, 5, 6, 7, 8};
  auto u = dft(x);
  assert(fabs(u.squared_norm() / (x.size()) - x.squared_norm()) <
         1e-6); // need to implement a separate squared norm for complex numbers
  auto t = idft(u);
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
  assert(frobenius_norm(D_m) < (64 * 0.01));
  // Test! F_m ~ 8 * m
  auto scale = frobenius_norm(F_m) / frobenius_norm(m);
  assert(std::abs(scale - 8) < 0.1);

  // test that our abstracted types work!
  // also knida test the uncertainty principle
  Vector<int> y(128);
  y[0] = 1;
  auto z = fft(y);
  Vector<complex<double>> expected_fy(128);
  for (std::size_t i = 0; i < expected_fy.size(); ++i)
    expected_fy[i] = 1;
  assert(distance(z, expected_fy) < 0.1);

  // test that our inplace respects float types| also test that the uncertainty
  // principle respects phase! :D

  Vector<complex<float>> test_float{0, 1, 0, 0};
  Vector<complex<float>> expected_f_float{{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
  fft_inplace(test_float.span());
  assert(distance(test_float, expected_f_float) < 0.1);
}
