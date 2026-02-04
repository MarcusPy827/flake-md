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
#include <vector>
#include <algorithm>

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

material_color_utilities::Argb ColorPaletteWrapper::Hex2Rgb(
    const QString& hex) {
  QString raw = hex.trimmed();
  if (raw.startsWith("#")) {
    raw = raw.mid(1);
  }

  if (raw.length() == 6) {
    raw = "FF" + raw;
  }

  bool ok = false;
  uint32_t result = raw.toUInt(&ok, 16);

  if (!ok) {
    Log::Error("ColorPaletteWrapper", "Hex2Rgb",
      "Failed to parse hex string \"" + hex + "\".");
    Log::Warn("ColorPaletteWrapper", "Hex2Rgb",
      "Now defaulting to 0xFF000000...");
    return static_cast<material_color_utilities::Argb>(0xFF000000);
  }
  return static_cast<material_color_utilities::Argb>(result);
}

material_color_utilities::CorePalettes ColorPaletteWrapper::GenPalette(
    const QString& hex) {
  Log::Info("ColorPaletteWrapper", "CorePalettes",
    "Generating core palettes from hex \"" + hex + "\".");

  material_color_utilities::Argb argb = Hex2Rgb(hex);
  material_color_utilities::Hct hct(argb);
  double hue = hct.get_hue();
  double chroma = hct.get_chroma();

  Log::Ok("ColorPaletteWrapper", "CorePalettes",
    "Generated palettes successfully.");

  return {
    material_color_utilities::TonalPalette(hue, 36.0),
    material_color_utilities::TonalPalette(hue, 16.0),
    material_color_utilities::TonalPalette(hue + 60.0, 24.0),
    material_color_utilities::TonalPalette(hue, 6.0),
    material_color_utilities::TonalPalette(hue, 8.0)
  };
}

}  // namespace utils
}  // namespace flake
