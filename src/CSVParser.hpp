#pragma once

#include "DataElement.hpp"

// parse exception. mutable m_message needed bc what() must be const
class ParseException : public std::runtime_error {
public:
  explicit ParseException(const std::string &message, std::size_t line = 0,
                          std::size_t col = 0)
      : std::runtime_error{message}, m_line{line}, m_col{col} {}

  [[nodiscard]] std::size_t getLine() const { return m_line; }
  [[nodiscard]] std::size_t getColumn() const { return m_col; }
  [[nodiscard]] const char *what() const noexcept override {
    m_message = std::runtime_error::what();
    if (m_line > 0) {
      m_message = std::format("parse err at {}:{}: {}", m_line, m_col,
                              std::runtime_error::what());
    }
    return m_message.c_str();
  }

private:
  mutable std::string m_message;
  std::size_t m_line{0};
  std::size_t m_col{0};
};

enum class FieldType { Auto, Text, Integer, Float };

struct CSVConfig {
  char delimiter{','};
  bool hasHeader{true};
  bool trimWhitespace{true};
  char textQualifier{'"'};
  std::vector<FieldType> columnTypes{};
};

class CSVParser {
public:
  explicit CSVParser(CSVConfig config = {});

  std::vector<std::vector<std::unique_ptr<DataElement>>>
  parse(const std::filesystem::path &filepath);
  std::vector<std::vector<std::unique_ptr<DataElement>>>
  parseFromString(const std::string &content);
  void setConfig(CSVConfig config);
  [[nodiscard]] const CSVConfig &getConfig() const { return m_config; }
  [[nodiscard]] const std::vector<std::string> &getHeaders() const {
    return m_headers;
  }

private:
  std::vector<std::string> splitLine(const std::string &line);
  std::unique_ptr<DataElement> parseField(const std::string &field,
                                          std::size_t colIdx,
                                          std::size_t rowIdx, FieldType hint);
  [[nodiscard]] bool isInteger(const std::string &value) const;
  [[nodiscard]] bool isFloat(const std::string &value) const;

  CSVConfig m_config;
  std::vector<std::string> m_headers;
};
