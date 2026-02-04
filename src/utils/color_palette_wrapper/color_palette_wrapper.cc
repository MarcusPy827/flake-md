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

#include <QApplication>
#include <QPalette>

#include "src/utils/color_palette_wrapper/color_palette_wrapper.h"
#include "src/utils/log/log.h"

namespace flake {
namespace utils {

QColor ColorPaletteWrapper::GetSystemHighlightColor() {
  Log::Info("ColorPaletteWrapper", "Highlight handler",
    "Now fetching system highlight color...");
  const QPalette& palette = QApplication::palette();
  const QColor& result = palette.color(QPalette::Active, QPalette::Highlight);
  Log::Ok("ColorPaletteWrapper", "Highlight handler",
    "Successfully read system highlight color: " + result.name());
  return result;
}

}  // namespace utils
}  // namespace flake
