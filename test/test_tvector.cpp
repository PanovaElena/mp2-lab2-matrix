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
	TDynamicVector<int> v(20);
	for (size_t i = 0; i < v.size(); ++i) v[i] = i + 1;

	TDynamicVector<int> v1(std::move(v));

	bool check = 0;
	if (v1.size() != 20) check = 1;
	for (size_t i = 0; i < v1.size(); ++i) 
		if (v1[i] != i + 1) check = 1;

	EXPECT_EQ(0, check);
}

TEST(TDynamicVector, can_move_vector_using_move_operator)
{
	TDynamicVector<int> v(20);
	for (size_t i = 0; i < v.size(); ++i) v[i] = i + 1;

	TDynamicVector<int> v1(5);
	v1 = std::move(v);

	bool check = 0;
	if (v1.size() != 20) check = 1;
	for (size_t i = 0; i < v1.size(); ++i)
		if (v1[i] != i + 1) check = 1;

	EXPECT_EQ(0, check);
}

TEST(TDynamicVector, copied_vector_is_equal_to_source_one)
{
	TDynamicVector<int> v(20);
	for (size_t i = 0; i < v.size(); ++i) v[i] = i + 1;

	TDynamicVector<int> v1(v);

	EXPECT_EQ(v, v1);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
	TDynamicVector<int> v(20);
	for (size_t i = 0; i < v.size(); ++i) v[i] = i + 1;

	TDynamicVector<int> v1(v);
	for (size_t i = 0; i < v1.size(); ++i) 
		if (i%2 == 0) v1[i] = 999;
	bool check = 0;
	for (size_t i = 0; i < v.size(); ++i)
		if (i % 2 == 0) {
			if (v[i] != i + 1 || v1[i] != 999) check = 1;
		}
		else if (v[i] != v1[i]) check = 1;
	EXPECT_EQ(0, check);
}

TEST(TDynamicVector, can_get_size)
{
	TDynamicVector<int> v(4);

	EXPECT_EQ(4, v.size());
}

TEST(TDynamicVector, can_set_and_get_element)
{
	TDynamicVector<int> v(4);
	v[0] = 4;

	EXPECT_EQ(4, v[0]);
}

TEST(TDynamicVector, throws_when_set_element_with_negative_index)
{
	TDynamicVector<int> v(4);

	ASSERT_ANY_THROW(v[-1] = 67);
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
	TDynamicVector<int> v(4);

	ASSERT_ANY_THROW(v[6] = 67);
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
	TDynamicVector<int> v(20);
	for (size_t i = 0; i < v.size(); ++i) v[i] = i + 1;

	ASSERT_NO_THROW(v = v);

	bool check = 0;
	for (size_t i = 0; i < v.size(); ++i)
		if (v[i] != i + 1) check = 1;
	EXPECT_EQ(0, check);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
	TDynamicVector<int> v(20), v1(20);
	for (size_t i = 0; i < v.size(); ++i) v[i] = i + 1;

	ASSERT_NO_THROW(v1 = v);
	EXPECT_EQ(v, v1);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
	TDynamicVector<int> v(20), v1(10);

	ASSERT_NO_THROW(v1 = v);
	EXPECT_EQ(20, v1.size());
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
	TDynamicVector<int> v(20), v1(10);
	for (size_t i = 0; i < v.size(); ++i) v[i] = i + 1;

	ASSERT_NO_THROW(v1 = v);
	EXPECT_EQ(v, v1);
}

TEST(TDynamicVector, compare_equal_vectors_return_1)
{
	TDynamicVector<int> v(20), v1(20);
	for (size_t i = 0; i < v.size(); ++i) {
		v[i] = i + 1;
		v1[i] = i + 1;
	}
	EXPECT_EQ(1, v == v1);
}

TEST(TDynamicVector, compare_vector_with_itself_return_1)
{
	TDynamicVector<int> v(20);
	for (size_t i = 0; i < v.size(); ++i) v[i] = i + 1;

	EXPECT_EQ(1, v == v);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
	TDynamicVector<int> v(20), v1(10);

	EXPECT_EQ(0, v == v1);
}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
	TDynamicVector<int> v(20), check(20);
	for (size_t i = 0; i < v.size(); ++i) {
		v[i] = i + 1;
		check[i] = i + 2;
	}
	EXPECT_EQ(check, v + 1);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
	TDynamicVector<int> v(20), check(20);
	for (size_t i = 0; i < v.size(); ++i) {
		v[i] = i + 1;
		check[i] = i;
	}
	EXPECT_EQ(check, v - 1);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
	TDynamicVector<int> v(20), check(20);
	for (size_t i = 0; i < v.size(); ++i) {
		v[i] = i + 1;
		check[i] = (i + 1) * 2;
	}
	EXPECT_EQ(check, v * 2);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
	TDynamicVector<int> v(20), v1(20), check(20);
	for (size_t i = 0; i < v.size(); ++i) {
		v[i] = i + 1;
		v1[i] = i + 1;
		check[i] = 2 * i + 2;
	}
	EXPECT_EQ(check, v + v1);
}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
	TDynamicVector<int> v(20), v1(10);

	ASSERT_ANY_THROW(v + v1);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
	TDynamicVector<int> v(20), v1(20), check(20);
	for (size_t i = 0; i < v.size(); ++i) {
		v[i] = 2 * i + 1;
		v1[i] = i + 1;
		check[i] = i;
	}
	EXPECT_EQ(check, v - v1);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
	TDynamicVector<int> v(20), v1(10);

	ASSERT_ANY_THROW(v - v1);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
	TDynamicVector<int> v(20), v1(20);
	int check = 0;
	for (size_t i = 0; i < v.size(); ++i) {
		v[i] = i + 1;
		v1[i] = i + 2;
		check += (i + 1) * (i + 2);
	}
	EXPECT_EQ(check, v * v1);
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
	TDynamicVector<int> v(20), v1(10);

	ASSERT_ANY_THROW(v * v1);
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

TEST(TDynamicVector, can_create_vector_array)
{
	int arr[] = { 1,2,3,4,5 };
	TDynamicVector<int> v(arr, 5);

	bool check = 0;
	if (v.size() != 5) check = 1;
	for (size_t i = 0; i < v.size(); ++i)
		if (v[i] != arr[i]) check = 1;
	EXPECT_EQ(0, check);
}

TEST(TDynamicVector, can_set_and_get_element_at)
{
	TDynamicVector<int> v(4);
	v.at(0) = 4;

	EXPECT_EQ(4, v.at(0));
}

TEST(TDynamicVector, at_throws_when_set_element_with_out_of_range_index)
{
	TDynamicVector<int> v(4);

	ASSERT_ANY_THROW(v.at(-1) = 67);
	ASSERT_ANY_THROW(v.at(6) = 67);
}