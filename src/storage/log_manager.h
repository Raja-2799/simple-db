#pragma once
#include <vector>

#include "file_manager.h"
#include "page.h"

namespace simpledb {
  class LogManager {
   public:
    LogManager(const std::string& log_file, FileManager& file_manager);
    size_t Append(const std::vector<std::byte>& bytes);
    void Flush(const std::size_t lsn);
    // TODO : iterator
   private:
    Page log_page_;
    FileManager& file_manager_;
    std::string log_file_;
    std::size_t latest_lsn_ = 0;
    std::size_t last_saved_lsn_ = 0;
    std::mutex mutex_;
    BlockId current_block_;

    void Flush();
    BlockId AppendNewBlock(const std::string& file_name);
  };
}  // namespace simpledb