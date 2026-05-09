#include "DataProcessor.hpp"
#include "CSVParser.hpp"

DataProcessor::DataProcessor(
    std::vector<std::vector<std::unique_ptr<DataElement>>> data)
    : m_data{std::move(data)} {}

void DataProcessor::setHeaders(std::vector<std::string> headers) {
  m_headers = std::move(headers);
}

// find col idx by name, ret: npos when n/f
std::size_t
DataProcessor::findColumnIndex(const std::string &columnName) const {
  auto it = std::find(m_headers.begin(), m_headers.end(), columnName);
  return it != m_headers.end() ? std::distance(m_headers.begin(), it)
                               : std::string::npos;
}

void DataProcessor::processAll() {
  std::map<std::string, std::size_t> typeCount;
  for (const auto &row : m_data)
    for (const auto &elem : row)
      ++typeCount[elem->getTypeName()];
  for (const auto &[type, count] : typeCount)
    std::println("  {}: {}", type, count);
}

void DataProcessor::printSummary() const {
  std::println(">> stat");
  std::println("* rows: {}", rowCount());
  std::println("* cols: {}", columnCount());
  std::ostringstream hs;
  for (std::size_t i = 0; i < m_headers.size(); ++i) {
    hs << m_headers[i];
    if (i < m_headers.size() - 1)
      hs << ", ";
  }
  std::println("* headers: {}", hs.str());
  std::map<std::string, std::size_t> typeCount;
  for (const auto &row : m_data)
    for (const auto &elem : row)
      ++typeCount[elem->getTypeName()];
  std::println("* #field-T:");
  for (const auto &[type, count] : typeCount)
    std::println("| {}: {}", type, count);
}

// erase-remove idiom,,, remove rows where pat n/f
void DataProcessor::filterRows(const std::string &columnName,
                               const std::string &pattern) {
  auto colIdx = findColumnIndex(columnName);
  if (colIdx == std::string::npos || m_data.empty() ||
      colIdx >= m_data[0].size())
    return;
  m_data.erase(std::remove_if(m_data.begin(), m_data.end(),
                              [&, colIdx](const auto &row) {
                                return row[colIdx]->toString().find(pattern) ==
                                       std::string::npos;
                              }),
               m_data.end());
}

// std::sort with custom comparator
void DataProcessor::sortByColumn(const std::string &columnName,
                                 bool ascending) {
  auto colIdx = findColumnIndex(columnName);
  if (colIdx == std::string::npos || m_data.empty() ||
      colIdx >= m_data[0].size())
    return;
  std::sort(m_data.begin(), m_data.end(),
            [colIdx, ascending](const auto &a, const auto &b) {
              return ascending ? a[colIdx]->toString() < b[colIdx]->toString()
                               : a[colIdx]->toString() > b[colIdx]->toString();
            });
}

// sum/avg/min/max thru std::accumulate and std::min/max_element
double DataProcessor::sumColumn(const std::string &columnName) const {
  auto colIdx = findColumnIndex(columnName);
  if (colIdx == std::string::npos || m_data.empty() ||
      colIdx >= m_data[0].size())
    return 0.0;
  double sum = 0.0;
  for (const auto &row : m_data)
    if (auto *num = dynamic_cast<const NumericField *>(row[colIdx].get()))
      sum += num->getValue();
  return sum;
}

double DataProcessor::avgColumn(const std::string &columnName) const {
  auto colIdx = findColumnIndex(columnName);
  if (colIdx == std::string::npos || m_data.empty() ||
      colIdx >= m_data[0].size())
    return 0.0;
  double sum = 0.0;
  std::size_t count = 0;
  for (const auto &row : m_data)
    if (auto *num = dynamic_cast<const NumericField *>(row[colIdx].get())) {
      sum += num->getValue();
      ++count;
    }
  return count > 0 ? sum / static_cast<double>(count) : 0.0;
}

double DataProcessor::minColumn(const std::string &columnName) const {
  auto colIdx = findColumnIndex(columnName);
  if (colIdx == std::string::npos || m_data.empty() ||
      colIdx >= m_data[0].size())
    return 0.0;
  auto it = std::min_element(
      m_data.begin(), m_data.end(), [colIdx](const auto &a, const auto &b) {
        auto *numA = dynamic_cast<const NumericField *>(a[colIdx].get());
        auto *numB = dynamic_cast<const NumericField *>(b[colIdx].get());
        return numA && numB && numA->getValue() < numB->getValue();
      });
  if (it != m_data.end())
    if (auto *num = dynamic_cast<const NumericField *>((*it)[colIdx].get()))
      return num->getValue();
  return 0.0;
}

double DataProcessor::maxColumn(const std::string &columnName) const {
  auto colIdx = findColumnIndex(columnName);
  if (colIdx == std::string::npos || m_data.empty() ||
      colIdx >= m_data[0].size())
    return 0.0;
  auto it = std::max_element(
      m_data.begin(), m_data.end(), [colIdx](const auto &a, const auto &b) {
        auto *numA = dynamic_cast<const NumericField *>(a[colIdx].get());
        auto *numB = dynamic_cast<const NumericField *>(b[colIdx].get());
        return numA && numB && numA->getValue() < numB->getValue();
      });
  if (it != m_data.end())
    if (auto *num = dynamic_cast<const NumericField *>((*it)[colIdx].get()))
      return num->getValue();
  return 0.0;
}

// ser to csv string
std::string DataProcessor::toCSV() const {
  std::ostringstream oss;
  if (!m_headers.empty()) {
    for (std::size_t i = 0; i < m_headers.size(); ++i) {
      oss << '"' << m_headers[i] << '"';
      if (i < m_headers.size() - 1)
        oss << ',';
    }
    oss << '\n';
  }
  for (const auto &row : m_data) {
    for (std::size_t i = 0; i < row.size(); ++i) {
      oss << '"' << row[i]->toString() << '"';
      if (i < row.size() - 1)
        oss << ',';
    }
    oss << '\n';
  }
  return oss.str();
}

void DataProcessor::exportToFile(const std::filesystem::path &filepath) const {
  std::ofstream file{filepath};
  if (!file.is_open())
    throw ParseException{"cant open file for writing: " + filepath.string()};
  file << toCSV();
}
