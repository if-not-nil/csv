#pragma once

#include "DataElement.hpp"

// numeric field base.
// has m_value as double, derived classes override negate/absolute to keep sync
class NumericField : public DataElement {
public:
  explicit NumericField(double value = 0.0, std::size_t col = 0,
                        std::size_t row = 0);
  NumericField(double value, std::size_t col, std::size_t row, bool isInteger);

  [[nodiscard]] std::string toString() const override;
  [[nodiscard]] std::string getTypeName() const override;
  [[nodiscard]] bool isEmpty() const override;
  [[nodiscard]] double getValue() const;
  void setValue(double value);
  virtual void clear() override;
  virtual void negate();
  virtual void absolute();
  [[nodiscard]] bool isInteger() const { return m_isInteger; }

protected:
  double m_value{0.0};
  bool m_isInteger{false};
};
