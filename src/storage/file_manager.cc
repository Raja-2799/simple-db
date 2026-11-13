#pragma once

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
    std::fstream& file = GetFile(block_id.file_name());
    size_t offset = block_size_ * block_id.block_num();

    file.seekg(offset);

    auto& contents = page.Contents();

    file.read(reinterpret_cast<char*>(contents.data()), block_size_);
  }

  void FileManager::Write(Page& page, const BlockId& block_id) {
    std::fstream& file = GetFile(block_id.file_name());
    size_t offset = block_size_ * block_id.block_num();

    file.seekp(offset);

    auto& contents = page.Contents();

    file.write(reinterpret_cast<char*>(contents.data()), block_size_);
  }

  bool FileManager::IsNew(const std::filesystem::path& db_directory) {
    return !std::filesystem::exists(db_directory);
  }

  std::fstream& FileManager::GetFile(const std::string& file_name) {
    auto file_stream_iterator = open_files_.find(file_name);
    if (file_stream_iterator == open_files_.end()) {  // cache miss
      std::filesystem::path file_path = db_directory_ / file_name;
      auto file_stream = std::make_unique<std::fstream>();
      // TODO - Handle file opening related exceptions.
      file_stream->open(file_path, std::ios::in | std::ios::out | std::ios::binary);
      auto [it, inserted] = open_files_.emplace(file_name, std::move(file_stream));
      return *(it->second);
    }
    return *file_stream_iterator->second;
  }

};  // namespace simpledb
