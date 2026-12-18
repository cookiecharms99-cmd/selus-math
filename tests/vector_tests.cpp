#include <cassert>
#include <iostream>
#include <selus/vector.hpp>
#include <stdexcept>
#include <string>
using selus::Vector;
int main() {

  // Test vector size!
  std::cout << "Size Test!\n";
  Vector<int> v1(3);
  assert(v1.size() == 3);
  double scalar{2};
  double scalar2{3};
  v1 = {1, 2, 3};
  Vector<int> v2{4, 5, 6};
  Vector<int> v3{3, 6, 9};
  Vector<int> expected_add{5, 7, 9};
  Vector<int> expected_scaled_v1{2, 4, 6};
  Vector<int> expected_divscale_v3{1, 2, 3};

  assert(v1 + v2 == expected_add);

  assert(v1 * scalar == expected_scaled_v1);

  assert(v3 / scalar2 == expected_divscale_v3);

  // Test inplace modification (just do adding :3)
  (v1 += v1) += v1;
  Vector<int> expected_inplaceadd_v1{4, 8, 12};
  assert(v1 == expected_inplaceadd_v1);

  // Inplace scalar mul
  //
  Vector<int> v6{1, 0, 2};
  v6 *= 8;
  Vector<int> expected_scal_mul{8, 0, 16};
  assert(v6 == expected_scal_mul);

  // Test dot products!
  double v2_dot_v3 = dot(v2, v3);
  double expected_dot_prod = 96;

  assert(v2_dot_v3 == expected_dot_prod);

  // Test norm!
  Vector v5{1, 2, 3, 0};
  double v5_sq_norm = v5.squared_norm();
  double v5_dot_v5 = dot(v5, v5);
  double expected_sq_norm = 14;

  assert((v5_dot_v5 == v5_sq_norm) && (expected_sq_norm == v5_sq_norm));

  // Test that ops check dim properly! (just add for now :3)
  Vector<int> v7{1}, v8{1, 2};
  std::cout << "Test that incompatible vectors won't add!\n";
  bool caught_error;
  try {
    Vector<int> result = v7 + v8;

    caught_error = false;

  } catch (std::invalid_argument) {
    caught_error = true;
  }
  assert(caught_error);
  std::cout << "PASSED! <3 ✅\n";
  // Addition shouldn't mutate its inputs
  Vector<int> a{1, 2, 3};
  Vector<int> b{4, 5, 6};

  Vector<int> c = a + b;

  assert((a == Vector{1, 2, 3}));
  assert((b == Vector{4, 5, 6}));

  auto can_instantiate = []<typename T>() {
    return requires { typename Vector<T>; };
  };

  bool caught_type_error = !can_instantiate.operator()<std::string>();
  assert(caught_type_error);
}
