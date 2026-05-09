#pragma once

#include "NumericField.hpp"

// automagically keeps m_intValue and m_value sync
class IntegerField : public NumericField {
public:
  explicit IntegerField(int value = 0, std::size_t col = 0,
                        std::size_t row = 0);

  [[nodiscard]] std::string toString() const override;
  [[nodiscard]] std::string getTypeName() const override;
  [[nodiscard]] int getIntValue() const;
  void setValue(int value);
  void clear() override;
  void negate() override;
  void absolute() override;
  void add(int delta);
  void multiply(int factor);

private:
  int m_intValue{0};
};
