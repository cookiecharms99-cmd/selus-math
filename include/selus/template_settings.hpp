#ifndef template_settings
#define template_settings
#include <complex>
#include <concepts>
#include <type_traits>

namespace selus {
// helpers for checking cmplex or not
//

// Concept of a scalar to set up templates better :D | Vector<T> must have these
// properties.
template <typename T>
concept Scalar = requires(T a, T b) {
  { a + b } -> std::convertible_to<T>;
  { a - b } -> std::convertible_to<T>;
  { a * b } -> std::convertible_to<T>;
  { a / b } -> std::convertible_to<T>;

  T{0};
};

// handle complex-ness
template <typename T> struct is_complex : std::false_type {};

template <typename U> struct is_complex<std::complex<U>> : std::true_type {};
template <typename T>
inline constexpr bool is_complex_v = is_complex<std::remove_cvref_t<T>>::value;

// check if something is like complex<float>
template <typename T>
concept ComplexFloat =
    is_complex_v<T> &&
    std::floating_point<typename std::remove_cvref_t<T>::value_type>;

// Extract real type and promote
template <typename T> struct real_type {
  using type = std::conditional_t<std::integral<T>, double, T>;
};
template <typename U> struct real_type<std::complex<U>> {
  using type = typename real_type<U>::type; // digs in to extract base type! :D
};

template <typename T>
using real_type_t =
    typename real_type<std::remove_cvref_t<T>>::type; // now T& and const T work
                                                      // with this :D

template <typename T> using complex_type_t = std::complex<real_type_t<T>>;

} // namespace selus
#endif
