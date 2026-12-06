#include "file_manager.h"

#include <fstream>
#include <iostream>

namespace simpledb {
  namespace {}
  FileManager::FileManager(const std::filesystem::path& db_directory, size_t block_size)
      : db_directory_(db_directory), block_size_(block_size) {
    bool is_new = IsNew(db_directory);
    if (is_new) {
      std::filesystem::create_directory(db_directory);
    }
  }

  void FileManager::Read(const BlockId& block_id, Page& page) {
    FileManager::FileStreamWithMutex& file_stream = GetFile(block_id.file_name());
    std::fstream& file = file_stream.stream;

    std::unique_lock<std::mutex> lock(file_stream.mutex);
    size_t offset = block_size_ * block_id.block_num();

    file.seekg(offset);

    auto& contents = page.Contents();

    file.read(reinterpret_cast<char*>(contents.data()), block_size_);
  }

  void FileManager::Write(Page& page, const BlockId& block_id) {
    FileManager::FileStreamWithMutex& file_stream = GetFile(block_id.file_name());
    std::fstream& file = file_stream.stream;

    std::unique_lock<std::mutex> lock(file_stream.mutex);
    size_t offset = block_size_ * block_id.block_num();

    file.seekp(offset);

    auto& contents = page.Contents();

    file.write(reinterpret_cast<char*>(contents.data()), block_size_);
  }

  std::size_t FileManager::GetTotalBlocks(const std::string& file_name) {
    FileManager::FileStreamWithMutex& file_with_mutex = GetFile(file_name);
    std::unique_lock<std::mutex> lock(file_with_mutex.mutex);

    return GetTotalBlocksInternal(file_name);
  }

  std::size_t FileManager::BlockSize() const { return block_size_; }

  BlockId FileManager::Append(const std::string& file_name) {
    FileManager::FileStreamWithMutex& file_with_mutex = GetFile(file_name);
    std::unique_lock<std::mutex> lock(file_with_mutex.mutex);

    size_t new_block_num = GetTotalBlocksInternal(file_name);
    BlockId block_id = BlockId(file_name, new_block_num);

    // Allocate new page and write it
    Page page = Page(block_size_);
    std::fstream& file = file_with_mutex.stream;
    file.seekp(new_block_num * block_size_);
    file.write(reinterpret_cast<const char*>(page.Contents().data()), block_size_);
    return block_id;
  }

  bool FileManager::IsNew(const std::filesystem::path& db_directory) {
    return !std::filesystem::exists(db_directory);
  }

  FileManager::FileStreamWithMutex& FileManager::GetFile(const std::string& file_name) {
    std::unique_lock<std::mutex> lock(files_mutex_);
    auto file_stream_iterator = open_files_.find(file_name);
    if (file_stream_iterator == open_files_.end()) {  // cache miss
      std::filesystem::path file_path = db_directory_ / file_name;
      auto file_stream = std::make_unique<FileManager::FileStreamWithMutex>();
      // TODO - Handle file opening related exceptions.
      file_stream->stream.open(file_path, std::ios::in | std::ios::out | std::ios::binary);
      auto [it, inserted] = open_files_.emplace(file_name, std::move(file_stream));
      return *(it->second);
    }
    return *file_stream_iterator->second;
  }

  size_t FileManager::GetTotalBlocksInternal(const std::string& file_name) {
    const auto file_size = std::filesystem::file_size(db_directory_ / file_name);
    return static_cast<std::size_t>(file_size / block_size_);
  }

};  // namespace simpledb
