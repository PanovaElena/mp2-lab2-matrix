#include <sstream>
#include <stdexcept>
#include <utility>

#include "gtest.h"
#include "tmatrix.h"

TEST(TDynamicVector, can_create_vector_with_positive_length)
{
  ASSERT_NO_THROW(TDynamicVector<int> v(5));
}

TEST(TDynamicVector, cant_create_too_large_vector)
{
  ASSERT_ANY_THROW(TDynamicVector<int> v(MAX_VECTOR_SIZE + 1));
}

TEST(TDynamicVector, throws_when_create_vector_with_negative_length)
{
  ASSERT_ANY_THROW(TDynamicVector<int> v(-5));
}

TEST(TDynamicVector, throws_when_create_vector_with_zero_length)
{
  ASSERT_THROW(TDynamicVector<int> v(0), std::out_of_range);
}

TEST(TDynamicVector, default_constructed_vector_has_size_one_and_zero_element)
{
  TDynamicVector<int> v;

  EXPECT_EQ(size_t(1), v.size());
  EXPECT_EQ(0, v[0]);
}

TEST(TDynamicVector, can_create_vector_from_array)
{
  int source[] = { 2, 4, 6, 8 };
  TDynamicVector<int> v(source, 4);

  ASSERT_EQ(size_t(4), v.size());
  for (size_t i = 0; i < v.size(); i++)
    EXPECT_EQ(source[i], v[i]);

  // Вектор хранит собственную копию массива
  source[0] = 100;
  EXPECT_EQ(2, v[0]);
}

TEST(TDynamicVector, can_create_copied_vector)
{
  TDynamicVector<int> v(10);

  ASSERT_NO_THROW(TDynamicVector<int> v1(v));
}

TEST(TDynamicVector, can_move_vector_using_move_constructor)
{
  TDynamicVector<int> source(4);
  for (size_t i = 0; i < source.size(); i++)
    source[i] = static_cast<int>(i + 1);

  TDynamicVector<int> moved(std::move(source));

  ASSERT_EQ(size_t(4), moved.size());
  for (size_t i = 0; i < moved.size(); i++)
    EXPECT_EQ(static_cast<int>(i + 1), moved[i]);

  
  EXPECT_EQ(size_t(0), source.size());
  EXPECT_THROW(source.at(0), std::out_of_range);


  source = TDynamicVector<int>(2);
  source[0] = 7;
  source[1] = 8;
  EXPECT_EQ(size_t(2), source.size());
  EXPECT_EQ(7, source[0]);
  EXPECT_EQ(8, source[1]);
  EXPECT_EQ(1, moved[0]);
  EXPECT_EQ(4, moved[3]);
}

TEST(TDynamicVector, can_move_vector_using_move_operator)
{
  TDynamicVector<int> source(3);
  source[0] = 10;
  source[1] = 20;
  source[2] = 30;

  TDynamicVector<int> target(5);
  for (size_t i = 0; i < target.size(); i++)
    target[i] = -1;

  target = std::move(source);

  ASSERT_EQ(size_t(3), target.size());
  EXPECT_EQ(10, target[0]);
  EXPECT_EQ(20, target[1]);
  EXPECT_EQ(30, target[2]);

  EXPECT_EQ(size_t(0), source.size());
  EXPECT_THROW(source.at(0), std::out_of_range);

  // Вектор можно снова заполнить после перемещения
  source = TDynamicVector<int>(2);
  source[0] = 5;
  source[1] = 6;
  EXPECT_EQ(size_t(2), source.size());
  EXPECT_EQ(5, source[0]);
  EXPECT_EQ(6, source[1]);
  EXPECT_EQ(10, target[0]);
}

TEST(TDynamicVector, can_self_move_assign)
{
  TDynamicVector<int> v(3);
  v[0] = 1;
  v[1] = 2;
  v[2] = 3;

  TDynamicVector<int>& alias = v;
  v = std::move(alias);

  EXPECT_EQ(size_t(3), v.size());
  EXPECT_EQ(1, v[0]);
  EXPECT_EQ(2, v[1]);
  EXPECT_EQ(3, v[2]);
}

TEST(TDynamicVector, copied_vector_is_equal_to_source_one)
{
  TDynamicVector<int> v(5);
  for (size_t i = 0; i < v.size(); i++)
    v[i] = static_cast<int>(i * 2 + 1);

  TDynamicVector<int> copy(v);

  EXPECT_EQ(v, copy);
  ASSERT_EQ(v.size(), copy.size());
  for (size_t i = 0; i < v.size(); i++)
    EXPECT_EQ(v[i], copy[i]);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
  TDynamicVector<int> v(4);
  for (size_t i = 0; i < v.size(); i++)
    v[i] = static_cast<int>(i + 1);

  TDynamicVector<int> copy(v);
  copy[0] = 100;

  EXPECT_EQ(100, copy[0]);
  EXPECT_EQ(1, v[0]);
  EXPECT_NE(v, copy);

  v[1] = 200;
  EXPECT_EQ(2, copy[1]);
}

TEST(TDynamicVector, can_get_size)
{
  TDynamicVector<int> v(4);

  EXPECT_EQ(size_t(4), v.size());
}

TEST(TDynamicVector, can_set_and_get_element)
{
  TDynamicVector<int> v(4);
  v[0] = 4;
  v[3] = 7;

  EXPECT_EQ(4, v[0]);
  EXPECT_EQ(7, v[3]);

  const TDynamicVector<int>& cv = v;
  EXPECT_EQ(4, cv[0]);
  EXPECT_EQ(7, cv[3]);
}

TEST(TDynamicVector, at_returns_element_and_supports_writing)
{
  TDynamicVector<int> v(3);
  v.at(1) = 42;

  EXPECT_EQ(42, v.at(1));
  const TDynamicVector<int>& cv = v;
  EXPECT_EQ(42, cv.at(1));
  EXPECT_EQ(0, cv.at(0));
}

TEST(TDynamicVector, throws_when_set_element_with_negative_index)
{
  TDynamicVector<int> v(4);
  const size_t negative = static_cast<size_t>(-1);

  ASSERT_THROW(v.at(negative) = 4, std::out_of_range);
  ASSERT_THROW(v[negative] = 4, std::out_of_range);
  const TDynamicVector<int>& cv = v;
  ASSERT_THROW(cv.at(negative), std::out_of_range);
  ASSERT_THROW(cv[negative], std::out_of_range);
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
  TDynamicVector<int> v(4);

  ASSERT_THROW(v.at(v.size()) = 4, std::out_of_range);
  ASSERT_THROW(v.at(v.size() + 10) = 4, std::out_of_range);
  ASSERT_THROW(v[v.size()] = 4, std::out_of_range);
  const TDynamicVector<int>& cv = v;
  ASSERT_THROW(cv.at(v.size()), std::out_of_range);
  ASSERT_THROW(cv[v.size()], std::out_of_range);
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
  TDynamicVector<int> v(3);
  v[0] = 1;
  v[1] = 2;
  v[2] = 3;

  TDynamicVector<int>& alias = v;
  v = alias;

  EXPECT_EQ(size_t(3), v.size());
  EXPECT_EQ(1, v[0]);
  EXPECT_EQ(2, v[1]);
  EXPECT_EQ(3, v[2]);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
  TDynamicVector<int> a(3), b(3);
  for (size_t i = 0; i < a.size(); i++)
  {
    a[i] = static_cast<int>(i + 1);
    b[i] = static_cast<int>((i + 1) * 10);
  }

  a = b;

  EXPECT_EQ(b, a);
  EXPECT_EQ(10, a[0]);
  EXPECT_EQ(30, a[2]);

  // Результат присваивания хранит собственную память
  b[0] = -5;
  EXPECT_EQ(10, a[0]);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
  TDynamicVector<int> a(2);
  a[0] = 1;
  a[1] = 2;

  TDynamicVector<int> b(4);
  for (size_t i = 0; i < b.size(); i++)
    b[i] = static_cast<int>(i + 10);

  a = b;

  EXPECT_EQ(size_t(4), a.size());
  EXPECT_EQ(b, a);
  EXPECT_EQ(10, a[0]);
  EXPECT_EQ(13, a[3]);
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
  TDynamicVector<int> a(5);
  for (size_t i = 0; i < a.size(); i++)
    a[i] = static_cast<int>(i + 1);

  TDynamicVector<int> b(2);
  b[0] = 7;
  b[1] = 8;

  a = b;

  EXPECT_EQ(size_t(2), a.size());
  EXPECT_EQ(b, a);
  EXPECT_EQ(7, a[0]);
  EXPECT_EQ(8, a[1]);
  EXPECT_EQ(7, b[0]);
}

TEST(TDynamicVector, compare_equal_vectors_return_true)
{
  TDynamicVector<int> a(4), b(4);
  for (size_t i = 0; i < a.size(); i++)
  {
    a[i] = static_cast<int>(i * 3);
    b[i] = static_cast<int>(i * 3);
  }

  EXPECT_TRUE(a == b);
  EXPECT_FALSE(a != b);
}

TEST(TDynamicVector, compare_vector_with_itself_return_true)
{
  TDynamicVector<int> a(4);
  for (size_t i = 0; i < a.size(); i++)
    a[i] = static_cast<int>(i + 1);

  EXPECT_TRUE(a == a);
  EXPECT_FALSE(a != a);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
  TDynamicVector<int> a(3), b(4);

  EXPECT_FALSE(a == b);
  EXPECT_TRUE(a != b);
}

TEST(TDynamicVector, vectors_with_different_elements_are_not_equal)
{
  TDynamicVector<int> a(3), b(3);
  a[0] = b[0] = 1;
  a[1] = 2;
  b[1] = 3;
  a[2] = b[2] = 5;

  EXPECT_FALSE(a == b);
  EXPECT_TRUE(a != b);
}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
  TDynamicVector<int> v(4);
  for (size_t i = 0; i < v.size(); i++)
    v[i] = static_cast<int>(i + 1);
  TDynamicVector<int> original(v);

  TDynamicVector<int> result = v + 10;

  ASSERT_EQ(size_t(4), result.size());
  EXPECT_EQ(11, result[0]);
  EXPECT_EQ(12, result[1]);
  EXPECT_EQ(13, result[2]);
  EXPECT_EQ(14, result[3]);
  EXPECT_EQ(original, v);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
  TDynamicVector<int> v(4);
  for (size_t i = 0; i < v.size(); i++)
    v[i] = static_cast<int>((i + 1) * 10);
  TDynamicVector<int> original(v);

  TDynamicVector<int> result = v - 5;

  ASSERT_EQ(size_t(4), result.size());
  EXPECT_EQ(5, result[0]);
  EXPECT_EQ(15, result[1]);
  EXPECT_EQ(25, result[2]);
  EXPECT_EQ(35, result[3]);
  EXPECT_EQ(original, v);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
  TDynamicVector<int> v(4);
  for (size_t i = 0; i < v.size(); i++)
    v[i] = static_cast<int>(i + 1);
  TDynamicVector<int> original(v);

  TDynamicVector<int> result = v * 3;

  ASSERT_EQ(size_t(4), result.size());
  EXPECT_EQ(3, result[0]);
  EXPECT_EQ(6, result[1]);
  EXPECT_EQ(9, result[2]);
  EXPECT_EQ(12, result[3]);
  EXPECT_EQ(original, v);
}

TEST(TDynamicVector, scalar_multiplication_works_with_fractional_scalar)
{
  TDynamicVector<double> v(3);
  v[0] = 1.0;
  v[1] = 2.5;
  v[2] = -4.0;

  TDynamicVector<double> result = v * 2.0;

  ASSERT_EQ(size_t(3), result.size());
  EXPECT_DOUBLE_EQ(2.0, result[0]);
  EXPECT_DOUBLE_EQ(5.0, result[1]);
  EXPECT_DOUBLE_EQ(-8.0, result[2]);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
  TDynamicVector<int> a(3), b(3);
  for (size_t i = 0; i < a.size(); i++)
  {
    a[i] = static_cast<int>(i + 1);
    b[i] = static_cast<int>((i + 1) * 10);
  }
  TDynamicVector<int> aCopy(a), bCopy(b);

  TDynamicVector<int> result = a + b;

  ASSERT_EQ(size_t(3), result.size());
  EXPECT_EQ(11, result[0]);
  EXPECT_EQ(22, result[1]);
  EXPECT_EQ(33, result[2]);
  EXPECT_EQ(aCopy, a);
  EXPECT_EQ(bCopy, b);
}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
  TDynamicVector<int> a(2), b(3);

  ASSERT_THROW(a + b, std::invalid_argument);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
  TDynamicVector<int> a(3), b(3);
  for (size_t i = 0; i < a.size(); i++)
  {
    a[i] = static_cast<int>((i + 1) * 10);
    b[i] = static_cast<int>(i + 1);
  }
  TDynamicVector<int> aCopy(a), bCopy(b);

  TDynamicVector<int> result = a - b;

  ASSERT_EQ(size_t(3), result.size());
  EXPECT_EQ(9, result[0]);
  EXPECT_EQ(18, result[1]);
  EXPECT_EQ(27, result[2]);
  EXPECT_EQ(aCopy, a);
  EXPECT_EQ(bCopy, b);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
  TDynamicVector<int> a(2), b(3);

  ASSERT_THROW(a - b, std::invalid_argument);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
  TDynamicVector<int> a(3), b(3);
  a[0] = 1; a[1] = 2; a[2] = 3;
  b[0] = 4; b[1] = 5; b[2] = 6;
  TDynamicVector<int> aCopy(a), bCopy(b);

  // Скалярное произведение: 1*4 + 2*5 + 3*6 = 32
  EXPECT_EQ(32, a * b);
  EXPECT_EQ(aCopy, a);
  EXPECT_EQ(bCopy, b);
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
  TDynamicVector<int> a(2), b(3);

  ASSERT_THROW(a * b, std::invalid_argument);
}

TEST(TDynamicVector, swap_exchanges_contents_and_sizes)
{
  TDynamicVector<int> a(2), b(3);
  a[0] = 1;
  a[1] = 2;
  b[0] = 10;
  b[1] = 20;
  b[2] = 30;

  swap(a, b);

  ASSERT_EQ(size_t(3), a.size());
  EXPECT_EQ(10, a[0]);
  EXPECT_EQ(20, a[1]);
  EXPECT_EQ(30, a[2]);
  ASSERT_EQ(size_t(2), b.size());
  EXPECT_EQ(1, b[0]);
  EXPECT_EQ(2, b[1]);
}

TEST(TDynamicVector, can_read_vector)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> expected(5);
  for (int i = 0; i < 5; i++) expected[i] = i + 1;

  std::stringstream sstr;
  sstr << "1 2 3 4 5\n";
  sstr >> v;

  EXPECT_EQ(expected, v);
}

TEST(TDynamicVector, can_write_vector)
{
  TDynamicVector<int> v(5);
  for (int i = 0; i < 5; i++) v[i] = i + 1;
  std::string expected = "1 2 3 4 5 ";

  std::stringstream sstr;
  sstr << v;

  EXPECT_EQ(expected, sstr.str());
}
