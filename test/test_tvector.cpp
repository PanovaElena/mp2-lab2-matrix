#include <sstream>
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

TEST(TDynamicVector, can_create_copied_vector)
{
	TDynamicVector<int> v(10);
	ASSERT_NO_THROW(TDynamicVector<int> v1(v));
}

TEST(TDynamicVector, can_move_vector_using_move_constructor)
{
	TDynamicVector<int> v(5);
	for (int i = 0; i < 5; i++) v[i] = i;
	TDynamicVector<int> moved(std::move(v));
	EXPECT_EQ(moved.size(), 5);
	EXPECT_EQ(moved[0], 0);
	EXPECT_EQ(moved[4], 4);
}

TEST(TDynamicVector, can_move_vector_using_move_operator)
{
	TDynamicVector<int> v(5);
	for (int i = 0; i < 5; i++) v[i] = i;
	TDynamicVector<int> moved;
	moved = std::move(v);
	EXPECT_EQ(moved.size(), 5);
	EXPECT_EQ(moved[0], 0);
}

TEST(TDynamicVector, copied_vector_is_equal_to_source_one)
{
	TDynamicVector<int> v(5);
	for (int i = 0; i < 5; i++) v[i] = i;
	TDynamicVector<int> copy(v);
	EXPECT_EQ(v, copy);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
	TDynamicVector<int> v(5);
	for (int i = 0; i < 5; i++) v[i] = i;
	TDynamicVector<int> copy(v);
	copy[0] = 99;
	EXPECT_NE(v[0], copy[0]);
}

TEST(TDynamicVector, can_get_size)
{
	TDynamicVector<int> v(4);
	EXPECT_EQ(4, v.size());
}

TEST(TDynamicVector, throws_when_set_element_with_negative_index)
{
	TDynamicVector<int> v(5);
	EXPECT_ANY_THROW(v.at(-1));
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
	TDynamicVector<int> v(5);
	EXPECT_ANY_THROW(v.at(5));
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
	TDynamicVector<int> v(5);
	for (int i = 0; i < 5; i++) v[i] = i;
	v = v;
	EXPECT_EQ(v.size(), 5);
	EXPECT_EQ(v[0], 0);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
	TDynamicVector<int> v1(5), v2(5);
	for (int i = 0; i < 5; i++) v1[i] = i;
	v2 = v1;
	EXPECT_EQ(v1, v2);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
	TDynamicVector<int> v1(5), v2(3);
	for (int i = 0; i < 5; i++) v1[i] = i;
	v2 = v1;
	EXPECT_EQ(v2.size(), 5);
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
	TDynamicVector<int> v1(5), v2(3);
	for (int i = 0; i < 5; i++) v1[i] = i;
	v2 = v1;
	EXPECT_EQ(v2, v1);
}

TEST(TDynamicVector, compare_equal_vectors_return_true)
{
	TDynamicVector<int> v1(5), v2(5);
	for (int i = 0; i < 5; i++) v1[i] = v2[i] = i;
	EXPECT_EQ(v1, v2);
}

TEST(TDynamicVector, compare_vector_with_itself_return_true)
{
	TDynamicVector<int> v(5);
	EXPECT_EQ(v, v);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
	TDynamicVector<int> v1(5), v2(3);
	EXPECT_NE(v1, v2);
}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
	TDynamicVector<int> v(5);
	for (int i = 0; i < 5; i++) v[i] = i;
	TDynamicVector<int> res = v + 10;
	EXPECT_EQ(res[0], 10);
	EXPECT_EQ(res[4], 14);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
	TDynamicVector<int> v(5);
	for (int i = 0; i < 5; i++) v[i] = i;
	TDynamicVector<int> res = v - 1.0;
	EXPECT_EQ(res[0], -1);
	EXPECT_EQ(res[4], 3);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
	TDynamicVector<int> v(5);
	for (int i = 0; i < 5; i++) v[i] = i;
	TDynamicVector<int> res = v * 2.0;
	EXPECT_EQ(res[0], 0);
	EXPECT_EQ(res[4], 8);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
	TDynamicVector<int> v1(5), v2(5);
	for (int i = 0; i < 5; i++) { v1[i] = i; v2[i] = i; }
	TDynamicVector<int> res = v1 + v2;
	EXPECT_EQ(res[0], 0);
	EXPECT_EQ(res[4], 8);
}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
	TDynamicVector<int> v1(5), v2(3);
	EXPECT_ANY_THROW(v1 + v2);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
	TDynamicVector<int> v1(5), v2(5);
	for (int i = 0; i < 5; i++) { v1[i] = i; v2[i] = i; }
	TDynamicVector<int> res = v1 - v2;
	EXPECT_EQ(res[0], 0);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
	TDynamicVector<int> v1(5), v2(3);
	EXPECT_ANY_THROW(v1 - v2);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
	TDynamicVector<int> v1(5), v2(5);
	for (int i = 0; i < 5; i++) { v1[i] = 1; v2[i] = 2; }
	int res = v1 * v2;
	EXPECT_EQ(res, 10);
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
	TDynamicVector<int> v1(5), v2(3);
	EXPECT_ANY_THROW(v1 * v2);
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