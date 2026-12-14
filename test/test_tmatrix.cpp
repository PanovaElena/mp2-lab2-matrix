#include "tmatrix.h"

#include <sstream>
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

TEST(TDynamicMatrix, can_create_copied_matrix)
{
  TDynamicMatrix<int> m(5);

  ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
	TDynamicMatrix<int> m(10);
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j)
			m[i][j] = i * 10 + j + 1;
	TDynamicMatrix<int> m1(m);

	EXPECT_EQ(m, m1);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
	TDynamicMatrix<int> m(10);
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j)
			m[i][j] = i * 10 + j + 1;
	TDynamicMatrix<int> m1(m);

	for (size_t i = 0; i < m1.size(); ++i)
		for (size_t j = 0; j < m1.size(); ++j)
			if (j%2 == 0) m1[i][j] = 999;
	bool check = 0;
	for (size_t i = 0; i < m1.size(); ++i)
		for (size_t j = 0; j < m1.size(); ++j)
			if (j % 2 == 0) {
				if (m1[i][j] != 999 || m[i][j] != i * 10 + j + 1)
					check = 1;
			}
			else if (m1[i][j] != m[i][j]) check = 1;
	EXPECT_EQ(0, check);
}

TEST(TDynamicMatrix, can_get_size)
{
	TDynamicMatrix<int> m(20);

	EXPECT_EQ(20, m.size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
	TDynamicMatrix<int> m(20);
	m[3][5] = 50;

	EXPECT_EQ(50, m[3][5]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
	TDynamicMatrix<int> m(20);

	ASSERT_ANY_THROW(m.at(-1).at(0) = 5);
	ASSERT_ANY_THROW(m.at(0).at(-1) = 5);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
	TDynamicMatrix<int> m(20);

	ASSERT_ANY_THROW(m.at(200).at(0) = 5);
	ASSERT_ANY_THROW(m.at(0).at(200) = 5);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
	TDynamicMatrix<int> m(10);
	for (size_t i = 0; i < m.size(); ++i) 
		for (size_t j = 0; j < m.size(); ++j)
			m[i][j] = i * 10 + j + 1;

	ASSERT_NO_THROW(m = m);

	bool check = 0;
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j)
			if (m[i][j] != i * 10 + j + 1) check = 1;
	EXPECT_EQ(0, check);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
	TDynamicMatrix<int> m(10), m1(10);
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j)
			m[i][j] = i * 10 + j + 1;
	ASSERT_NO_THROW(m1 = m);
	EXPECT_EQ(m1, m);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
	TDynamicMatrix<int> m(20), m1(10);

	ASSERT_NO_THROW(m1 = m);
	EXPECT_EQ(20, m1.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
	TDynamicMatrix<int> m(10), m1(20);
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j)
			m[i][j] = i * 10 + j + 1;
	ASSERT_NO_THROW(m1 = m);
	EXPECT_EQ(m1, m);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
	TDynamicMatrix<int> m(10), m1(10);
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j) {
			m[i][j] = i * 10 + j + 1;
			m1[i][j] = m[i][j];
		}
	EXPECT_EQ(1, m1 == m);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
	TDynamicMatrix<int> m(10);
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j)
			m[i][j] = i * 10 + j + 1;
	EXPECT_EQ(1, m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
	TDynamicMatrix<int> m(20), m1(10);

	EXPECT_EQ(0, m1 == m);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
	TDynamicMatrix<int> m(10), m1(10), check(10);
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j) {
			m[i][j] = i * 10 + j + 1;
			m1[i][j] = i * 10 + j + 1;
			check[i][j] = 2 * (i * 10 + j + 1);
		}
	EXPECT_EQ(check, m1 + m);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
	TDynamicMatrix<int> m(20), m1(10);

	ASSERT_ANY_THROW(m1 + m);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
	TDynamicMatrix<int> m(10), m1(10), check(10);
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j) {
			m[i][j] = i * 20 + 2 * j + 1;
			m1[i][j] = i * 10 + j + 1;
			check[i][j] = i * 10 + j;
		}
	EXPECT_EQ(check, m - m1);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
	TDynamicMatrix<int> m(20), m1(10);

	ASSERT_ANY_THROW(m1 - m);
}

TEST(TDynamicMatrix, can_read_matrix)
{
	TDynamicMatrix<int> m(2);
	TDynamicMatrix<int> expected(2);
	for (size_t i = 0; i < 2; ++i)
		for (size_t j = 0; j < 2; ++j) 
			expected[i][j] = i * 2 + j + 1;

	std::stringstream sstr;
	sstr << "1 2 3 4\n";
	sstr >> m;

	EXPECT_EQ(expected, m);
}

TEST(TDynamicMatrix, can_write_matrix)
{
	TDynamicMatrix<int> m(2);
	for (size_t i = 0; i < 2; ++i)
		for (size_t j = 0; j < 2; ++j)
			m[i][j] = i * 2 + j + 1;
	std::string expected = "1 2 \n3 4 \n";

	std::stringstream sstr;
	sstr << m;

	EXPECT_EQ(expected, sstr.str());
}

TEST(TDynamicMatrix, can_multiply_scalar_by_matrix)
{
	TDynamicMatrix<int> m(10), check(10);
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j) {
			m[i][j] = i * 10 + j + 1;
			check[i][j] = 3 * (i * 10 + j + 1);
		}
	EXPECT_EQ(check, m * 3);
}

TEST(TDynamicMatrix, can_multiply_vector_by_matrix)
{
	TDynamicMatrix<int> m(10);
	TDynamicVector<int> v(10), check(10);
	for (size_t i = 0; i < m.size(); ++i) {
		v[i] = i + 1;
		for (size_t j = 0; j < m.size(); ++j)
			m[i][j] = i * 10 + j + 1;
	}
	for (size_t i = 0; i < m.size(); ++i)
		for (size_t j = 0; j < m.size(); ++j)
			check[i] += m[i][j] * v[j];
	EXPECT_EQ(check, m * v);
}

TEST(TDynamicMatrix, cant_multiply_vector_by_matrix_with_not_equal_size)
{
	TDynamicMatrix<int> m(10);
	TDynamicVector<int> v(20);

	ASSERT_ANY_THROW(m * v);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_matrix)
{
	TDynamicMatrix<int> m(10), m1(10), check(10);
	for (size_t i = 0; i < m.size(); ++i) {
		int temp = 0;
		for (size_t j = 0; j < m.size(); ++j) {
			m[i][j] = i * 10 + j + 1;
			m1[i][j] = 1;
			temp += m[i][j];
		}
		for (size_t j = 0; j < m.size(); ++j) check[i][j] = temp;
	}
	EXPECT_EQ(check, m * m1);
}