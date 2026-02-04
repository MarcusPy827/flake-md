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

#include "src/mainwindow/mainwindow.h"
#include "src/utils/color_palette_wrapper/color_palette_wrapper.h"

namespace flake {
namespace frontend {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  this->setWindowTitle(tr("Flake Markdown Editor"));
  QString highlight_color = utils::ColorPaletteWrapper::
    GetSystemHighlightColor().name();
  material_color_utilities::CorePalettes palettes =
    utils::ColorPaletteWrapper::GenPalette(highlight_color);
}

}  // namespace frontend
}  // namespace flake
