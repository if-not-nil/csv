#include "FloatField.hpp"

FloatField::FloatField(double value, std::size_t col, std::size_t row,
                       int precision)
    : NumericField{value, col, row, false}, m_precision{precision} {}

std::string FloatField::toString() const {
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(m_precision);
  oss << getValue();
  return oss.str();
}

std::string FloatField::getTypeName() const { return "FloatField"; }
double FloatField::getFloatValue() const { return getValue(); }
void FloatField::setValue(double value) { NumericField::setValue(value); }
void FloatField::setPrecision(int precision) { m_precision = precision; }
void FloatField::clear() {
  NumericField::clear();
  m_precision = 2;
}
void FloatField::negate() { NumericField::negate(); }
void FloatField::absolute() { NumericField::absolute(); }
void FloatField::add(double delta) { setValue(getValue() + delta); }
void FloatField::multiply(double factor) { setValue(getValue() * factor); }
