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

#include <QVBoxLayout>
#include <QHBoxLayout>

#include <QWKWidgets/widgetwindowagent.h>

#include "src/mainwindow/mainwindow.h"
#include "src/utils/color_palette_wrapper/color_palette_wrapper.h"

namespace flake {
namespace frontend {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  auto * agent = new QWK::WidgetWindowAgent(this);
  agent->setup(this);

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

  QVBoxLayout * base_layout = new QVBoxLayout;
  base_layout->setContentsMargins(0, 0, 0, 0);
  base_layout->setSpacing(0);
  base_layer->setLayout(base_layout);

  QWidget * title_bar = new QWidget;
  title_bar->setProperty("class", "title_bar");
  agent->setTitleBar(title_bar);
  base_layout->addWidget(title_bar);

  QHBoxLayout * title_bar_layout = new QHBoxLayout;
  title_bar_layout->setContentsMargins(8, 0, 8, 0);
  title_bar_layout->setSpacing(6);
  title_bar->setLayout(title_bar_layout);

  if (window_title_ == nullptr) {
    window_title_ = new QLabel;
    window_title_->setProperty("class", "window_title");
  }
  window_title_->setText("Flake Markdown Editor");
  title_bar_layout->addWidget(window_title_);
}

}  // namespace frontend
}  // namespace flake
