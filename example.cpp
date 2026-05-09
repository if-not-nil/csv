#include "CSVParser.hpp"
#include "DataProcessor.hpp"
#include "FloatField.hpp"
#include "IntegerField.hpp"
#include "prelude.hpp"

// req any type with visit(DataElement) of bool should be able to traverse
template <typename T>
concept DataElementVisitor = requires(T visitor, const DataElement &elem) {
  { visitor.visit(elem) } -> std::convertible_to<bool>;
};

class FieldCounter {
public:
  void count(const DataElement &elem) {
    ++m_total;
    if (elem.getTypeName() == "TextField")
      ++m_textCount;
    else if (elem.getTypeName() == "IntegerField")
      ++m_intCount;
    else if (elem.getTypeName() == "FloatField")
      ++m_floatCount;
  }
  bool visit(const DataElement &elem) {
    count(elem);
    return true;
  }
  void print() const {
    std::println("* cnts: Text={}, Integer={}, Float={}, Total={}",
                 m_textCount, m_intCount, m_floatCount, m_total);
  }

private:
  std::size_t m_total{0}, m_textCount{0}, m_intCount{0}, m_floatCount{0};
};

// generic traversal
template <DataElementVisitor Vis>
void traverseData(
    const std::vector<std::vector<std::unique_ptr<DataElement>>> &data,
    Vis &visitor) {
  for (const auto &row : data)
    for (const auto &elem : row)
      if (!visitor.visit(*elem))
        return;
}

// > generic foreach
//
// todo maybe change sig
//    template <typename Func> requires
//    std::invocable<Func, const DataElement&>
// bc foreach should not be mut
template <typename Func>
void processElements(
    const std::vector<std::vector<std::unique_ptr<DataElement>>> &data,
    Func &&func) {
  for (const auto &row : data)
    for (const auto &elem : row)
      func(*elem);
}

// collect all fields of T thru dynamic_cast
template <typename T>
std::vector<const T *> collectByType(
    const std::vector<std::vector<std::unique_ptr<DataElement>>> &data) {
  std::vector<const T *> results;
  for (const auto &row : data)
    for (const auto &elem : row)
      if (auto *t = dynamic_cast<const T *>(elem.get()))
        results.push_back(t);
  return results;
}

int main(int argc, char *argv[]) {
  std::println("here");

  std::string filename = "data.csv";
  if (argc > 1)
    filename = std::string{argv[1]};

  try {
    CSVParser parser{};
    CSVConfig config{};
    config.delimiter = ',';
    config.hasHeader = true;
    config.trimWhitespace = true;
    config.textQualifier = '"';
    config.columnTypes = {};
    parser.setConfig(config);

    auto data = parser.parse(filename);
    std::println("parsed {} rows from {}\n", data.size(), filename);

    auto headers = parser.getHeaders();
    DataProcessor processor{std::move(data)};
    processor.setHeaders(headers);

    std::println("--- raw data ---");
    for (std::size_t i = 0; i < headers.size(); ++i)
      std::print("{:20}", headers[i]);
    std::println("");

    CSVParser rawParser{};
    rawParser.setConfig(config);
    auto rawData = rawParser.parse(filename);
    for (const auto &row : rawData) {
      for (std::size_t i = 0; i < row.size(); ++i)
        std::print("{:20}", row[i]->toString());
      std::println("");
    }

    processor.printSummary();

    std::println(">> field visitor pattern");
    FieldCounter counter;
    traverseData(rawData, counter);
    counter.print();

    std::println(">> collection");
    auto integers = collectByType<IntegerField>(rawData);
    auto floats = collectByType<FloatField>(rawData);
    std::println("> found {} int fields, {} f fields", integers.size(),
                 floats.size());

    if (!integers.empty()) {
      auto s = computeStats(integers);
      std::println("* int stats: sum={}, avg={:.2f}, min={}, max={}",
                   static_cast<int>(s.sum), s.avg, static_cast<int>(s.min),
                   static_cast<int>(s.max));
    }
    if (!floats.empty()) {
      auto s = computeStats(floats);
      std::println(
          "* f stats: sum={:.2f}, avg={:.2f}, min={:.2f}, max={:.2f}", s.sum,
          s.avg, s.min, s.max);
    }

    std::println(">> generic processing");
    processElements(rawData, [](const DataElement &elem) {
      if (!elem.isEmpty())
        std::print("({} of {}) ", elem.toString(), elem.getTypeName());
    });
    std::println("");

    std::println(">> sort n filter");
    if (!headers.empty()) {
      processor.sortByColumn(headers[0], true);
      std::println("* sorted by first col (asc)");
      processor.filterRows(headers[0], "A");
      std::println("* filtered by 'a' in first column");
    }
    auto filtered = processor.findRowsBy([](const auto &row) {
      return !row.empty() && row[0]->toString().length() > 3;
    });
    std::println("* {} rows where #firstfield > 3", filtered.size());

    std::println(">> col stats");
    for (const auto &h : headers) {
      auto sum = processor.sumColumn(h);
      auto avg = processor.avgColumn(h);
      if (sum != 0.0 || avg != 0.0)
        std::println("* {}: sum={:.2f}, avg={:.2f}", h, sum, avg);
    }

  } catch (const ParseException &e) {
    std::println(std::cerr, "### parse err: {}", e.what());
    return 1;
  } catch (const std::exception &e) {
    std::println(std::cerr, "### err: {}", e.what());
    return 1;
  }

  return 0;
}
