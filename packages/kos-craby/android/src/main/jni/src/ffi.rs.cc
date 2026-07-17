#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <initializer_list>
#include <iterator>
#include <new>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#if __cplusplus >= 201703L
#include <string_view>
#endif
#if __cplusplus >= 202002L
#include <ranges>
#endif

#ifdef __GNUC__
#pragma GCC diagnostic ignored "-Wmissing-declarations"
#pragma GCC diagnostic ignored "-Wshadow"
#ifdef __clang__
#pragma clang diagnostic ignored "-Wdollar-in-identifier-extension"
#endif // __clang__
#endif // __GNUC__

namespace rust {
inline namespace cxxbridge1 {
// #include "rust/cxx.h"

#ifndef CXXBRIDGE1_PANIC
#define CXXBRIDGE1_PANIC
template <typename Exception>
void panic [[noreturn]] (const char *msg);
#endif // CXXBRIDGE1_PANIC

struct unsafe_bitcopy_t;

namespace {
template <typename T>
class impl;
} // namespace

template <typename T>
::std::size_t size_of();
template <typename T>
::std::size_t align_of();

#ifndef CXXBRIDGE1_RUST_STRING
#define CXXBRIDGE1_RUST_STRING
class String final {
public:
  String() noexcept;
  String(const String &) noexcept;
  String(String &&) noexcept;
  ~String() noexcept;

  String(const std::string &);
  String(const char *);
  String(const char *, std::size_t);
  String(const char16_t *);
  String(const char16_t *, std::size_t);
#ifdef __cpp_char8_t
  String(const char8_t *s);
  String(const char8_t *s, std::size_t len);
#endif

  static String lossy(const std::string &) noexcept;
  static String lossy(const char *) noexcept;
  static String lossy(const char *, std::size_t) noexcept;
  static String lossy(const char16_t *) noexcept;
  static String lossy(const char16_t *, std::size_t) noexcept;

  String &operator=(const String &) & noexcept;
  String &operator=(String &&) & noexcept;

  explicit operator std::string() const;

  const char *data() const noexcept;
  std::size_t size() const noexcept;
  std::size_t length() const noexcept;
  bool empty() const noexcept;

  const char *c_str() noexcept;

  std::size_t capacity() const noexcept;
  void reserve(size_t new_cap) noexcept;

  using iterator = char *;
  iterator begin() noexcept;
  iterator end() noexcept;

  using const_iterator = const char *;
  const_iterator begin() const noexcept;
  const_iterator end() const noexcept;
  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;

  bool operator==(const String &) const noexcept;
  bool operator!=(const String &) const noexcept;
  bool operator<(const String &) const noexcept;
  bool operator<=(const String &) const noexcept;
  bool operator>(const String &) const noexcept;
  bool operator>=(const String &) const noexcept;

  void swap(String &) noexcept;

  String(unsafe_bitcopy_t, const String &) noexcept;

private:
  struct lossy_t;
  String(lossy_t, const char *, std::size_t) noexcept;
  String(lossy_t, const char16_t *, std::size_t) noexcept;
  friend void swap(String &lhs, String &rhs) noexcept { lhs.swap(rhs); }

  std::array<std::uintptr_t, 3> repr;
};
#endif // CXXBRIDGE1_RUST_STRING

#ifndef CXXBRIDGE1_RUST_STR
#define CXXBRIDGE1_RUST_STR
class Str final {
public:
  Str() noexcept;
  Str(const String &) noexcept;
  Str(const std::string &);
  Str(const char *);
  Str(const char *, std::size_t);

  Str &operator=(const Str &) & noexcept = default;

  explicit operator std::string() const;
#if __cplusplus >= 201703L
  explicit operator std::string_view() const;
#endif

  const char *data() const noexcept;
  std::size_t size() const noexcept;
  std::size_t length() const noexcept;
  bool empty() const noexcept;

  Str(const Str &) noexcept = default;
  ~Str() noexcept = default;

  using iterator = const char *;
  using const_iterator = const char *;
  const_iterator begin() const noexcept;
  const_iterator end() const noexcept;
  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;

  bool operator==(const Str &) const noexcept;
  bool operator!=(const Str &) const noexcept;
  bool operator<(const Str &) const noexcept;
  bool operator<=(const Str &) const noexcept;
  bool operator>(const Str &) const noexcept;
  bool operator>=(const Str &) const noexcept;

  void swap(Str &) noexcept;

private:
  class uninit;
  Str(uninit) noexcept;
  friend impl<Str>;

  std::array<std::uintptr_t, 2> repr;
};
#endif // CXXBRIDGE1_RUST_STR

#ifndef CXXBRIDGE1_RUST_SLICE
#define CXXBRIDGE1_RUST_SLICE
namespace detail {
template <bool>
struct copy_assignable_if {};

template <>
struct copy_assignable_if<false> {
  copy_assignable_if() noexcept = default;
  copy_assignable_if(const copy_assignable_if &) noexcept = default;
  copy_assignable_if &operator=(const copy_assignable_if &) & noexcept = delete;
  copy_assignable_if &operator=(copy_assignable_if &&) & noexcept = default;
};
} // namespace detail

template <typename T>
class Slice final
    : private detail::copy_assignable_if<std::is_const<T>::value> {
public:
  using value_type = T;

  Slice() noexcept;
  Slice(T *, std::size_t count) noexcept;

  template <typename C>
  explicit Slice(C &c) : Slice(c.data(), c.size()) {}

  Slice &operator=(const Slice<T> &) & noexcept = default;
  Slice &operator=(Slice<T> &&) & noexcept = default;

  T *data() const noexcept;
  std::size_t size() const noexcept;
  std::size_t length() const noexcept;
  bool empty() const noexcept;

  T &operator[](std::size_t n) const noexcept;
  T &at(std::size_t n) const;
  T &front() const noexcept;
  T &back() const noexcept;

  Slice(const Slice<T> &) noexcept = default;
  ~Slice() noexcept = default;

  class iterator;
  iterator begin() const noexcept;
  iterator end() const noexcept;

  void swap(Slice &) noexcept;

private:
  class uninit;
  Slice(uninit) noexcept;
  friend impl<Slice>;
  friend void sliceInit(void *, const void *, std::size_t) noexcept;
  friend void *slicePtr(const void *) noexcept;
  friend std::size_t sliceLen(const void *) noexcept;

  std::array<std::uintptr_t, 2> repr;
};

#ifdef __cpp_deduction_guides
template <typename C>
explicit Slice(C &c)
    -> Slice<std::remove_reference_t<decltype(*std::declval<C>().data())>>;
#endif // __cpp_deduction_guides

template <typename T>
class Slice<T>::iterator final {
public:
#if __cplusplus >= 202002L
  using iterator_category = std::contiguous_iterator_tag;
#else
  using iterator_category = std::random_access_iterator_tag;
#endif
  using value_type = T;
  using difference_type = std::ptrdiff_t;
  using pointer = typename std::add_pointer<T>::type;
  using reference = typename std::add_lvalue_reference<T>::type;

  reference operator*() const noexcept;
  pointer operator->() const noexcept;
  reference operator[](difference_type) const noexcept;

  iterator &operator++() noexcept;
  iterator operator++(int) noexcept;
  iterator &operator--() noexcept;
  iterator operator--(int) noexcept;

  iterator &operator+=(difference_type) noexcept;
  iterator &operator-=(difference_type) noexcept;
  iterator operator+(difference_type) const noexcept;
  friend inline iterator operator+(difference_type lhs, iterator rhs) noexcept {
    return rhs + lhs;
  }
  iterator operator-(difference_type) const noexcept;
  difference_type operator-(const iterator &) const noexcept;

  bool operator==(const iterator &) const noexcept;
  bool operator!=(const iterator &) const noexcept;
  bool operator<(const iterator &) const noexcept;
  bool operator<=(const iterator &) const noexcept;
  bool operator>(const iterator &) const noexcept;
  bool operator>=(const iterator &) const noexcept;

private:
  friend class Slice;
  void *pos;
  std::size_t stride;
};

#if __cplusplus >= 202002L
static_assert(std::ranges::contiguous_range<rust::Slice<const uint8_t>>);
static_assert(std::contiguous_iterator<rust::Slice<const uint8_t>::iterator>);
#endif

template <typename T>
Slice<T>::Slice() noexcept {
  sliceInit(this, reinterpret_cast<void *>(align_of<T>()), 0);
}

template <typename T>
Slice<T>::Slice(T *s, std::size_t count) noexcept {
  assert(s != nullptr || count == 0);
  sliceInit(this,
            s == nullptr && count == 0
                ? reinterpret_cast<void *>(align_of<T>())
                : const_cast<typename std::remove_const<T>::type *>(s),
            count);
}

template <typename T>
T *Slice<T>::data() const noexcept {
  return reinterpret_cast<T *>(slicePtr(this));
}

template <typename T>
std::size_t Slice<T>::size() const noexcept {
  return sliceLen(this);
}

template <typename T>
std::size_t Slice<T>::length() const noexcept {
  return this->size();
}

template <typename T>
bool Slice<T>::empty() const noexcept {
  return this->size() == 0;
}

template <typename T>
T &Slice<T>::operator[](std::size_t n) const noexcept {
  assert(n < this->size());
  auto ptr = static_cast<char *>(slicePtr(this)) + size_of<T>() * n;
  return *reinterpret_cast<T *>(ptr);
}

template <typename T>
T &Slice<T>::at(std::size_t n) const {
  if (n >= this->size()) {
    panic<std::out_of_range>("rust::Slice index out of range");
  }
  return (*this)[n];
}

template <typename T>
T &Slice<T>::front() const noexcept {
  assert(!this->empty());
  return (*this)[0];
}

template <typename T>
T &Slice<T>::back() const noexcept {
  assert(!this->empty());
  return (*this)[this->size() - 1];
}

template <typename T>
typename Slice<T>::iterator::reference
Slice<T>::iterator::operator*() const noexcept {
  return *static_cast<T *>(this->pos);
}

template <typename T>
typename Slice<T>::iterator::pointer
Slice<T>::iterator::operator->() const noexcept {
  return static_cast<T *>(this->pos);
}

template <typename T>
typename Slice<T>::iterator::reference Slice<T>::iterator::operator[](
    typename Slice<T>::iterator::difference_type n) const noexcept {
  auto ptr = static_cast<char *>(this->pos) + this->stride * n;
  return *reinterpret_cast<T *>(ptr);
}

template <typename T>
typename Slice<T>::iterator &Slice<T>::iterator::operator++() noexcept {
  this->pos = static_cast<char *>(this->pos) + this->stride;
  return *this;
}

template <typename T>
typename Slice<T>::iterator Slice<T>::iterator::operator++(int) noexcept {
  auto ret = iterator(*this);
  this->pos = static_cast<char *>(this->pos) + this->stride;
  return ret;
}

template <typename T>
typename Slice<T>::iterator &Slice<T>::iterator::operator--() noexcept {
  this->pos = static_cast<char *>(this->pos) - this->stride;
  return *this;
}

template <typename T>
typename Slice<T>::iterator Slice<T>::iterator::operator--(int) noexcept {
  auto ret = iterator(*this);
  this->pos = static_cast<char *>(this->pos) - this->stride;
  return ret;
}

template <typename T>
typename Slice<T>::iterator &Slice<T>::iterator::operator+=(
    typename Slice<T>::iterator::difference_type n) noexcept {
  this->pos = static_cast<char *>(this->pos) + this->stride * n;
  return *this;
}

template <typename T>
typename Slice<T>::iterator &Slice<T>::iterator::operator-=(
    typename Slice<T>::iterator::difference_type n) noexcept {
  this->pos = static_cast<char *>(this->pos) - this->stride * n;
  return *this;
}

template <typename T>
typename Slice<T>::iterator Slice<T>::iterator::operator+(
    typename Slice<T>::iterator::difference_type n) const noexcept {
  auto ret = iterator(*this);
  ret.pos = static_cast<char *>(this->pos) + this->stride * n;
  return ret;
}

template <typename T>
typename Slice<T>::iterator Slice<T>::iterator::operator-(
    typename Slice<T>::iterator::difference_type n) const noexcept {
  auto ret = iterator(*this);
  ret.pos = static_cast<char *>(this->pos) - this->stride * n;
  return ret;
}

template <typename T>
typename Slice<T>::iterator::difference_type
Slice<T>::iterator::operator-(const iterator &other) const noexcept {
  auto diff = std::distance(static_cast<char *>(other.pos),
                            static_cast<char *>(this->pos));
  return diff / static_cast<typename Slice<T>::iterator::difference_type>(
                    this->stride);
}

template <typename T>
bool Slice<T>::iterator::operator==(const iterator &other) const noexcept {
  return this->pos == other.pos;
}

template <typename T>
bool Slice<T>::iterator::operator!=(const iterator &other) const noexcept {
  return this->pos != other.pos;
}

template <typename T>
bool Slice<T>::iterator::operator<(const iterator &other) const noexcept {
  return this->pos < other.pos;
}

template <typename T>
bool Slice<T>::iterator::operator<=(const iterator &other) const noexcept {
  return this->pos <= other.pos;
}

template <typename T>
bool Slice<T>::iterator::operator>(const iterator &other) const noexcept {
  return this->pos > other.pos;
}

template <typename T>
bool Slice<T>::iterator::operator>=(const iterator &other) const noexcept {
  return this->pos >= other.pos;
}

template <typename T>
typename Slice<T>::iterator Slice<T>::begin() const noexcept {
  iterator it;
  it.pos = slicePtr(this);
  it.stride = size_of<T>();
  return it;
}

template <typename T>
typename Slice<T>::iterator Slice<T>::end() const noexcept {
  iterator it = this->begin();
  it.pos = static_cast<char *>(it.pos) + it.stride * this->size();
  return it;
}

template <typename T>
void Slice<T>::swap(Slice &rhs) noexcept {
  std::swap(*this, rhs);
}
#endif // CXXBRIDGE1_RUST_SLICE

#ifndef CXXBRIDGE1_RUST_BOX
#define CXXBRIDGE1_RUST_BOX
template <typename T>
class Box final {
public:
  using element_type = T;
  using const_pointer =
      typename std::add_pointer<typename std::add_const<T>::type>::type;
  using pointer = typename std::add_pointer<T>::type;

  Box() = delete;
  Box(Box &&) noexcept;
  ~Box() noexcept;

  explicit Box(const T &);
  explicit Box(T &&);

  Box &operator=(Box &&) & noexcept;

  const T *operator->() const noexcept;
  const T &operator*() const noexcept;
  T *operator->() noexcept;
  T &operator*() noexcept;

  template <typename... Fields>
  static Box in_place(Fields &&...);

  void swap(Box &) noexcept;

  static Box from_raw(T *) noexcept;

  T *into_raw() noexcept;

  /* Deprecated */ using value_type = element_type;

private:
  class uninit;
  class allocation;
  Box(uninit) noexcept;
  void drop() noexcept;

  friend void swap(Box &lhs, Box &rhs) noexcept { lhs.swap(rhs); }

  T *ptr;
};

template <typename T>
class Box<T>::uninit {};

template <typename T>
class Box<T>::allocation {
  static T *alloc() noexcept;
  static void dealloc(T *) noexcept;

public:
  allocation() noexcept : ptr(alloc()) {}
  ~allocation() noexcept {
    if (this->ptr) {
      dealloc(this->ptr);
    }
  }
  T *ptr;
};

template <typename T>
Box<T>::Box(Box &&other) noexcept : ptr(other.ptr) {
  other.ptr = nullptr;
}

template <typename T>
Box<T>::Box(const T &val) {
  allocation alloc;
  ::new (alloc.ptr) T(val);
  this->ptr = alloc.ptr;
  alloc.ptr = nullptr;
}

template <typename T>
Box<T>::Box(T &&val) {
  allocation alloc;
  ::new (alloc.ptr) T(std::move(val));
  this->ptr = alloc.ptr;
  alloc.ptr = nullptr;
}

template <typename T>
Box<T>::~Box() noexcept {
  if (this->ptr) {
    this->drop();
  }
}

template <typename T>
Box<T> &Box<T>::operator=(Box &&other) & noexcept {
  if (this->ptr) {
    this->drop();
  }
  this->ptr = other.ptr;
  other.ptr = nullptr;
  return *this;
}

template <typename T>
const T *Box<T>::operator->() const noexcept {
  return this->ptr;
}

template <typename T>
const T &Box<T>::operator*() const noexcept {
  return *this->ptr;
}

template <typename T>
T *Box<T>::operator->() noexcept {
  return this->ptr;
}

template <typename T>
T &Box<T>::operator*() noexcept {
  return *this->ptr;
}

template <typename T>
template <typename... Fields>
Box<T> Box<T>::in_place(Fields &&...fields) {
  allocation alloc;
  auto ptr = alloc.ptr;
  ::new (ptr) T{std::forward<Fields>(fields)...};
  alloc.ptr = nullptr;
  return from_raw(ptr);
}

template <typename T>
void Box<T>::swap(Box &rhs) noexcept {
  using std::swap;
  swap(this->ptr, rhs.ptr);
}

template <typename T>
Box<T> Box<T>::from_raw(T *raw) noexcept {
  Box box = uninit{};
  box.ptr = raw;
  return box;
}

template <typename T>
T *Box<T>::into_raw() noexcept {
  T *raw = this->ptr;
  this->ptr = nullptr;
  return raw;
}

template <typename T>
Box<T>::Box(uninit) noexcept {}
#endif // CXXBRIDGE1_RUST_BOX

#ifndef CXXBRIDGE1_RUST_BITCOPY_T
#define CXXBRIDGE1_RUST_BITCOPY_T
struct unsafe_bitcopy_t final {
  explicit unsafe_bitcopy_t() = default;
};
#endif // CXXBRIDGE1_RUST_BITCOPY_T

#ifndef CXXBRIDGE1_RUST_VEC
#define CXXBRIDGE1_RUST_VEC
template <typename T>
class Vec final {
public:
  using value_type = T;

  Vec() noexcept;
  Vec(std::initializer_list<T>);
  Vec(const Vec &);
  Vec(Vec &&) noexcept;
  ~Vec() noexcept;

  Vec &operator=(Vec &&) & noexcept;
  Vec &operator=(const Vec &) &;

  std::size_t size() const noexcept;
  bool empty() const noexcept;
  const T *data() const noexcept;
  T *data() noexcept;
  std::size_t capacity() const noexcept;

  const T &operator[](std::size_t n) const noexcept;
  const T &at(std::size_t n) const;
  const T &front() const noexcept;
  const T &back() const noexcept;

  T &operator[](std::size_t n) noexcept;
  T &at(std::size_t n);
  T &front() noexcept;
  T &back() noexcept;

  void reserve(std::size_t new_cap);
  void push_back(const T &value);
  void push_back(T &&value);
  template <typename... Args>
  void emplace_back(Args &&...args);
  void truncate(std::size_t len);
  void clear();

  using iterator = typename Slice<T>::iterator;
  iterator begin() noexcept;
  iterator end() noexcept;

  using const_iterator = typename Slice<const T>::iterator;
  const_iterator begin() const noexcept;
  const_iterator end() const noexcept;
  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;

  void swap(Vec &) noexcept;

  Vec(unsafe_bitcopy_t, const Vec &) noexcept;

private:
  void reserve_total(std::size_t new_cap) noexcept;
  void set_len(std::size_t len) noexcept;
  void drop() noexcept;

  friend void swap(Vec &lhs, Vec &rhs) noexcept { lhs.swap(rhs); }

  std::array<std::uintptr_t, 3> repr;
};

template <typename T>
Vec<T>::Vec(std::initializer_list<T> init) : Vec{} {
  this->reserve_total(init.size());
  std::move(init.begin(), init.end(), std::back_inserter(*this));
}

template <typename T>
Vec<T>::Vec(const Vec &other) : Vec() {
  this->reserve_total(other.size());
  std::copy(other.begin(), other.end(), std::back_inserter(*this));
}

template <typename T>
Vec<T>::Vec(Vec &&other) noexcept : repr(other.repr) {
  new (&other) Vec();
}

template <typename T>
Vec<T>::~Vec() noexcept {
  this->drop();
}

template <typename T>
Vec<T> &Vec<T>::operator=(Vec &&other) & noexcept {
  this->drop();
  this->repr = other.repr;
  new (&other) Vec();
  return *this;
}

template <typename T>
Vec<T> &Vec<T>::operator=(const Vec &other) & {
  if (this != &other) {
    this->drop();
    new (this) Vec(other);
  }
  return *this;
}

template <typename T>
bool Vec<T>::empty() const noexcept {
  return this->size() == 0;
}

template <typename T>
T *Vec<T>::data() noexcept {
  return const_cast<T *>(const_cast<const Vec<T> *>(this)->data());
}

template <typename T>
const T &Vec<T>::operator[](std::size_t n) const noexcept {
  assert(n < this->size());
  auto data = reinterpret_cast<const char *>(this->data());
  return *reinterpret_cast<const T *>(data + n * size_of<T>());
}

template <typename T>
const T &Vec<T>::at(std::size_t n) const {
  if (n >= this->size()) {
    panic<std::out_of_range>("rust::Vec index out of range");
  }
  return (*this)[n];
}

template <typename T>
const T &Vec<T>::front() const noexcept {
  assert(!this->empty());
  return (*this)[0];
}

template <typename T>
const T &Vec<T>::back() const noexcept {
  assert(!this->empty());
  return (*this)[this->size() - 1];
}

template <typename T>
T &Vec<T>::operator[](std::size_t n) noexcept {
  assert(n < this->size());
  auto data = reinterpret_cast<char *>(this->data());
  return *reinterpret_cast<T *>(data + n * size_of<T>());
}

template <typename T>
T &Vec<T>::at(std::size_t n) {
  if (n >= this->size()) {
    panic<std::out_of_range>("rust::Vec index out of range");
  }
  return (*this)[n];
}

template <typename T>
T &Vec<T>::front() noexcept {
  assert(!this->empty());
  return (*this)[0];
}

template <typename T>
T &Vec<T>::back() noexcept {
  assert(!this->empty());
  return (*this)[this->size() - 1];
}

template <typename T>
void Vec<T>::reserve(std::size_t new_cap) {
  this->reserve_total(new_cap);
}

template <typename T>
void Vec<T>::push_back(const T &value) {
  this->emplace_back(value);
}

template <typename T>
void Vec<T>::push_back(T &&value) {
  this->emplace_back(std::move(value));
}

template <typename T>
template <typename... Args>
void Vec<T>::emplace_back(Args &&...args) {
  auto size = this->size();
  this->reserve_total(size + 1);
  ::new (reinterpret_cast<T *>(reinterpret_cast<char *>(this->data()) +
                               size * size_of<T>()))
      T(std::forward<Args>(args)...);
  this->set_len(size + 1);
}

template <typename T>
void Vec<T>::clear() {
  this->truncate(0);
}

template <typename T>
typename Vec<T>::iterator Vec<T>::begin() noexcept {
  return Slice<T>(this->data(), this->size()).begin();
}

template <typename T>
typename Vec<T>::iterator Vec<T>::end() noexcept {
  return Slice<T>(this->data(), this->size()).end();
}

template <typename T>
typename Vec<T>::const_iterator Vec<T>::begin() const noexcept {
  return this->cbegin();
}

template <typename T>
typename Vec<T>::const_iterator Vec<T>::end() const noexcept {
  return this->cend();
}

template <typename T>
typename Vec<T>::const_iterator Vec<T>::cbegin() const noexcept {
  return Slice<const T>(this->data(), this->size()).begin();
}

template <typename T>
typename Vec<T>::const_iterator Vec<T>::cend() const noexcept {
  return Slice<const T>(this->data(), this->size()).end();
}

template <typename T>
void Vec<T>::swap(Vec &rhs) noexcept {
  using std::swap;
  swap(this->repr, rhs.repr);
}

template <typename T>
Vec<T>::Vec(unsafe_bitcopy_t, const Vec &bits) noexcept : repr(bits.repr) {}
#endif // CXXBRIDGE1_RUST_VEC

#ifndef CXXBRIDGE1_RUST_ERROR
#define CXXBRIDGE1_RUST_ERROR
class Error final : public std::exception {
public:
  Error(const Error &);
  Error(Error &&) noexcept;
  ~Error() noexcept override;

  Error &operator=(const Error &) &;
  Error &operator=(Error &&) & noexcept;

  const char *what() const noexcept override;

private:
  Error() noexcept = default;
  friend impl<Error>;
  const char *msg;
  std::size_t len;
};
#endif // CXXBRIDGE1_RUST_ERROR

#ifndef CXXBRIDGE1_RUST_OPAQUE
#define CXXBRIDGE1_RUST_OPAQUE
class Opaque {
public:
  Opaque() = delete;
  Opaque(const Opaque &) = delete;
  ~Opaque() = delete;
};
#endif // CXXBRIDGE1_RUST_OPAQUE

#ifndef CXXBRIDGE1_IS_COMPLETE
#define CXXBRIDGE1_IS_COMPLETE
namespace detail {
namespace {
template <typename T, typename = std::size_t>
struct is_complete : std::false_type {};
template <typename T>
struct is_complete<T, decltype(sizeof(T))> : std::true_type {};
} // namespace
} // namespace detail
#endif // CXXBRIDGE1_IS_COMPLETE

#ifndef CXXBRIDGE1_LAYOUT
#define CXXBRIDGE1_LAYOUT
class layout {
  template <typename T>
  friend std::size_t size_of();
  template <typename T>
  friend std::size_t align_of();
  template <typename T>
  static typename std::enable_if<std::is_base_of<Opaque, T>::value,
                                 std::size_t>::type
  do_size_of() {
    return T::layout::size();
  }
  template <typename T>
  static typename std::enable_if<!std::is_base_of<Opaque, T>::value,
                                 std::size_t>::type
  do_size_of() {
    return sizeof(T);
  }
  template <typename T>
  static
      typename std::enable_if<detail::is_complete<T>::value, std::size_t>::type
      size_of() {
    return do_size_of<T>();
  }
  template <typename T>
  static typename std::enable_if<std::is_base_of<Opaque, T>::value,
                                 std::size_t>::type
  do_align_of() {
    return T::layout::align();
  }
  template <typename T>
  static typename std::enable_if<!std::is_base_of<Opaque, T>::value,
                                 std::size_t>::type
  do_align_of() {
    return alignof(T);
  }
  template <typename T>
  static
      typename std::enable_if<detail::is_complete<T>::value, std::size_t>::type
      align_of() {
    return do_align_of<T>();
  }
};

template <typename T>
std::size_t size_of() {
  return layout::size_of<T>();
}

template <typename T>
std::size_t align_of() {
  return layout::align_of<T>();
}
#endif // CXXBRIDGE1_LAYOUT

namespace repr {
struct PtrLen final {
  void *ptr;
  ::std::size_t len;
};
} // namespace repr

namespace detail {
template <typename T, typename = void *>
struct operator_new {
  void *operator()(::std::size_t sz) { return ::operator new(sz); }
};

template <typename T>
struct operator_new<T, decltype(T::operator new(sizeof(T)))> {
  void *operator()(::std::size_t sz) { return T::operator new(sz); }
};
} // namespace detail

template <typename T>
union ManuallyDrop {
  T value;
  ManuallyDrop(T &&value) : value(::std::move(value)) {}
  ~ManuallyDrop() {}
};

template <typename T>
union MaybeUninit {
  T value;
  void *operator new(::std::size_t sz) { return detail::operator_new<T>{}(sz); }
  MaybeUninit() {}
  ~MaybeUninit() {}
};

namespace {
template <>
class impl<Error> final {
public:
  static Error error(repr::PtrLen repr) noexcept {
    Error error;
    error.msg = static_cast<char const *>(repr.ptr);
    error.len = repr.len;
    return error;
  }
};
} // namespace
} // namespace cxxbridge1
} // namespace rust

#if __cplusplus >= 201402L
#define CXX_DEFAULT_VALUE(value) = value
#else
#define CXX_DEFAULT_VALUE(value)
#endif

namespace craby {
  namespace koscraby {
    namespace bridging {
      struct NullableSubstrateTransactionOptions;
      struct NullableString;
      struct TransactionOptions;
      struct BtcTransactionOptions;
      struct NullableBtcTransactionOptions;
      struct SubstrateTransactionOptions;
      struct CosmosTransactionOptions;
      struct KOSAccount;
      struct KOSTransaction;
      struct NullableStringArray;
      struct EvmTransactionOptions;
      struct NullableEvmTransactionOptions;
      struct NullableCosmosTransactionOptions;
      struct NullableTransactionOptions;
      struct WalletOptions;
      struct NullableWalletOptions;
      struct NullableNumber;
      struct BigNumber;
      enum class Sign : ::std::uint8_t;
      struct KosCraby;
      struct KosNumbers;
      struct KosSigner;
    }
  }
}

namespace craby {
namespace koscraby {
namespace bridging {
#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableString
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableString
struct NullableString final {
  bool null CXX_DEFAULT_VALUE(false);
  ::rust::String val;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableString

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableNumber
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableNumber
struct NullableNumber final {
  bool null CXX_DEFAULT_VALUE(false);
  double val CXX_DEFAULT_VALUE(0);

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableNumber

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableStringArray
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableStringArray
struct NullableStringArray final {
  bool null CXX_DEFAULT_VALUE(false);
  ::rust::Vec<::rust::String> val;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableStringArray

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$SubstrateTransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$SubstrateTransactionOptions
struct SubstrateTransactionOptions final {
  ::rust::Vec<::std::uint8_t> call;
  ::rust::Vec<::std::uint8_t> era;
  double nonce CXX_DEFAULT_VALUE(0);
  ::rust::String tip;
  ::craby::koscraby::bridging::NullableString asset_id;
  ::rust::Vec<::std::uint8_t> block_hash;
  ::rust::Vec<::std::uint8_t> genesis_hash;
  double spec_version CXX_DEFAULT_VALUE(0);
  double transaction_version CXX_DEFAULT_VALUE(0);
  ::craby::koscraby::bridging::NullableNumber app_id;
  ::craby::koscraby::bridging::NullableStringArray signed_extensions;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$SubstrateTransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableSubstrateTransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableSubstrateTransactionOptions
struct NullableSubstrateTransactionOptions final {
  bool null CXX_DEFAULT_VALUE(false);
  ::craby::koscraby::bridging::SubstrateTransactionOptions val;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableSubstrateTransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$EvmTransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$EvmTransactionOptions
struct EvmTransactionOptions final {
  double chain_id CXX_DEFAULT_VALUE(0);

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$EvmTransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableEvmTransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableEvmTransactionOptions
struct NullableEvmTransactionOptions final {
  bool null CXX_DEFAULT_VALUE(false);
  ::craby::koscraby::bridging::EvmTransactionOptions val;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableEvmTransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$BtcTransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$BtcTransactionOptions
struct BtcTransactionOptions final {
  ::rust::Vec<::rust::String> input_amounts;
  ::rust::Vec<::rust::String> prev_scripts;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$BtcTransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableBtcTransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableBtcTransactionOptions
struct NullableBtcTransactionOptions final {
  bool null CXX_DEFAULT_VALUE(false);
  ::craby::koscraby::bridging::BtcTransactionOptions val;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableBtcTransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$CosmosTransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$CosmosTransactionOptions
struct CosmosTransactionOptions final {
  ::rust::String chain_id;
  ::rust::String account_number;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$CosmosTransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableCosmosTransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableCosmosTransactionOptions
struct NullableCosmosTransactionOptions final {
  bool null CXX_DEFAULT_VALUE(false);
  ::craby::koscraby::bridging::CosmosTransactionOptions val;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableCosmosTransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$TransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$TransactionOptions
struct TransactionOptions final {
  ::craby::koscraby::bridging::NullableEvmTransactionOptions evm;
  ::craby::koscraby::bridging::NullableBtcTransactionOptions btc;
  ::craby::koscraby::bridging::NullableSubstrateTransactionOptions substrate;
  ::craby::koscraby::bridging::NullableCosmosTransactionOptions cosmos;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$TransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$WalletOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$WalletOptions
struct WalletOptions final {
  bool use_legacy_path CXX_DEFAULT_VALUE(false);
  ::craby::koscraby::bridging::NullableNumber eth_chain_id;
  ::craby::koscraby::bridging::NullableString icp_key_type;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$WalletOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableWalletOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableWalletOptions
struct NullableWalletOptions final {
  bool null CXX_DEFAULT_VALUE(false);
  ::craby::koscraby::bridging::WalletOptions val;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableWalletOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KOSAccount
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KOSAccount
struct KOSAccount final {
  double chain_id CXX_DEFAULT_VALUE(0);
  ::rust::String private_key;
  ::rust::String public_key;
  ::rust::String address;
  ::rust::String path;
  ::craby::koscraby::bridging::NullableWalletOptions options;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KOSAccount

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KOSTransaction
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KOSTransaction
struct KOSTransaction final {
  double chain_id CXX_DEFAULT_VALUE(0);
  ::rust::String raw;
  ::rust::String sender;
  ::rust::String signature;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KOSTransaction

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableTransactionOptions
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableTransactionOptions
struct NullableTransactionOptions final {
  bool null CXX_DEFAULT_VALUE(false);
  ::craby::koscraby::bridging::TransactionOptions val;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$NullableTransactionOptions

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$BigNumber
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$BigNumber
struct BigNumber final {
  ::rust::Vec<double> digits;
  ::rust::String scale;
  ::craby::koscraby::bridging::Sign sign;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$BigNumber

#ifndef CXXBRIDGE1_ENUM_craby$koscraby$bridging$Sign
#define CXXBRIDGE1_ENUM_craby$koscraby$bridging$Sign
enum class Sign : ::std::uint8_t {
  Minus = 0,
  NoSign = 1,
  Plus = 2,
};
#endif // CXXBRIDGE1_ENUM_craby$koscraby$bridging$Sign

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KosCraby
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KosCraby
struct KosCraby final : public ::rust::Opaque {
  ~KosCraby() = delete;

private:
  friend ::rust::layout;
  struct layout {
    static ::std::size_t size() noexcept;
    static ::std::size_t align() noexcept;
  };
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KosCraby

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KosNumbers
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KosNumbers
struct KosNumbers final : public ::rust::Opaque {
  ~KosNumbers() = delete;

private:
  friend ::rust::layout;
  struct layout {
    static ::std::size_t size() noexcept;
    static ::std::size_t align() noexcept;
  };
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KosNumbers

#ifndef CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KosSigner
#define CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KosSigner
struct KosSigner final : public ::rust::Opaque {
  ~KosSigner() = delete;

private:
  friend ::rust::layout;
  struct layout {
    static ::std::size_t size() noexcept;
    static ::std::size_t align() noexcept;
  };
};
#endif // CXXBRIDGE1_STRUCT_craby$koscraby$bridging$KosSigner

extern "C" {
::std::size_t craby$koscraby$bridging$cxxbridge1$197$KosCraby$operator$sizeof() noexcept;
::std::size_t craby$koscraby$bridging$cxxbridge1$197$KosCraby$operator$alignof() noexcept;
::std::size_t craby$koscraby$bridging$cxxbridge1$197$KosNumbers$operator$sizeof() noexcept;
::std::size_t craby$koscraby$bridging$cxxbridge1$197$KosNumbers$operator$alignof() noexcept;
::std::size_t craby$koscraby$bridging$cxxbridge1$197$KosSigner$operator$sizeof() noexcept;
::std::size_t craby$koscraby$bridging$cxxbridge1$197$KosSigner$operator$alignof() noexcept;

::craby::koscraby::bridging::KosCraby *craby$koscraby$bridging$cxxbridge1$197$create_kos_craby(::std::size_t id, ::rust::Str data_path) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_decrypt(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str data, ::rust::Str password, double iterations, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_encrypt_with_cbc(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str data, ::rust::Str password, double iterations, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_encrypt_with_cfb(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str data, ::rust::Str password, double iterations, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_encrypt_with_gcm(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str data, ::rust::Str password, double iterations, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_generate_mnemonic(::craby::koscraby::bridging::KosCraby &it_, double size, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_generate_wallet_from_mnemonic(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str mnemonic, double chain_id, double index, ::craby::koscraby::bridging::NullableWalletOptions *options, ::craby::koscraby::bridging::KOSAccount *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_generate_wallet_from_private_key(::craby::koscraby::bridging::KosCraby &it_, double chain_id, ::rust::Str private_key, ::craby::koscraby::bridging::NullableWalletOptions *options, ::craby::koscraby::bridging::KOSAccount *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_get_path_by_chain(::craby::koscraby::bridging::KosCraby &it_, double chain_id, double index, bool use_legacy_path, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_get_supported_chains(::craby::koscraby::bridging::KosCraby &it_, ::rust::Vec<double> *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_is_chain_supported(::craby::koscraby::bridging::KosCraby &it_, double chain_id, bool *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_sign_message(::craby::koscraby::bridging::KosCraby &it_, ::craby::koscraby::bridging::KOSAccount *account, ::rust::Str message_hex, bool legacy, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_sign_transaction(::craby::koscraby::bridging::KosCraby &it_, ::craby::koscraby::bridging::KOSAccount *account, ::rust::Str raw, ::craby::koscraby::bridging::NullableTransactionOptions *options, ::craby::koscraby::bridging::KOSTransaction *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_craby_validate_mnemonic(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str mnemonic, bool *return$) noexcept;

::craby::koscraby::bridging::KosNumbers *craby$koscraby$bridging$cxxbridge1$197$create_kos_numbers(::std::size_t id, ::rust::Str data_path) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_absolute(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *value, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_add(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *lhs, ::craby::koscraby::bridging::BigNumber *rhs, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_decrement(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *value, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_divide(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *lhs, ::craby::koscraby::bridging::BigNumber *rhs, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_increment(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *value, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_equal(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *lhs, ::craby::koscraby::bridging::BigNumber *rhs, bool *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_gt(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *lhs, ::craby::koscraby::bridging::BigNumber *rhs, bool *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_gte(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *lhs, ::craby::koscraby::bridging::BigNumber *rhs, bool *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_lt(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *lhs, ::craby::koscraby::bridging::BigNumber *rhs, bool *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_lte(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *lhs, ::craby::koscraby::bridging::BigNumber *rhs, bool *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_negative(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *value, bool *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_positive(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *value, bool *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_zero(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *value, bool *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_multiply(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *lhs, ::craby::koscraby::bridging::BigNumber *rhs, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_new(::craby::koscraby::bridging::KosNumbers &it_, ::rust::Str value, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_new_zero(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_pow(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *base, ::craby::koscraby::bridging::BigNumber *exponent, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_string(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *value, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_subtract(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber *lhs, ::craby::koscraby::bridging::BigNumber *rhs, ::craby::koscraby::bridging::BigNumber *return$) noexcept;

::craby::koscraby::bridging::KosSigner *craby$koscraby$bridging$cxxbridge1$197$create_kos_signer(::std::size_t id, ::rust::Str data_path) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_signer_derive_xpub(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Str derivation_path, ::rust::Vec<::std::uint8_t> *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_signer_ecies_decrypt(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Vec<::std::uint8_t> *msg, ::rust::Vec<::std::uint8_t> *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_signer_ecies_encrypt(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Vec<::std::uint8_t> *msg, ::rust::Vec<::std::uint8_t> *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_signer_generate_xpub(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Vec<::std::uint8_t> *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_signer_get_xpub_as_string(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_signer_hmac_sha_256(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Str derivation_path, ::rust::Vec<::std::uint8_t> *msg, ::rust::Vec<::std::uint8_t> *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_signer_sign_ecdsa(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Str derivation_path, ::rust::Vec<::std::uint8_t> *msg, ::rust::Vec<::std::uint8_t> *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_signer_sign_ecdsa_recoverable(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Vec<::std::uint8_t> *msg, ::rust::Vec<::std::uint8_t> *return$) noexcept;

::rust::repr::PtrLen craby$koscraby$bridging$cxxbridge1$197$kos_signer_slip_77_master_blinding_key(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Vec<::std::uint8_t> *return$) noexcept;
} // extern "C"

::std::size_t KosCraby::layout::size() noexcept {
  return craby$koscraby$bridging$cxxbridge1$197$KosCraby$operator$sizeof();
}

::std::size_t KosCraby::layout::align() noexcept {
  return craby$koscraby$bridging$cxxbridge1$197$KosCraby$operator$alignof();
}

::std::size_t KosNumbers::layout::size() noexcept {
  return craby$koscraby$bridging$cxxbridge1$197$KosNumbers$operator$sizeof();
}

::std::size_t KosNumbers::layout::align() noexcept {
  return craby$koscraby$bridging$cxxbridge1$197$KosNumbers$operator$alignof();
}

::std::size_t KosSigner::layout::size() noexcept {
  return craby$koscraby$bridging$cxxbridge1$197$KosSigner$operator$sizeof();
}

::std::size_t KosSigner::layout::align() noexcept {
  return craby$koscraby$bridging$cxxbridge1$197$KosSigner$operator$alignof();
}

::rust::Box<::craby::koscraby::bridging::KosCraby> createKosCraby(::std::size_t id, ::rust::Str data_path) noexcept {
  return ::rust::Box<::craby::koscraby::bridging::KosCraby>::from_raw(craby$koscraby$bridging$cxxbridge1$197$create_kos_craby(id, data_path));
}

::rust::String decrypt(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str data, ::rust::Str password, double iterations) {
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_decrypt(it_, data, password, iterations, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::String encryptWithCbc(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str data, ::rust::Str password, double iterations) {
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_encrypt_with_cbc(it_, data, password, iterations, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::String encryptWithCfb(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str data, ::rust::Str password, double iterations) {
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_encrypt_with_cfb(it_, data, password, iterations, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::String encryptWithGcm(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str data, ::rust::Str password, double iterations) {
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_encrypt_with_gcm(it_, data, password, iterations, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::String generateMnemonic(::craby::koscraby::bridging::KosCraby &it_, double size) {
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_generate_mnemonic(it_, size, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::KOSAccount generateWalletFromMnemonic(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str mnemonic, double chain_id, double index, ::craby::koscraby::bridging::NullableWalletOptions options) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::NullableWalletOptions> options$(::std::move(options));
  ::rust::MaybeUninit<::craby::koscraby::bridging::KOSAccount> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_generate_wallet_from_mnemonic(it_, mnemonic, chain_id, index, &options$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::KOSAccount generateWalletFromPrivateKey(::craby::koscraby::bridging::KosCraby &it_, double chain_id, ::rust::Str private_key, ::craby::koscraby::bridging::NullableWalletOptions options) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::NullableWalletOptions> options$(::std::move(options));
  ::rust::MaybeUninit<::craby::koscraby::bridging::KOSAccount> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_generate_wallet_from_private_key(it_, chain_id, private_key, &options$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::String getPathByChain(::craby::koscraby::bridging::KosCraby &it_, double chain_id, double index, bool use_legacy_path) {
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_get_path_by_chain(it_, chain_id, index, use_legacy_path, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Vec<double> getSupportedChains(::craby::koscraby::bridging::KosCraby &it_) {
  ::rust::MaybeUninit<::rust::Vec<double>> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_get_supported_chains(it_, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool isChainSupported(::craby::koscraby::bridging::KosCraby &it_, double chain_id) {
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_is_chain_supported(it_, chain_id, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::String signMessage(::craby::koscraby::bridging::KosCraby &it_, ::craby::koscraby::bridging::KOSAccount account, ::rust::Str message_hex, bool legacy) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::KOSAccount> account$(::std::move(account));
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_sign_message(it_, &account$.value, message_hex, legacy, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::KOSTransaction signTransaction(::craby::koscraby::bridging::KosCraby &it_, ::craby::koscraby::bridging::KOSAccount account, ::rust::Str raw, ::craby::koscraby::bridging::NullableTransactionOptions options) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::KOSAccount> account$(::std::move(account));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::NullableTransactionOptions> options$(::std::move(options));
  ::rust::MaybeUninit<::craby::koscraby::bridging::KOSTransaction> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_sign_transaction(it_, &account$.value, raw, &options$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool validateMnemonic(::craby::koscraby::bridging::KosCraby &it_, ::rust::Str mnemonic) {
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_craby_validate_mnemonic(it_, mnemonic, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Box<::craby::koscraby::bridging::KosNumbers> createKosNumbers(::std::size_t id, ::rust::Str data_path) noexcept {
  return ::rust::Box<::craby::koscraby::bridging::KosNumbers>::from_raw(craby$koscraby$bridging$cxxbridge1$197$create_kos_numbers(id, data_path));
}

::craby::koscraby::bridging::BigNumber bigNumberAbsolute(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber value) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> value$(::std::move(value));
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_absolute(it_, &value$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::BigNumber bigNumberAdd(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber lhs, ::craby::koscraby::bridging::BigNumber rhs) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> lhs$(::std::move(lhs));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> rhs$(::std::move(rhs));
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_add(it_, &lhs$.value, &rhs$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::BigNumber bigNumberDecrement(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber value) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> value$(::std::move(value));
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_decrement(it_, &value$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::BigNumber bigNumberDivide(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber lhs, ::craby::koscraby::bridging::BigNumber rhs) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> lhs$(::std::move(lhs));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> rhs$(::std::move(rhs));
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_divide(it_, &lhs$.value, &rhs$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::BigNumber bigNumberIncrement(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber value) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> value$(::std::move(value));
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_increment(it_, &value$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool bigNumberIsEqual(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber lhs, ::craby::koscraby::bridging::BigNumber rhs) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> lhs$(::std::move(lhs));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> rhs$(::std::move(rhs));
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_equal(it_, &lhs$.value, &rhs$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool bigNumberIsGt(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber lhs, ::craby::koscraby::bridging::BigNumber rhs) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> lhs$(::std::move(lhs));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> rhs$(::std::move(rhs));
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_gt(it_, &lhs$.value, &rhs$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool bigNumberIsGte(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber lhs, ::craby::koscraby::bridging::BigNumber rhs) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> lhs$(::std::move(lhs));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> rhs$(::std::move(rhs));
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_gte(it_, &lhs$.value, &rhs$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool bigNumberIsLt(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber lhs, ::craby::koscraby::bridging::BigNumber rhs) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> lhs$(::std::move(lhs));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> rhs$(::std::move(rhs));
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_lt(it_, &lhs$.value, &rhs$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool bigNumberIsLte(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber lhs, ::craby::koscraby::bridging::BigNumber rhs) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> lhs$(::std::move(lhs));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> rhs$(::std::move(rhs));
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_lte(it_, &lhs$.value, &rhs$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool bigNumberIsNegative(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber value) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> value$(::std::move(value));
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_negative(it_, &value$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool bigNumberIsPositive(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber value) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> value$(::std::move(value));
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_positive(it_, &value$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

bool bigNumberIsZero(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber value) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> value$(::std::move(value));
  ::rust::MaybeUninit<bool> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_is_zero(it_, &value$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::BigNumber bigNumberMultiply(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber lhs, ::craby::koscraby::bridging::BigNumber rhs) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> lhs$(::std::move(lhs));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> rhs$(::std::move(rhs));
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_multiply(it_, &lhs$.value, &rhs$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::BigNumber bigNumberNew(::craby::koscraby::bridging::KosNumbers &it_, ::rust::Str value) {
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_new(it_, value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::BigNumber bigNumberNewZero(::craby::koscraby::bridging::KosNumbers &it_) {
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_new_zero(it_, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::BigNumber bigNumberPow(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber base, ::craby::koscraby::bridging::BigNumber exponent) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> base$(::std::move(base));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> exponent$(::std::move(exponent));
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_pow(it_, &base$.value, &exponent$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::String bigNumberString(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber value) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> value$(::std::move(value));
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_string(it_, &value$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::craby::koscraby::bridging::BigNumber bigNumberSubtract(::craby::koscraby::bridging::KosNumbers &it_, ::craby::koscraby::bridging::BigNumber lhs, ::craby::koscraby::bridging::BigNumber rhs) {
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> lhs$(::std::move(lhs));
  ::rust::ManuallyDrop<::craby::koscraby::bridging::BigNumber> rhs$(::std::move(rhs));
  ::rust::MaybeUninit<::craby::koscraby::bridging::BigNumber> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_numbers_big_number_subtract(it_, &lhs$.value, &rhs$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Box<::craby::koscraby::bridging::KosSigner> createKosSigner(::std::size_t id, ::rust::Str data_path) noexcept {
  return ::rust::Box<::craby::koscraby::bridging::KosSigner>::from_raw(craby$koscraby$bridging$cxxbridge1$197$create_kos_signer(id, data_path));
}

::rust::Vec<::std::uint8_t> deriveXpub(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Str derivation_path) {
  ::rust::MaybeUninit<::rust::Vec<::std::uint8_t>> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_signer_derive_xpub(it_, mnemonic, passphrase, is_mainnet, index, derivation_path, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Vec<::std::uint8_t> eciesDecrypt(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Vec<::std::uint8_t> msg) {
  ::rust::ManuallyDrop<::rust::Vec<::std::uint8_t>> msg$(::std::move(msg));
  ::rust::MaybeUninit<::rust::Vec<::std::uint8_t>> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_signer_ecies_decrypt(it_, mnemonic, passphrase, is_mainnet, index, &msg$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Vec<::std::uint8_t> eciesEncrypt(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Vec<::std::uint8_t> msg) {
  ::rust::ManuallyDrop<::rust::Vec<::std::uint8_t>> msg$(::std::move(msg));
  ::rust::MaybeUninit<::rust::Vec<::std::uint8_t>> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_signer_ecies_encrypt(it_, mnemonic, passphrase, is_mainnet, index, &msg$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Vec<::std::uint8_t> generateXpub(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index) {
  ::rust::MaybeUninit<::rust::Vec<::std::uint8_t>> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_signer_generate_xpub(it_, mnemonic, passphrase, is_mainnet, index, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::String getXpubAsString(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index) {
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_signer_get_xpub_as_string(it_, mnemonic, passphrase, is_mainnet, index, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Vec<::std::uint8_t> hmacSha256(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Str derivation_path, ::rust::Vec<::std::uint8_t> msg) {
  ::rust::ManuallyDrop<::rust::Vec<::std::uint8_t>> msg$(::std::move(msg));
  ::rust::MaybeUninit<::rust::Vec<::std::uint8_t>> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_signer_hmac_sha_256(it_, mnemonic, passphrase, is_mainnet, index, derivation_path, &msg$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Vec<::std::uint8_t> signEcdsa(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Str derivation_path, ::rust::Vec<::std::uint8_t> msg) {
  ::rust::ManuallyDrop<::rust::Vec<::std::uint8_t>> msg$(::std::move(msg));
  ::rust::MaybeUninit<::rust::Vec<::std::uint8_t>> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_signer_sign_ecdsa(it_, mnemonic, passphrase, is_mainnet, index, derivation_path, &msg$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Vec<::std::uint8_t> signEcdsaRecoverable(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index, ::rust::Vec<::std::uint8_t> msg) {
  ::rust::ManuallyDrop<::rust::Vec<::std::uint8_t>> msg$(::std::move(msg));
  ::rust::MaybeUninit<::rust::Vec<::std::uint8_t>> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_signer_sign_ecdsa_recoverable(it_, mnemonic, passphrase, is_mainnet, index, &msg$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::Vec<::std::uint8_t> slip77MasterBlindingKey(::craby::koscraby::bridging::KosSigner &it_, ::rust::Str mnemonic, ::rust::Str passphrase, bool is_mainnet, double index) {
  ::rust::MaybeUninit<::rust::Vec<::std::uint8_t>> return$;
  ::rust::repr::PtrLen error$ = craby$koscraby$bridging$cxxbridge1$197$kos_signer_slip_77_master_blinding_key(it_, mnemonic, passphrase, is_mainnet, index, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}
} // namespace bridging
} // namespace koscraby
} // namespace craby

extern "C" {
::craby::koscraby::bridging::KosCraby *cxxbridge1$box$craby$koscraby$bridging$KosCraby$alloc() noexcept;
void cxxbridge1$box$craby$koscraby$bridging$KosCraby$dealloc(::craby::koscraby::bridging::KosCraby *) noexcept;
void cxxbridge1$box$craby$koscraby$bridging$KosCraby$drop(::rust::Box<::craby::koscraby::bridging::KosCraby> *ptr) noexcept;

::craby::koscraby::bridging::KosNumbers *cxxbridge1$box$craby$koscraby$bridging$KosNumbers$alloc() noexcept;
void cxxbridge1$box$craby$koscraby$bridging$KosNumbers$dealloc(::craby::koscraby::bridging::KosNumbers *) noexcept;
void cxxbridge1$box$craby$koscraby$bridging$KosNumbers$drop(::rust::Box<::craby::koscraby::bridging::KosNumbers> *ptr) noexcept;

::craby::koscraby::bridging::KosSigner *cxxbridge1$box$craby$koscraby$bridging$KosSigner$alloc() noexcept;
void cxxbridge1$box$craby$koscraby$bridging$KosSigner$dealloc(::craby::koscraby::bridging::KosSigner *) noexcept;
void cxxbridge1$box$craby$koscraby$bridging$KosSigner$drop(::rust::Box<::craby::koscraby::bridging::KosSigner> *ptr) noexcept;
} // extern "C"

namespace rust {
inline namespace cxxbridge1 {
template <>
::craby::koscraby::bridging::KosCraby *Box<::craby::koscraby::bridging::KosCraby>::allocation::alloc() noexcept {
  return cxxbridge1$box$craby$koscraby$bridging$KosCraby$alloc();
}
template <>
void Box<::craby::koscraby::bridging::KosCraby>::allocation::dealloc(::craby::koscraby::bridging::KosCraby *ptr) noexcept {
  cxxbridge1$box$craby$koscraby$bridging$KosCraby$dealloc(ptr);
}
template <>
void Box<::craby::koscraby::bridging::KosCraby>::drop() noexcept {
  cxxbridge1$box$craby$koscraby$bridging$KosCraby$drop(this);
}
template <>
::craby::koscraby::bridging::KosNumbers *Box<::craby::koscraby::bridging::KosNumbers>::allocation::alloc() noexcept {
  return cxxbridge1$box$craby$koscraby$bridging$KosNumbers$alloc();
}
template <>
void Box<::craby::koscraby::bridging::KosNumbers>::allocation::dealloc(::craby::koscraby::bridging::KosNumbers *ptr) noexcept {
  cxxbridge1$box$craby$koscraby$bridging$KosNumbers$dealloc(ptr);
}
template <>
void Box<::craby::koscraby::bridging::KosNumbers>::drop() noexcept {
  cxxbridge1$box$craby$koscraby$bridging$KosNumbers$drop(this);
}
template <>
::craby::koscraby::bridging::KosSigner *Box<::craby::koscraby::bridging::KosSigner>::allocation::alloc() noexcept {
  return cxxbridge1$box$craby$koscraby$bridging$KosSigner$alloc();
}
template <>
void Box<::craby::koscraby::bridging::KosSigner>::allocation::dealloc(::craby::koscraby::bridging::KosSigner *ptr) noexcept {
  cxxbridge1$box$craby$koscraby$bridging$KosSigner$dealloc(ptr);
}
template <>
void Box<::craby::koscraby::bridging::KosSigner>::drop() noexcept {
  cxxbridge1$box$craby$koscraby$bridging$KosSigner$drop(this);
}
} // namespace cxxbridge1
} // namespace rust
