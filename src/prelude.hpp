#pragma once

// it didnt compile on gcc without it for some reason
// even though i have pragma once and std headers already have guards in them
#ifndef PRELUDE_HPP
#define PRELUDE_HPP

// IWYU pragma: begin_exports
// to shut up clangd
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
// IWYU pragma: end_exports

#endif
