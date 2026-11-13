#include "storage/file_manager.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>

namespace {
  TEST(FileManagerTest, FileManagerTestGet) {
    // Arrange
    const size_t block_size = 4;
    auto db_dir = std::filesystem::temp_directory_path() / "simpledb_test_get";
    std::filesystem::create_directory(db_dir);
    {
      std::ofstream file(db_dir / "test.db", std::ios::binary | std::ios::trunc);

      file.write("ABCDEFGH", 8);
    }

    // Act
    simpledb::FileManager file_manager = simpledb::FileManager(db_dir, block_size);
    simpledb::Page page(block_size);
    simpledb::BlockId block_id("test.db", 1);
    file_manager.Read(block_id, page);

    // Assert
    EXPECT_NO_THROW(file_manager.Read(block_id, page));
    auto result = page.Contents().data();

    EXPECT_EQ(std::to_integer<char>(result[0]), 'E');
    EXPECT_EQ(std::to_integer<char>(result[1]), 'F');
    EXPECT_EQ(std::to_integer<char>(result[2]), 'G');
    EXPECT_EQ(std::to_integer<char>(result[3]), 'H');

    // Cleanup.
    std::filesystem::remove_all(db_dir);
  }

  TEST(FileManagerTest, FileManagerReadAndWriteTest) {
    // Arrange
    const size_t block_size = 4;
    auto db_dir = std::filesystem::temp_directory_path() / "simpledb_test_get";
    std::filesystem::create_directory(db_dir);
    {
      std::ofstream file(db_dir / "test.db", std::ios::binary | std::ios::trunc);
      file.write("ABCDEFGH", 8);
    }

    // Act
    simpledb::FileManager file_manager = simpledb::FileManager(db_dir, block_size);
    simpledb::Page page(block_size);
    simpledb::Page page2(block_size);
    simpledb::BlockId block_id("test.db", 0);
    simpledb::BlockId block_id_2("test.db", 1);
    file_manager.Read(block_id, page);
    file_manager.Write(page, block_id_2);
    file_manager.Read(block_id_2, page2);

    // Assert
    auto result = page2.Contents().data();

    EXPECT_EQ(std::to_integer<char>(result[0]), 'A');
    EXPECT_EQ(std::to_integer<char>(result[1]), 'B');
    EXPECT_EQ(std::to_integer<char>(result[2]), 'C');
    EXPECT_EQ(std::to_integer<char>(result[3]), 'D');
  }
}  // namespace