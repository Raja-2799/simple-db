#include "page.h"

namespace simpledb {
  Page::Page(size_t block_size) : byte_buffer_(block_size) {};

  std::vector<std::byte> Page::GetBytes(size_t offset) {
    int32_t len = byte_buffer_.GetInt(offset);
    byte_buffer_.set_position(offset + sizeof(len));
    return byte_buffer_.GetBytes(byte_buffer_.get_position(), len);
  }

  void Page::PutBytes(size_t offset, const std::vector<std::byte>& bytes) {
    int32_t len = bytes.size();
    byte_buffer_.PutInt(offset, len);
    byte_buffer_.set_position(offset + sizeof(len));
    byte_buffer_.PutBytes(byte_buffer_.get_position(), bytes);
  }

  ByteBuffer& Page::Contents() {
    byte_buffer_.set_position(0);
    return byte_buffer_;
  }

  void Page::SetInt(size_t offset, int32_t data) { byte_buffer_.PutInt(offset, data); }

  int32_t Page::GetInt(size_t offset) { byte_buffer_.GetInt(offset); }
}  // namespace simpledb