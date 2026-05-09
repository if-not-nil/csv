#include "NumericField.hpp"

NumericField::NumericField(double value, std::size_t col, std::size_t row)
    : DataElement{col, row}, m_value{value} {}

NumericField::NumericField(double value, std::size_t col, std::size_t row,
                           bool isInteger)
    : DataElement{col, row}, m_value{value}, m_isInteger{isInteger} {}

std::string NumericField::toString() const { return std::to_string(m_value); }
std::string NumericField::getTypeName() const {
  return m_isInteger ? "IntegerField" : "FloatField";
}
bool NumericField::isEmpty() const { return false; }
double NumericField::getValue() const { return m_value; }
void NumericField::setValue(double value) { m_value = value; }
void NumericField::clear() { m_value = 0.0; }
void NumericField::negate() { m_value = -m_value; }
void NumericField::absolute() { m_value = std::abs(m_value); }
