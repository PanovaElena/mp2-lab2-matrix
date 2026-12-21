#include <sstream>
#include <stdexcept>
#include <utility>

#include "tmatrix.h"

#include <gtest.h>

namespace
{
  TDynamicMatrix<int> makeMatrix(size_t n, const int* values)
  {
    TDynamicMatrix<int> m(n);
    for (size_t i = 0; i < n; i++)
      for (size_t j = 0; j < n; j++)
        m[i][j] = values[i * n + j];
    return m;
  }

  void fillSequential(TDynamicMatrix<int>& m)
  {
    int value = 1;
    for (size_t i = 0; i < m.size(); i++)
      for (size_t j = 0; j < m.size(); j++)
        m[i][j] = value++;
  }
}

TEST(TDynamicMatrix, can_create_matrix_with_positive_length)
{
  ASSERT_NO_THROW(TDynamicMatrix<int> m(5));
}

TEST(TDynamicMatrix, cant_create_too_large_matrix)
{
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(MAX_MATRIX_SIZE + 1));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_negative_length)
{
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(-5));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_zero_length)
{
  ASSERT_THROW(TDynamicMatrix<int> m(0), std::out_of_range);
}

TEST(TDynamicMatrix, default_constructed_matrix_has_size_one_and_zero_element)
{
  TDynamicMatrix<int> m;

  EXPECT_EQ(size_t(1), m.size());
  EXPECT_EQ(0, m[0][0]);
}

TEST(TDynamicMatrix, can_create_copied_matrix)
{
  TDynamicMatrix<int> m(5);

  ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, can_move_matrix_using_move_constructor)
{
  TDynamicMatrix<int> source(3);
  fillSequential(source);
  TDynamicMatrix<int> expected(source);

  TDynamicMatrix<int> moved(std::move(source));

  EXPECT_EQ(expected, moved);
  EXPECT_EQ(size_t(3), moved.size());
  EXPECT_EQ(9, moved[2][2]);
  EXPECT_EQ(size_t(0), source.size());
}

TEST(TDynamicMatrix, can_move_matrix_using_move_operator)
{
  const int data[] = { 1, 2, 3, 4 };
  TDynamicMatrix<int> source = makeMatrix(2, data);
  TDynamicMatrix<int> target(4);
  fillSequential(target);

  target = std::move(source);

  EXPECT_EQ(size_t(2), target.size());
  EXPECT_EQ(1, target[0][0]);
  EXPECT_EQ(4, target[1][1]);
  EXPECT_EQ(size_t(0), source.size());
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
  TDynamicMatrix<int> m(4);
  fillSequential(m);

  TDynamicMatrix<int> copy(m);

  EXPECT_EQ(m, copy);
  ASSERT_EQ(m.size(), copy.size());
  for (size_t i = 0; i < m.size(); i++)
    for (size_t j = 0; j < m.size(); j++)
      EXPECT_EQ(m[i][j], copy[i][j]);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
  TDynamicMatrix<int> m(3);
  fillSequential(m);

  TDynamicMatrix<int> copy(m);
  copy[0][0] = 100;

  EXPECT_EQ(100, copy[0][0]);
  EXPECT_EQ(1, m[0][0]);
  EXPECT_NE(m, copy);

  m[1][1] = -5;
  EXPECT_EQ(5, copy[1][1]);
}

TEST(TDynamicMatrix, can_get_size)
{
  TDynamicMatrix<int> m(4);

  EXPECT_EQ(size_t(4), m.size());
  ASSERT_EQ(size_t(4), m[0].size());
  EXPECT_EQ(size_t(4), m[3].size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
  TDynamicMatrix<int> m(3);
  m[0][0] = 1;
  m[1][2] = 7;
  m[2][1] = -4;

  EXPECT_EQ(1, m[0][0]);
  EXPECT_EQ(7, m[1][2]);
  EXPECT_EQ(-4, m[2][1]);
  EXPECT_EQ(0, m[0][1]);

  const TDynamicMatrix<int>& cm = m;
  EXPECT_EQ(7, cm[1][2]);
  EXPECT_EQ(-4, cm[2][1]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
  TDynamicMatrix<int> m(3);
  const size_t negative = static_cast<size_t>(-1);

  ASSERT_THROW(m[negative][0] = 1, std::out_of_range);
  ASSERT_THROW(m.at(negative)[0] = 1, std::out_of_range);
  const TDynamicMatrix<int>& cm = m;
  ASSERT_THROW(cm[negative], std::out_of_range);
  ASSERT_THROW(cm.at(negative), std::out_of_range);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
  TDynamicMatrix<int> m(3);

  ASSERT_THROW(m[m.size()][0] = 1, std::out_of_range);
  ASSERT_THROW(m.at(m.size())[0] = 1, std::out_of_range);
  ASSERT_THROW(m[0][m.size()] = 1, std::out_of_range);
  ASSERT_THROW(m[0].at(m.size()) = 1, std::out_of_range);

  const TDynamicMatrix<int>& cm = m;
  ASSERT_THROW(cm[m.size()], std::out_of_range);
  ASSERT_THROW(cm.at(m.size()), std::out_of_range);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
  TDynamicMatrix<int> m(3);
  fillSequential(m);
  TDynamicMatrix<int> before(m);

  TDynamicMatrix<int>& alias = m;
  m = alias;

  EXPECT_EQ(size_t(3), m.size());
  EXPECT_EQ(before, m);
  EXPECT_EQ(5, m[1][1]);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
  const int aData[] = { 1, 2, 3, 4 };
  const int bData[] = { 10, 20, 30, 40 };
  TDynamicMatrix<int> a = makeMatrix(2, aData);
  TDynamicMatrix<int> b = makeMatrix(2, bData);

  a = b;

  EXPECT_EQ(b, a);
  EXPECT_EQ(10, a[0][0]);
  EXPECT_EQ(40, a[1][1]);

  // Результат присваивания хранит собственную память
  b[0][0] = -1;
  EXPECT_EQ(10, a[0][0]);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
  const int aData[] = { 1, 2, 3, 4 };
  TDynamicMatrix<int> a = makeMatrix(2, aData);
  TDynamicMatrix<int> b(4);
  fillSequential(b);

  a = b;

  EXPECT_EQ(size_t(4), a.size());
  EXPECT_EQ(b, a);
  EXPECT_EQ(1, a[0][0]);
  EXPECT_EQ(16, a[3][3]);
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
  TDynamicMatrix<int> a(5);
  fillSequential(a);

  const int bData[] = { 7, 8, 9, 10 };
  TDynamicMatrix<int> b = makeMatrix(2, bData);

  a = b;

  EXPECT_EQ(size_t(2), a.size());
  EXPECT_EQ(b, a);
  EXPECT_EQ(7, a[0][0]);
  EXPECT_EQ(10, a[1][1]);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
  TDynamicMatrix<int> a(3), b(3);
  fillSequential(a);
  fillSequential(b);

  EXPECT_TRUE(a == b);
  EXPECT_FALSE(a != b);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
  TDynamicMatrix<int> a(3);
  fillSequential(a);

  EXPECT_TRUE(a == a);
  EXPECT_FALSE(a != a);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
  TDynamicMatrix<int> a(2), b(3);

  EXPECT_FALSE(a == b);
  EXPECT_TRUE(a != b);
}

TEST(TDynamicMatrix, matrices_with_different_elements_are_not_equal)
{
  TDynamicMatrix<int> a(2), b(2);
  a[0][0] = b[0][0] = 1;
  a[0][1] = b[0][1] = 2;
  a[1][0] = 3;
  b[1][0] = 4;
  a[1][1] = b[1][1] = 5;

  EXPECT_FALSE(a == b);
  EXPECT_TRUE(a != b);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
  const int aData[] = { 1, 2, 3, 4 };
  const int bData[] = { 10, 20, 30, 40 };
  const int expectedData[] = { 11, 22, 33, 44 };
  TDynamicMatrix<int> a = makeMatrix(2, aData);
  TDynamicMatrix<int> b = makeMatrix(2, bData);
  TDynamicMatrix<int> aCopy(a), bCopy(b);
  TDynamicMatrix<int> expected = makeMatrix(2, expectedData);

  TDynamicMatrix<int> result = a + b;

  EXPECT_EQ(size_t(2), result.size());
  EXPECT_EQ(expected, result);
  EXPECT_EQ(aCopy, a);
  EXPECT_EQ(bCopy, b);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
  TDynamicMatrix<int> a(2), b(3);

  ASSERT_THROW(a + b, std::invalid_argument);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
  const int aData[] = { 11, 22, 33, 44 };
  const int bData[] = { 10, 20, 30, 40 };
  const int expectedData[] = { 1, 2, 3, 4 };
  TDynamicMatrix<int> a = makeMatrix(2, aData);
  TDynamicMatrix<int> b = makeMatrix(2, bData);
  TDynamicMatrix<int> aCopy(a), bCopy(b);
  TDynamicMatrix<int> expected = makeMatrix(2, expectedData);

  TDynamicMatrix<int> result = a - b;

  EXPECT_EQ(size_t(2), result.size());
  EXPECT_EQ(expected, result);
  EXPECT_EQ(aCopy, a);
  EXPECT_EQ(bCopy, b);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
  TDynamicMatrix<int> a(2), b(3);

  ASSERT_THROW(a - b, std::invalid_argument);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_scalar)
{
  const int data[] = { 1, 2, 3, 4 };
  const int expectedData[] = { 3, 6, 9, 12 };
  TDynamicMatrix<int> m = makeMatrix(2, data);
  TDynamicMatrix<int> original(m);
  TDynamicMatrix<int> expected = makeMatrix(2, expectedData);

  TDynamicMatrix<int> result = m * 3;

  EXPECT_EQ(size_t(2), result.size());
  EXPECT_EQ(expected, result);
  EXPECT_EQ(original, m);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_vector)
{
  const int data[] = { 1, 2, 3, 4 };
  TDynamicMatrix<int> m = makeMatrix(2, data);
  TDynamicVector<int> v(2), expected(2);
  v[0] = 5;
  v[1] = 6;
  expected[0] = 17; // 1*5 + 2*6
  expected[1] = 39; // 3*5 + 4*6

  TDynamicVector<int> result = m * v;

  ASSERT_EQ(size_t(2), result.size());
  EXPECT_EQ(expected, result);
  EXPECT_EQ(5, v[0]);
  EXPECT_EQ(6, v[1]);
}

TEST(TDynamicMatrix, cant_multiply_matrix_by_vector_with_not_equal_size)
{
  TDynamicMatrix<int> m(2);
  TDynamicVector<int> v(3);

  ASSERT_THROW(m * v, std::invalid_argument);
}

TEST(TDynamicMatrix, can_multiply_matrices_with_equal_size)
{
  const int aData[] = { 1, 2, 3, 4 };
  const int bData[] = { 5, 6, 7, 8 };
  const int abData[] = { 19, 22, 43, 50 };
  const int baData[] = { 23, 34, 31, 46 };
  TDynamicMatrix<int> a = makeMatrix(2, aData);
  TDynamicMatrix<int> b = makeMatrix(2, bData);
  TDynamicMatrix<int> aCopy(a), bCopy(b);
  TDynamicMatrix<int> expectedAB = makeMatrix(2, abData);
  TDynamicMatrix<int> expectedBA = makeMatrix(2, baData);

  TDynamicMatrix<int> ab = a * b;
  TDynamicMatrix<int> ba = b * a;

  EXPECT_EQ(size_t(2), ab.size());
  EXPECT_EQ(expectedAB, ab);
  EXPECT_EQ(expectedBA, ba);
  // Умножение матриц в общем случае некоммутативно
  EXPECT_NE(ab, ba);
  EXPECT_EQ(aCopy, a);
  EXPECT_EQ(bCopy, b);
}

TEST(TDynamicMatrix, cant_multiply_matrices_with_not_equal_size)
{
  TDynamicMatrix<int> a(2), b(3);

  ASSERT_THROW(a * b, std::invalid_argument);
}

TEST(TDynamicMatrix, can_read_matrix)
{
  TDynamicMatrix<int> m(3);
  TDynamicMatrix<int> expected(3);
  int value = 1;
  for (size_t i = 0; i < expected.size(); i++)
    for (size_t j = 0; j < expected.size(); j++)
      expected[i][j] = value++;

  std::stringstream sstr;
  sstr << "1 2 3\n4 5 6\n7 8 9\n";
  sstr >> m;

  EXPECT_EQ(expected, m);
}

TEST(TDynamicMatrix, can_write_matrix)
{
  TDynamicMatrix<int> m(3);
  fillSequential(m);
  std::string expected = "1 2 3 \n4 5 6 \n7 8 9 \n";

  std::stringstream sstr;
  sstr << m;

  EXPECT_EQ(expected, sstr.str());
}
