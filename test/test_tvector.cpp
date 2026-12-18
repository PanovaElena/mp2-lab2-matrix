#include <sstream>
#include "gtest.h"
#include "tmatrix.h"

TEST(TDynamicVector, can_create_vector_with_positive_length)
{
  ASSERT_NO_THROW(TDynamicVector<int> v(5));
}

TEST(TDynamicVector, rejects_zero_length)
{
  EXPECT_THROW(TDynamicVector<int> v(0), std::out_of_range);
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
  TDynamicVector<int> source(3);
  source[1] = 7;

  TDynamicVector<int> moved(static_cast<TDynamicVector<int>&&>(source));

  EXPECT_EQ(7, moved[1]);
}

TEST(TDynamicVector, can_move_vector_using_move_operator)
{
  TDynamicVector<int> source(3), moved;
  source[2] = 7;

  moved = static_cast<TDynamicVector<int>&&>(source);

  EXPECT_EQ(7, moved[2]);
}

TEST(TDynamicVector, copied_vector_is_equal_to_source_one)
{
  TDynamicVector<int> source(3);
  source[1] = 7;

  TDynamicVector<int> copy(source);

  EXPECT_EQ(source, copy);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
  TDynamicVector<int> source(3);
  TDynamicVector<int> copy(source);

  copy[1] = 7;

  EXPECT_NE(source[1], copy[1]);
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
  TDynamicVector<int> v(3);

  EXPECT_ANY_THROW(v[-1] = 5);
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
  TDynamicVector<int> v(3);

  EXPECT_ANY_THROW(v[3] = 5);
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
  TDynamicVector<int> v(3);
  v[1] = 7;
  const TDynamicVector<int>& same = v;

  v = same;

  EXPECT_EQ(7, v[1]);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
  TDynamicVector<int> source(3), target(3);
  source[1] = 7;

  target = source;

  EXPECT_EQ(source, target);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
  TDynamicVector<int> source(3), target(2);

  target = source;

  EXPECT_EQ(3u, target.size());
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
  TDynamicVector<int> source(3), target(5);
  source[2] = 7;

  target = source;

  EXPECT_EQ(source, target);
}

TEST(TDynamicVector, compare_equal_vectors_return_true)
{
  TDynamicVector<int> first(2), second(2);
  first[0] = 5;
  second[0] = 5;

  EXPECT_TRUE(first == second);
}

TEST(TDynamicVector, compare_vector_with_itself_return_true)
{
  TDynamicVector<int> v(2);

  EXPECT_TRUE(v == v);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
  TDynamicVector<int> first(2), second(3);

  EXPECT_TRUE(first != second);
}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
  int values[] = {2, 4};
  int expectedValues[] = {5, 7};
  TDynamicVector<int> v(values, 2), expected(expectedValues, 2);

  EXPECT_EQ(expected, v + 3);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
  int values[] = {2, 4};
  int expectedValues[] = {-1, 1};
  TDynamicVector<int> v(values, 2), expected(expectedValues, 2);

  EXPECT_EQ(expected, v - 3);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
  int values[] = {2, 4};
  int expectedValues[] = {6, 12};
  TDynamicVector<int> v(values, 2), expected(expectedValues, 2);

  EXPECT_EQ(expected, v * 3);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
  int a[] = {2, 4}, b[] = {3, 1}, sum[] = {5, 5};
  TDynamicVector<int> first(a, 2), second(b, 2), expected(sum, 2);

  EXPECT_EQ(expected, first + second);
}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
  TDynamicVector<int> first(2), second(3);

  EXPECT_ANY_THROW(first + second);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
  int a[] = {2, 4}, b[] = {3, 1}, difference[] = {-1, 3};
  TDynamicVector<int> first(a, 2), second(b, 2), expected(difference, 2);

  EXPECT_EQ(expected, first - second);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
  TDynamicVector<int> first(2), second(3);

  EXPECT_ANY_THROW(first - second);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
  int a[] = {2, 4}, b[] = {3, 1};
  TDynamicVector<int> first(a, 2), second(b, 2);

  EXPECT_EQ(10, first * second);
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
  TDynamicVector<int> first(2), second(3);

  EXPECT_ANY_THROW(first * second);
}

TEST(TDynamicVector, can_read_vector)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> expected(5);
  for (int i = 0; i < 5; ++i)
    expected[i] = i + 1;

  std::stringstream sstr;
  sstr << "1 2 3 4 5\n";
  sstr >> v;

  EXPECT_EQ(expected, v);
}

TEST(TDynamicVector, can_write_vector)
{
  TDynamicVector<int> v(5);
  for (int i = 0; i < 5; ++i)
    v[i] = i + 1;

  std::stringstream sstr;
  sstr << v;

  EXPECT_EQ("1 2 3 4 5 ", sstr.str());
}

TEST(TDynamicVector, can_read_element_through_const_access)
{
  int values[] = {4, 7};
  const TDynamicVector<int> v(values, 2);

  EXPECT_EQ(7, v[1]);
}

TEST(TDynamicVector, at_rejects_invalid_index_on_const_vector)
{
  const TDynamicVector<int> v(2);

  EXPECT_THROW(v.at(2), std::out_of_range);
}

TEST(TDynamicVector, rejects_null_array)
{
  EXPECT_THROW(TDynamicVector<int> v(nullptr, 2), std::invalid_argument);
}

TEST(TDynamicVector, swap_exchanges_vector_contents)
{
  TDynamicVector<int> first(2), second(3);
  second[2] = 7;

  swap(first, second);

  EXPECT_EQ(7, first[2]);
}
