#include "CSVParser.hpp"
#include "FloatField.hpp"
#include "IntegerField.hpp"
#include "TextField.hpp"

CSVParser::CSVParser(CSVConfig config) : m_config{std::move(config)} {}

void CSVParser::setConfig(CSVConfig config) { m_config = std::move(config); }

// split by delimiter, respect quotes
std::vector<std::string> CSVParser::splitLine(const std::string &line) {
  std::vector<std::string> fields;
  std::string current;
  bool inQuotes = false;

  for (std::size_t i = 0; i < line.size(); ++i) {
    char ch = line[i];
    if (ch == m_config.textQualifier) {
      inQuotes = !inQuotes;
    } else if (ch == m_config.delimiter && !inQuotes) {
      if (m_config.trimWhitespace && !current.empty()) {
        auto start = current.find_first_not_of(" \t");
        auto end = current.find_last_not_of(" \t");
        if (start != std::string::npos)
          current = current.substr(start, end - start + 1);
        else
          current.clear();
      }
      fields.push_back(std::move(current));
      current.clear();
    } else {
      current += ch;
    }
  }

  if (m_config.trimWhitespace && !current.empty()) {
    auto start = current.find_first_not_of(" \t");
    auto end = current.find_last_not_of(" \t");
    if (start != std::string::npos)
      current = current.substr(start, end - start + 1);
    else
      current.clear();
  }
  fields.push_back(std::move(current));
  return fields;
}

// check if string is integer (optional sign, all digits)
bool CSVParser::isInteger(const std::string &value) const {
  if (value.empty())
    return false;
  std::size_t idx =
      (value[0] == '-' || value[0] == '+') && value.size() > 1 ? 1 : 0;
  for (; idx < value.size(); ++idx)
    if (!std::isdigit(value[idx]))
      return false;
  return true;
}

// check if string is float (has exactly one dot)
bool CSVParser::isFloat(const std::string &value) const {
  if (value.empty())
    return false;
  std::size_t idx =
      (value[0] == '-' || value[0] == '+') && value.size() > 1 ? 1 : 0;
  bool hasDot = false;
  for (; idx < value.size(); ++idx) {
    if (value[idx] == '.') {
      if (hasDot)
        return false;
      hasDot = true;
    } else if (!std::isdigit(value[idx]))
      return false;
  }
  return hasDot;
}

// auto-detect field type, create appropriate field object
std::unique_ptr<DataElement> CSVParser::parseField(const std::string &field,
                                                   std::size_t colIdx,
                                                   std::size_t rowIdx,
                                                   FieldType hint) {
  FieldType type = hint == FieldType::Auto
                       ? (isInteger(field) ? FieldType::Integer
                          : isFloat(field) ? FieldType::Float
                                           : FieldType::Text)
                       : hint;
  if (type == FieldType::Integer && isInteger(field))
    return std::make_unique<IntegerField>(std::stoi(field), colIdx, rowIdx);
  if (type == FieldType::Float) {
    try {
      return std::make_unique<FloatField>(std::stod(field), colIdx, rowIdx);
    } catch (...) {
    }
  }
  return std::make_unique<TextField>(field, colIdx, rowIdx);
}

std::vector<std::vector<std::unique_ptr<DataElement>>>
CSVParser::parse(const std::filesystem::path &filepath) {
  std::ifstream file{filepath};
  if (!file.is_open())
    throw ParseException{"cant open file " + filepath.string()};
  std::string content((std::istreambuf_iterator<char>(file)),
                      std::istreambuf_iterator<char>());
  return parseFromString(content);
}

// parse csv string, extract rows and optional header
std::vector<std::vector<std::unique_ptr<DataElement>>>
CSVParser::parseFromString(const std::string &content) {
  std::vector<std::vector<std::unique_ptr<DataElement>>> rows;
  std::istringstream stream{content};
  std::string line;
  std::size_t lineNum = 0;
  m_headers.clear();

  while (std::getline(stream, line)) {
    ++lineNum;
    if (line.empty() || (line.size() == 1 && line[0] == '\r'))
      continue;
    if (line.back() == '\r')
      line.pop_back();

    auto fields = splitLine(line);
    if (lineNum == 1 && m_config.hasHeader) {
      m_headers = fields;
      continue;
    }

    std::vector<std::unique_ptr<DataElement>> row;
    for (std::size_t colIdx = 0; colIdx < fields.size(); ++colIdx) {
      FieldType hint = colIdx < m_config.columnTypes.size()
                           ? m_config.columnTypes[colIdx]
                           : FieldType::Auto;
      row.push_back(parseField(fields[colIdx], colIdx, lineNum, hint));
    }
    rows.push_back(std::move(row));
  }
  if (m_config.hasHeader && m_headers.empty() && rows.empty())
    throw ParseException{"csv file has no header and no data rows"};
  return rows;
}
