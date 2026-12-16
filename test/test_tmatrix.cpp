#include "tmatrix.h"

#include <gtest.h>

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
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(0));
}

TEST(TDynamicMatrix, can_create_copied_matrix)
{
  TDynamicMatrix<int> m(5);

  ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
  TDynamicMatrix<int> m(3);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      m[i][j] = i * 3 + j;
  TDynamicMatrix<int> m1(m);

  EXPECT_EQ(m, m1);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
  TDynamicMatrix<int> m(3);
  TDynamicMatrix<int> m1(m);
  m1[0][0] = 100;

  EXPECT_NE(&m[0][0], &m1[0][0]);
  EXPECT_EQ(0, m[0][0]);
}

TEST(TDynamicMatrix, can_get_size)
{
  TDynamicMatrix<int> m(4);

  EXPECT_EQ(4, m.size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
  TDynamicMatrix<int> m(3);
  m[1][2] = 7;

  EXPECT_EQ(7, m[1][2]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
  TDynamicMatrix<int> m(3);

  ASSERT_ANY_THROW(m.at(-1).at(0) = 1);
  ASSERT_ANY_THROW(m.at(0).at(-1) = 1);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
  TDynamicMatrix<int> m(3);

  ASSERT_ANY_THROW(m.at(3).at(0) = 1);
  ASSERT_ANY_THROW(m.at(0).at(3) = 1);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
  TDynamicMatrix<int> m(3);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      m[i][j] = i + j;
  TDynamicMatrix<int> expected(m);
  TDynamicMatrix<int>& ref = m;

  ASSERT_NO_THROW(m = ref);
  EXPECT_EQ(expected, m);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
  TDynamicMatrix<int> m1(3), m2(3);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      m2[i][j] = i * j + 1;

  m1 = m2;

  EXPECT_EQ(m2, m1);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
  TDynamicMatrix<int> m1(3), m2(5);
  m1 = m2;

  EXPECT_EQ(5, m1.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
  TDynamicMatrix<int> m1(3), m2(5);
  for (int i = 0; i < 5; i++)
    for (int j = 0; j < 5; j++)
      m2[i][j] = i + j;

  m1 = m2;

  EXPECT_EQ(m2, m1);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
  TDynamicMatrix<int> m1(3), m2(3);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      m1[i][j] = m2[i][j] = i - j;

  EXPECT_TRUE(m1 == m2);
  EXPECT_FALSE(m1 != m2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
  TDynamicMatrix<int> m(3);

  EXPECT_TRUE(m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
  TDynamicMatrix<int> m1(3), m2(4);

  EXPECT_TRUE(m1 != m2);
  EXPECT_FALSE(m1 == m2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
  TDynamicMatrix<int> m1(2), m2(2), expected(2);
  m1[0][0] = 1; m1[0][1] = 2; m1[1][0] = 3; m1[1][1] = 4;
  m2[0][0] = 5; m2[0][1] = 6; m2[1][0] = 7; m2[1][1] = 8;
  expected[0][0] = 6; expected[0][1] = 8; expected[1][0] = 10; expected[1][1] = 12;

  EXPECT_EQ(expected, m1 + m2);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
  TDynamicMatrix<int> m1(3), m2(4);

  ASSERT_ANY_THROW(m1 + m2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
  TDynamicMatrix<int> m1(2), m2(2), expected(2);
  m1[0][0] = 5; m1[0][1] = 6; m1[1][0] = 7; m1[1][1] = 8;
  m2[0][0] = 1; m2[0][1] = 2; m2[1][0] = 3; m2[1][1] = 4;
  expected[0][0] = 4; expected[0][1] = 4; expected[1][0] = 4; expected[1][1] = 4;

  EXPECT_EQ(expected, m1 - m2);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
  TDynamicMatrix<int> m1(3), m2(4);

  ASSERT_ANY_THROW(m1 - m2);
}

TEST(TDynamicMatrix, can_read_matrix)
{
  TDynamicMatrix<int> m(2), expected(2);
  expected[0][0] = 1; expected[0][1] = 2;
  expected[1][0] = 3; expected[1][1] = 4;
  std::stringstream sstr;
  sstr << "1 2\n3 4\n";
  sstr >> m;

  EXPECT_EQ(expected, m);
}

TEST(TDynamicMatrix, can_write_matrix)
{
  TDynamicMatrix<int> m(2);
  m[0][0] = 1; m[0][1] = 2;
  m[1][0] = 3; m[1][1] = 4;
  std::string expected = "1 2 \n3 4 \n";
  std::stringstream sstr;
  sstr << m;

  EXPECT_EQ(expected, sstr.str());
}

TEST(TDynamicMatrix, can_multiply_matrix_by_scalar)
{
  TDynamicMatrix<int> m(2), expected(2);
  m[0][0] = 1; m[0][1] = 2; m[1][0] = 3; m[1][1] = 4;
  expected[0][0] = 3; expected[0][1] = 6; expected[1][0] = 9; expected[1][1] = 12;

  EXPECT_EQ(expected, m * 3);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_vector)
{
  TDynamicMatrix<int> m(2);
  m[0][0] = 1; m[0][1] = 2; m[1][0] = 3; m[1][1] = 4;
  TDynamicVector<int> v(2), expected(2);
  v[0] = 5; v[1] = 6;
  expected[0] = 17; expected[1] = 39;

  EXPECT_EQ(expected, m * v);
}

TEST(TDynamicMatrix, cant_multiply_matrix_by_vector_of_different_size)
{
  TDynamicMatrix<int> m(3);
  TDynamicVector<int> v(4);

  ASSERT_ANY_THROW(m * v);
}

TEST(TDynamicMatrix, can_multiply_matrices_with_equal_size)
{
  TDynamicMatrix<int> m1(2), m2(2), expected(2);
  m1[0][0] = 1; m1[0][1] = 2; m1[1][0] = 3; m1[1][1] = 4;
  m2[0][0] = 5; m2[0][1] = 6; m2[1][0] = 7; m2[1][1] = 8;
  expected[0][0] = 19; expected[0][1] = 22; expected[1][0] = 43; expected[1][1] = 50;

  EXPECT_EQ(expected, m1 * m2);
}

TEST(TDynamicMatrix, cant_multiply_matrices_with_not_equal_size)
{
  TDynamicMatrix<int> m1(3), m2(4);

  ASSERT_ANY_THROW(m1 * m2);
}

TEST(TDynamicMatrix, multiplication_by_identity_gives_same_matrix)
{
  const size_t n = 150; // >= 100, поэтому operator* использует несколько потоков
  TDynamicMatrix<int> m(n), id(n);
  for (size_t i = 0; i < n; i++)
  {
    id[i][i] = 1;
    for (size_t j = 0; j < n; j++)
      m[i][j] = static_cast<int>(i + 2 * j);
  }

  EXPECT_EQ(m, m * id);
  EXPECT_EQ(m, id * m);
}

TEST(TDynamicMatrix, multithreaded_multiplication_equals_single_threaded)
{
  const size_t n = 37; // не делится нацело на число потоков
  TDynamicMatrix<int> a(n), b(n);
  for (size_t i = 0; i < n; i++)
    for (size_t j = 0; j < n; j++)
    {
      a[i][j] = static_cast<int>((i * j) % 7);
      b[i][j] = static_cast<int>((i + j) % 5);
    }

  TDynamicMatrix<int> single = a.multiply(b, 1);

  EXPECT_EQ(single, a.multiply(b, 2));
  EXPECT_EQ(single, a.multiply(b, 4));
  EXPECT_EQ(single, a.multiply(b, 8));
  EXPECT_EQ(single, a.multiply(b, 1000)); // потоков больше, чем строк
  EXPECT_EQ(single, a.multiply(b, 0)); // 0 потоков трактуется как 1
}
