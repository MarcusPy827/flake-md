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

#include <memory>

#include "src/mainwindow/mainwindow.h"
#include "src/utils/color_palette_wrapper/color_palette_wrapper.h"

namespace flake {
namespace frontend {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  this->setWindowTitle(tr("Flake Markdown Editor"));
  this->resize(800, 600);

  QString highlight_color = utils::ColorPaletteWrapper::
    GetSystemHighlightColor().name();
  std::unique_ptr<material_color_utilities::DynamicScheme> light_scheme =
    utils::ColorPaletteWrapper::GenScheme(highlight_color,
    utils::ColorSchemeType::kTonalSpot, false, 0.0);
  std::unique_ptr<material_color_utilities::DynamicScheme> dark_scheme =
    utils::ColorPaletteWrapper::GenScheme(highlight_color,
    utils::ColorSchemeType::kTonalSpot, true, 0.0);

  QWidget * base_layer = new QWidget;
  base_layer->setProperty("class", "background_layer");
  this->setCentralWidget(base_layer);

  if (theme_loader_ == nullptr) {
    theme_loader_ = new loader::ThemeLoader(base_layer, highlight_color, this);
  }
}

}  // namespace frontend
}  // namespace flake
