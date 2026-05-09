#include "TextField.hpp"

TextField::TextField(std::string value, std::size_t col, std::size_t row)
    : DataElement{col, row}, m_value{std::move(value)} {}

std::string TextField::toString() const { return m_value; }
std::string TextField::getTypeName() const { return "TextField"; }
bool TextField::isEmpty() const { return m_value.empty(); }
const std::string &TextField::getValue() const { return m_value; }
void TextField::setValue(std::string value) { m_value = std::move(value); }
void TextField::clear() { m_value.clear(); }
std::size_t TextField::length() const { return m_value.length(); }
