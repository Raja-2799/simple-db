#include "storage/page.h"

#include <gtest/gtest.h>

namespace {
  TEST(PageTest, PutAndGetBytesTest) {
    // Arrange
    simpledb::Page page(50);
    std::vector<std::byte> byte_array =
        std::vector<std::byte>{std::byte{1}, std::byte{1}, std::byte{1}, std::byte{1}};
    page.PutBytes(0, byte_array);

    // Act
    std::vector<std::byte> res = page.GetBytes(0);

    // Assert
    ASSERT_EQ(byte_array, res);
  }
}  // namespace