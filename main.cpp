#include <complex>
#include <iostream>
#include <selus/fft.hpp>
#include <selus/matrix.hpp>
#include <selus/vector.hpp>
#include <vector>
using std::complex;
using std::cout;
using namespace selus;
int main() {
  selus::Vector<std::complex<double>> V{1, 2, 3, 4, 5, 6, 7, 8};
  selus::Vector<std::complex<double>> U = selus::fft(V);
  U.print_vector();
  V = ifft(U);
  V.print_vector();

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
  cout << "\ndelta matrix\n";
  D_m.print_matrix();
  cout << "\noriginal matrix\n";

  m.print_matrix();
  cout << "\nI * F matrix\n";

  I_m.print_matrix();

  auto scale = frobenius_norm(F_m) / frobenius_norm(m);
  cout << "\nF_m / m ~" << scale;
  return 0;
}
