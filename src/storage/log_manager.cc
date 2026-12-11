#pragma once

#include "log_manager.h"
namespace simpledb {
  LogManager::LogManager(const std::string& log_file, FileManager& file_manager)
      : log_page_(file_manager.BlockSize()),
        log_file_(log_file),
        file_manager_(file_manager),
        current_block_(log_file, 0) {
    std::size_t total_blocks = file_manager.GetTotalBlocks(log_file);
    if (total_blocks == 0) {  // new file
      current_block_ = AppendNewBlock(log_file);
    } else {
      current_block_ = BlockId(log_file, total_blocks - 1);
      file_manager.Read(current_block_, log_page_);
    }
  }
  size_t LogManager::Append(const std::vector<std::byte>& bytes) {
    std::unique_lock<std::mutex> lock(mutex_);
    const size_t input_size = bytes.size();
    const size_t bytes_needed = input_size + sizeof(int32_t);
    size_t boundry = log_page_.GetInt(0);
    if (boundry - bytes_needed > sizeof(int32_t)) {
      Flush();  // flush the page, as it doesn't fit
      current_block_ = AppendNewBlock(log_file_);
      boundry = log_page_.GetInt(0);
    }
    size_t offset = boundry - bytes_needed;
    log_page_.PutBytes(offset, bytes);
    log_page_.SetInt(0, offset);  // new boundry
    latest_lsn_ += 1;
    return latest_lsn_;
  }

  void LogManager::Flush(const size_t lsn) {
    std::unique_lock<std::mutex> lock(mutex_);
    if (lsn > last_saved_lsn_) {
      Flush();
    }
  }

  void LogManager::Flush() {
    file_manager_.Write(log_page_, current_block_);
    last_saved_lsn_ = latest_lsn_;
  }

  BlockId LogManager::AppendNewBlock(const std::string& file_name) {
    BlockId block_id = file_manager_.Append(file_name);
    log_page_ = Page(file_manager_.BlockSize());
    log_page_.SetInt(0, file_manager_.BlockSize());
    file_manager_.Write(log_page_, block_id);
    return block_id;
  }
}  // namespace simpledb