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
#include <QSpacerItem>
#include <QSizePolicy>

#include <QWKWidgets/widgetwindowagent.h>

#include "absl/log/log.h"
#include "absl/log/check.h"
#include "absl/strings/str_format.h"
#include "absl/strings/str_cat.h"

#include "src/mainwindow/mainwindow.h"
#include "src/utils/color_palette_wrapper/color_palette_wrapper.h"
#include "src/font_loader/font_loader.h"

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

  QVBoxLayout * base_layout = new QVBoxLayout();
  base_layout->setContentsMargins(0, 0, 0, 0);
  base_layout->setSpacing(0);
  base_layer->setLayout(base_layout);

  QWidget * title_bar = new QWidget();
  title_bar->setProperty("class", "title_bar");
  agent->setTitleBar(title_bar);
  base_layout->addWidget(title_bar);

  QHBoxLayout * title_bar_layout = new QHBoxLayout();
  title_bar_layout->setContentsMargins(8, 0, 8, 0);
  title_bar_layout->setSpacing(6);
  title_bar->setLayout(title_bar_layout);

  if (window_title_ == nullptr) {
    window_title_ = new QLabel();
    window_title_->setProperty("class", "window_title");
  }
  window_title_->setText("Flake Markdown Editor");
  title_bar_layout->addWidget(window_title_);

  QSpacerItem * title_bar_spacer = new QSpacerItem(32, 32,
    QSizePolicy::Expanding, QSizePolicy::Expanding);
  title_bar_layout->addSpacerItem(title_bar_spacer);

  if (minimize_window_btn_ == nullptr) {
    minimize_window_btn_ = new QPushButton();
    minimize_window_btn_->setProperty("class", "title_bar_window_action_btn");
  }
  minimize_window_btn_->setText("minimize");
  minimize_window_btn_->setFont(
    loader::FontLoader::GetRoundedMaterialSymbolFont());
  QObject::connect(minimize_window_btn_, &QPushButton::clicked, this,
    &MainWindow::MinimizeWindow);
  agent->setSystemButton(QWK::WindowAgentBase::Minimize, minimize_window_btn_);
  title_bar_layout->addWidget(minimize_window_btn_);

  if (maximize_window_btn_ == nullptr) {
    maximize_window_btn_ = new QPushButton();
    maximize_window_btn_->setProperty("class", "title_bar_window_action_btn");
  }
  maximize_window_btn_->setText("keyboard_arrow_up");
  maximize_window_btn_->setFont(
    loader::FontLoader::GetRoundedMaterialSymbolFont());
  QObject::connect(maximize_window_btn_, &QPushButton::clicked, this,
    &MainWindow::ToggleMaximize);
  agent->setSystemButton(QWK::WindowAgentBase::Maximize, maximize_window_btn_);
  title_bar_layout->addWidget(maximize_window_btn_);

  if (close_window_btn_ == nullptr) {
    close_window_btn_ = new QPushButton();
    close_window_btn_->setProperty("class", "title_bar_window_close_btn");
  }
  close_window_btn_->setText("close");
  close_window_btn_->setFont(
    loader::FontLoader::GetRoundedMaterialSymbolFont());
  QObject::connect(close_window_btn_, &QPushButton::clicked, this,
    &MainWindow::CloseWindow);
  agent->setSystemButton(QWK::WindowAgentBase::Close, close_window_btn_);
  title_bar_layout->addWidget(close_window_btn_);

  QSpacerItem * window_place_holder = new QSpacerItem(32, 32,
    QSizePolicy::Expanding, QSizePolicy::Expanding);
  base_layout->addSpacerItem(window_place_holder);
}

void MainWindow::MinimizeWindow() {
  this->showMinimized();
}

void MainWindow::ToggleMaximize() {
  bool update_icon = false;
  if (this->maximize_window_btn_ == nullptr) {
    LOG(ERROR) << absl::StrCat("Maximize window button is a null pointer. ",
      "Skipping updating icons...");
  } else {
    update_icon = true;
  }

  if (this->isMaximized()) {
    this->showNormal();
    if (update_icon) {
      this->maximize_window_btn_->setText("keyboard_arrow_up");
    }
  } else {
    this->showMaximized();
    if (update_icon) {
      this->maximize_window_btn_->setText("keyboard_arrow_down");
    }
  }
}
void MainWindow::CloseWindow() {
  this->close();
}

}  // namespace frontend
}  // namespace flake
