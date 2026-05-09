#pragma once

#include "DataElement.hpp"
#include "NumericField.hpp"

// computeStats: generic stats computation for any numeric field type
class DataProcessor {
public:
  explicit DataProcessor(
      std::vector<std::vector<std::unique_ptr<DataElement>>> data);

  void processAll();
  void printSummary() const;
  void filterRows(const std::string &columnName, const std::string &pattern);
  void sortByColumn(const std::string &columnName, bool ascending = true);

  [[nodiscard]] std::size_t rowCount() const { return m_data.size(); }
  [[nodiscard]] std::size_t columnCount() const { return m_headers.size(); }
  [[nodiscard]] const std::vector<std::string> &getHeaders() const {
    return m_headers;
  }
  void setHeaders(std::vector<std::string> headers);

  [[nodiscard]] double sumColumn(const std::string &columnName) const;
  [[nodiscard]] double avgColumn(const std::string &columnName) const;
  [[nodiscard]] double minColumn(const std::string &columnName) const;
  [[nodiscard]] double maxColumn(const std::string &columnName) const;

  [[nodiscard]] std::string toCSV() const;
  void exportToFile(const std::filesystem::path &filepath) const;

  template <typename Pred>
  [[nodiscard]] std::vector<std::size_t> findRowsBy(Pred predicate) const {
    std::vector<std::size_t> indices;
    for (std::size_t i = 0; i < m_data.size(); ++i)
      if (predicate(m_data[i]))
        indices.push_back(i);
    return indices;
  }

  template <typename T>
  [[nodiscard]] std::vector<const T *> filterByType() const {
    std::vector<const T *> results;
    for (const auto &row : m_data)
      for (const auto &elem : row)
        if (auto *t = dynamic_cast<const T *>(elem.get()))
          results.push_back(t);
    return results;
  }

private:
  [[nodiscard]] std::size_t
  findColumnIndex(const std::string &columnName) const;
  std::vector<std::vector<std::unique_ptr<DataElement>>> m_data;
  std::vector<std::string> m_headers;
};

template <typename T>
concept NumericFieldConcept = std::derived_from<T, NumericField>;

// sum all vals thru std accumulate
template <NumericFieldConcept T>
double sumNumeric(const std::vector<const T *> &values) {
  return std::accumulate(
      values.begin(), values.end(), 0.0,
      [](double acc, const T *v) { return acc + v->getValue(); });
}

template <typename T> struct NumericStats {
  double sum{0}, min{0}, max{0}, avg{0};
  std::size_t count{0};
};

// generic stats: sum, min, max, avg
template <NumericFieldConcept T>
NumericStats<T> computeStats(const std::vector<const T *> &values) {
  NumericStats<T> s;
  if (values.empty())
    return s;
  s.min = s.max = values.front()->getValue();
  for (const auto *v : values) {
    s.sum += v->getValue();
    s.min = std::min(s.min, v->getValue());
    s.max = std::max(s.max, v->getValue());
    ++s.count;
  }
  s.avg = s.sum / static_cast<double>(s.count);
  return s;
}
