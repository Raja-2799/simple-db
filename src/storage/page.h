#pragma once
#include "common/byte_buffer.h"
namespace simpledb {
  class Page {
   public:
    Page(size_t block_size);
    void PutBytes(size_t offset, const std::vector<std::byte>& bytes);
    std::vector<std::byte> GetBytes(size_t offset);
    ByteBuffer& Contents();
    void SetInt(size_t offset, int32_t data);
    int32_t GetInt(size_t offset);

   private:
    ByteBuffer byte_buffer_;
  };
}  // namespace simpledb