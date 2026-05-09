#pragma once

class DataElement {
public:
  virtual ~DataElement() = default;

  [[nodiscard]] virtual std::string toString() const = 0;
  [[nodiscard]] virtual std::string getTypeName() const = 0;
  [[nodiscard]] virtual bool isEmpty() const = 0;
  virtual void clear() = 0;

  [[nodiscard]] std::size_t getColumn() const { return m_column; }
  void setColumn(std::size_t col) { m_column = col; }
  [[nodiscard]] std::size_t getRow() const { return m_row; }
  void setRow(std::size_t r) { m_row = r; }

protected:
  DataElement(std::size_t col = 0, std::size_t row = 0)
      : m_column{col}, m_row{row} {}
  DataElement(const DataElement &) = default;
  DataElement(DataElement &&) = default;
  DataElement &operator=(const DataElement &) = default;
  DataElement &operator=(DataElement &&) = default;

private:
  std::size_t m_column{0};
  std::size_t m_row{0};
};
