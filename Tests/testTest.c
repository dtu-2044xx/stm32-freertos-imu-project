#include "unity.h"
#include "test.h"

void setUp() {}
void tearDown() {}

void testAddNums() {
    TEST_ASSERT_EQUAL_INT(5, addNums(2,3));
}