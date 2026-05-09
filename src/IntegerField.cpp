#include "IntegerField.hpp"

IntegerField::IntegerField(int value, std::size_t col, std::size_t row)
    : NumericField{static_cast<double>(value), col, row, true},
      m_intValue{value} {}

std::string IntegerField::toString() const {
  return std::to_string(m_intValue);
}
std::string IntegerField::getTypeName() const { return "IntegerField"; }
int IntegerField::getIntValue() const { return m_intValue; }
void IntegerField::setValue(int value) {
  m_intValue = value;
  NumericField::setValue(static_cast<double>(value));
}
void IntegerField::clear() {
  m_intValue = 0;
  NumericField::clear();
}
void IntegerField::negate() {
  m_intValue = -m_intValue;
  NumericField::negate();
}
void IntegerField::absolute() {
  m_intValue = std::abs(m_intValue);
  NumericField::absolute();
}
void IntegerField::add(int delta) {
  m_intValue += delta;
  NumericField::setValue(static_cast<double>(m_intValue));
}
void IntegerField::multiply(int factor) {
  m_intValue *= factor;
  NumericField::setValue(static_cast<double>(m_intValue));
}
