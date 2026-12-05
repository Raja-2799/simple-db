#pragma once

#include "log_manager.h"
namespace simpledb {
  LogManager::LogManager(const std::string& log_file, FileManager& file_manager)
      : log_file_(log_file), file_manager_(file_manager) {
    log_page_ = Page(file_manager.BlockSize());
    std::size_t total_blocks = file_manager.GetTotalBlocks(log_file);
    if (total_blocks == 0) {  // new file

    } else {
      
    }
  }
}  // namespace simpledb