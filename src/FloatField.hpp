#pragma once

#include "NumericField.hpp"

class FloatField : public NumericField {
public:
  explicit FloatField(double value = 0.0, std::size_t col = 0,
                       std::size_t row = 0, int precision = 2);

  [[nodiscard]] std::string toString() const override;
  [[nodiscard]] std::string getTypeName() const override;
  [[nodiscard]] double getFloatValue() const;
  void setValue(double value);
  void setPrecision(int precision);
  [[nodiscard]] int getPrecision() const { return m_precision; }
  void clear() override;
  void negate() override;
  void absolute() override;
  void add(double delta);
  void multiply(double factor);

private:
  int m_precision{2};
};
