#pragma once

#include "DataElement.hpp"
#include "prelude.hpp"

class TextField : public DataElement {
public:
  explicit TextField(std::string value = {}, std::size_t col = 0,
                     std::size_t row = 0);

  [[nodiscard]] std::string toString() const override;
  [[nodiscard]] std::string getTypeName() const override;
  [[nodiscard]] bool isEmpty() const override;
  [[nodiscard]] const std::string &getValue() const;
  void setValue(std::string value);
  void clear() override;
  [[nodiscard]] std::size_t length() const;

private:
  std::string m_value;
};
