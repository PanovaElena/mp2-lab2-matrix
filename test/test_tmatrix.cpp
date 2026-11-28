#include "tmatrix.h"
#include <gtest.h>
#include <sstream>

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
	TDynamicMatrix<int> m1(3);
	m1[0][0] = 1; m1[1][1] = 2; m1[2][2] = 3;
	TDynamicMatrix<int> m2(m1);
	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
	TDynamicMatrix<int> m1(2);
	m1[0][0] = 10;
	TDynamicMatrix<int> m2(m1);
	m2[0][0] = 20;
	EXPECT_NE(m1[0][0], m2[0][0]);
	EXPECT_EQ(m1[0][0], 10);
}

TEST(TDynamicMatrix, can_get_size)
{
	TDynamicMatrix<int> m(4);
	EXPECT_EQ(4u, m.GetSize());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
	TDynamicMatrix<int> m(3);
	m[1][2] = 42;
	EXPECT_EQ(42, m[1][2]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
	TDynamicMatrix<int> m(3);
	EXPECT_ANY_THROW(m[(size_t)-1][0]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
	TDynamicMatrix<int> m(3);
	EXPECT_ANY_THROW(m[5][0]);
	EXPECT_ANY_THROW(m[0][5]);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
	TDynamicMatrix<int> m(2);
	m[0][0] = 5;
	m = m;
	EXPECT_EQ(m[0][0], 5);
	EXPECT_EQ(m.GetSize(), 2u);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
	TDynamicMatrix<int> m1(2);
	m1[0][0] = 1; m1[1][1] = 2;
	TDynamicMatrix<int> m2(2);
	m2 = m1;
	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
	TDynamicMatrix<int> m1(3);
	TDynamicMatrix<int> m2(2);
	m2 = m1;
	EXPECT_EQ(m2.GetSize(), 3u);
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
	TDynamicMatrix<int> m1(2);
	m1[0][0] = 99;
	TDynamicMatrix<int> m2(4);
	m2 = m1;
	EXPECT_EQ(m2.GetSize(), 2u);
	EXPECT_EQ(m2[0][0], 99);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(2);
	m1[0][0] = 1; m1[1][1] = 2;
	m2[0][0] = 1; m2[1][1] = 2;
	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
	TDynamicMatrix<int> m(3);
	EXPECT_TRUE(m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);
	EXPECT_FALSE(m1 == m2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
	TDynamicMatrix<int> m1(2); m1[0][0] = 1; m1[1][1] = 1;
	TDynamicMatrix<int> m2(2); m2[0][0] = 2; m2[1][1] = 2;
	auto res = m1 + m2;
	EXPECT_EQ(res[0][0], 3);
	EXPECT_EQ(res[1][1], 3);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);
	EXPECT_ANY_THROW(m1 + m2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
	TDynamicMatrix<int> m1(2); m1[0][0] = 5;
	TDynamicMatrix<int> m2(2); m2[0][0] = 2;
	auto res = m1 - m2;
	EXPECT_EQ(res[0][0], 3);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);
	EXPECT_ANY_THROW(m1 - m2);
}

TEST(TDynamicMatrix, can_read_matrix)
{
	TDynamicMatrix<int> m(2);
	TDynamicMatrix<int> expected(2);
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

	std::stringstream sstr;
	sstr << m;

	std::string line1 = "1 2 ";
	std::string line2 = "3 4 ";

	std::string result = sstr.str();
	EXPECT_TRUE(result.find(line1) != std::string::npos);
	EXPECT_TRUE(result.find(line2) != std::string::npos);
}