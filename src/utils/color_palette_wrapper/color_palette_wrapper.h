/* Copyright (C) 2026 MarcusPy827
 * This program is free software: you can redistribute it and/or modify it 
 * under the terms of the GNU General Public License as published by the Free 
 * Software Foundation, version 3.
 * 
 * This program is distributed in the hope that it will be useful, but WITHOUT 
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or 
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for 
 * more details.
 * 
 * You should have received a copy of the GNU General Public License along with
 * this program. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef SRC_UTILS_COLOR_PALETTE_WRAPPER_COLOR_PALETTE_WRAPPER_H_
#define SRC_UTILS_COLOR_PALETTE_WRAPPER_COLOR_PALETTE_WRAPPER_H_

#include <QColor>
#include <QMap>
#include <QString>

#include "vendor/material-color-utilities/cpp/palettes/core.h"
#include "vendor/material-color-utilities/cpp/palettes/tones.h"

namespace flake {
namespace utils {
class ColorPaletteWrapper {
 public:
  static QColor GetSystemHighlightColor();
  static material_color_utilities::Argb Hex2Rgb(const QString& hex);
  static material_color_utilities::CorePalettes GenPalette(const QString& hex);
};

}  // namespace utils
}  // namespace flake

#endif  // SRC_UTILS_COLOR_PALETTE_WRAPPER_COLOR_PALETTE_WRAPPER_H_
