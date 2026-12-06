#include <filesystem>
#include <fstream>

#include "blockId.h"
#include "page.h"
namespace simpledb {
  class FileManager {
   public:
    FileManager(const std::filesystem::path& db_directory, size_t block_size);
    void Read(const BlockId& block_id, Page& page);
    void Write(Page& page, const BlockId& block_id);
    std::size_t GetTotalBlocks(const std::string& file_name);
    std::size_t BlockSize() const;
    BlockId Append(const std::string& file_name);

   private:
    struct FileStreamWithMutex {
      std::fstream stream;
      std::mutex mutex;
    };
    std::filesystem::path db_directory_;
    size_t block_size_;
    std::unordered_map<std::string, std::unique_ptr<FileStreamWithMutex>> open_files_;
    std::mutex files_mutex_;

    bool IsNew(const std::filesystem::path& db_directory);
    FileStreamWithMutex& GetFile(const std::string& file_name);
    // Assumes caller already holds to mutex to the file resource, only can be used within
    // FileManager
    size_t GetTotalBlocksInternal(const std::string& file_name);
  };
}  // namespace simpledb