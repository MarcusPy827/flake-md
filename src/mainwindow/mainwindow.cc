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
#include <QGridLayout>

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
  this->setStyleSheet("QMainWindow { background: transparent; }");
  this->setAttribute(Qt::WA_TranslucentBackground);

  QString highlight_color = utils::ColorPaletteWrapper::
    GetSystemHighlightColor().name();
  std::unique_ptr<material_color_utilities::DynamicScheme> light_scheme =
    utils::ColorPaletteWrapper::GenScheme(highlight_color,
    utils::ColorSchemeType::kTonalSpot, false, 0.0);
  std::unique_ptr<material_color_utilities::DynamicScheme> dark_scheme =
    utils::ColorPaletteWrapper::GenScheme(highlight_color,
    utils::ColorSchemeType::kTonalSpot, true, 0.0);

  if (base_layer_ == nullptr) {
    base_layer_ = new QWidget();
    base_layer_->setProperty("class", "background_layer");
  }
  this->setCentralWidget(base_layer_);

  if (theme_loader_ == nullptr) {
    theme_loader_ = new loader::ThemeLoader(base_layer_, highlight_color, this);
  }

  QVBoxLayout * base_layout = new QVBoxLayout();
  base_layout->setContentsMargins(1, 1, 1, 1);
  base_layout->setSpacing(0);
  base_layer_->setLayout(base_layout);

  QWidget * title_bar = new QWidget();
  title_bar->setProperty("class", "title_bar");
  agent->setTitleBar(title_bar);
  base_layout->addWidget(title_bar);

  QHBoxLayout * title_bar_layout = new QHBoxLayout();
  title_bar_layout->setContentsMargins(8, 0, 8, 0);
  title_bar_layout->setSpacing(6);
  title_bar->setLayout(title_bar_layout);

  if (file_menu_ == nullptr) {
    file_menu_ = new QPushButton();
    file_menu_->setProperty("class", "title_bar_menu_item");
  }
  file_menu_->setText(tr("&File"));
  agent->setHitTestVisible(file_menu_, true);
  title_bar_layout->addWidget(file_menu_);

  QSpacerItem * menu_bar_spacer = new QSpacerItem(32, 32,
    QSizePolicy::Expanding, QSizePolicy::Expanding);
  title_bar_layout->addSpacerItem(menu_bar_spacer);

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

  QWidget * app_bar = new QWidget();
  app_bar->setProperty("class", "app_bar");
  base_layout->addWidget(app_bar);

  QHBoxLayout * app_bar_layout = new QHBoxLayout();
  app_bar_layout->setContentsMargins(16, 0, 8, 0);
  app_bar_layout->setSpacing(0);
  app_bar_layout->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
  app_bar->setLayout(app_bar_layout);

  if (side_bar_btn_ == nullptr) {
    side_bar_btn_ = new QPushButton();
    side_bar_btn_->setProperty("class", "app_bar_icon_btn");
  }
  side_bar_btn_->setText("menu_open");
  side_bar_btn_->setFont(loader::FontLoader::GetRoundedMaterialSymbolFont());
  QObject::connect(side_bar_btn_, &QPushButton::clicked, this,
    &MainWindow::ToggleSideBar);
  app_bar_layout->addWidget(side_bar_btn_);

  QSpacerItem * leading_icon_btn_padding = new QSpacerItem(16, 48,
      QSizePolicy::Fixed, QSizePolicy::Fixed);
  app_bar_layout->addSpacerItem(leading_icon_btn_padding);

  QGridLayout * search_bar_layout_internal = new QGridLayout();
  search_bar_layout_internal->setContentsMargins(0, 0, 0, 0);
  search_bar_layout_internal->setSpacing(0);
  app_bar_layout->addLayout(search_bar_layout_internal);

  if (search_bar_ == nullptr) {
    search_bar_ = new QLineEdit();
    search_bar_->setProperty("class", "app_bar_search_bar");
  }
  search_bar_->setPlaceholderText(tr("Search workspace..."));
  search_bar_layout_internal->addWidget(search_bar_, 0, 0);

  QHBoxLayout * search_bar_icon_btn_layout_internal = new QHBoxLayout();
  search_bar_icon_btn_layout_internal->setContentsMargins(0, 0, 0, 0);
  search_bar_icon_btn_layout_internal->setSpacing(0);
  search_bar_layout_internal->addLayout(
  search_bar_icon_btn_layout_internal, 0, 0, Qt::AlignRight |
    Qt::AlignVCenter);

  QPushButton * search_icon = new QPushButton();
  search_icon->setProperty("class", "app_bar_icon_btn");
  search_icon->setText("search");
  search_icon->setFont(loader::FontLoader::GetRoundedMaterialSymbolFont());
  search_bar_icon_btn_layout_internal->addWidget(search_icon);

  QSpacerItem * search_bar_icon_btn_padding = new QSpacerItem(4, 1,
    QSizePolicy::Fixed, QSizePolicy::Fixed);
  search_bar_icon_btn_layout_internal->addSpacerItem(
    search_bar_icon_btn_padding);

  QSpacerItem * title_trailing_spacer_internal = new QSpacerItem(8, 48,
    QSizePolicy::Fixed, QSizePolicy::Fixed);
  app_bar_layout->addSpacerItem(title_trailing_spacer_internal);

  if (menu_btn_ == nullptr) {
    menu_btn_ = new QPushButton();
    menu_btn_->setProperty("class", "app_bar_icon_btn");
  }
  menu_btn_->setText("more_vert");
  menu_btn_->setFont(loader::FontLoader::GetRoundedMaterialSymbolFont());
  app_bar_layout->addWidget(menu_btn_);

  QHBoxLayout * window_content_layout = new QHBoxLayout();
  window_content_layout->setContentsMargins(0, 0, 0, 0);
  window_content_layout->setSpacing(0);
  base_layout->addLayout(window_content_layout);

  QWidget * navigation_rail = new QWidget();
  navigation_rail->setProperty("class", "nav_rail");
  navigation_rail->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
  window_content_layout->addWidget(navigation_rail);

  QVBoxLayout * navigation_rail_layout = new QVBoxLayout();
  navigation_rail_layout->setContentsMargins(0, 16, 0, 16);
  navigation_rail_layout->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
  navigation_rail_layout->setSpacing(0);
  navigation_rail->setLayout(navigation_rail_layout);

  if (add_file_ == nullptr) {
    add_file_ = new QPushButton();
    add_file_->setProperty("class", "fab");
  }
  add_file_->setText("add");
  add_file_->setFont(loader::FontLoader::GetRoundedMaterialSymbolFont());
  navigation_rail_layout->addWidget(add_file_);

  QSpacerItem * nav_rail_spacer_top = new QSpacerItem(8, 8,
    QSizePolicy::Fixed, QSizePolicy::Expanding);
  navigation_rail_layout->addSpacerItem(nav_rail_spacer_top);

  QSpacerItem * nav_rail_spacer_bottom = new QSpacerItem(8, 8,
    QSizePolicy::Fixed, QSizePolicy::Expanding);
  navigation_rail_layout->addSpacerItem(nav_rail_spacer_bottom);

  if (side_bar_ == nullptr) {
    side_bar_ = new QWidget();
    side_bar_->setProperty("class", "side_bar");
  }
  window_content_layout->addWidget(side_bar_);

  if (browser_ == nullptr) {
    browser_ = new QTabWidget();
    browser_->setProperty("class", "md_tab");
  }
  window_content_layout->addWidget(browser_);
}

void MainWindow::MinimizeWindow() {
  this->showMinimized();
}

void MainWindow::ToggleMaximize() {
  if (this->isMaximized()) {
    this->showNormal();
  } else {
    this->showMaximized();
  }
}

void MainWindow::CloseWindow() {
  this->close();
}

void MainWindow::UpdateTitleBarIcons() {
  bool update_icon = false;
  if (this->maximize_window_btn_ == nullptr) {
    LOG(ERROR) << absl::StrCat("Maximize window button is a null pointer. ",
      "Skipping updating icons...");
  } else {
    update_icon = true;
  }

  bool update_window_border = false;
  if (this->base_layer_ == nullptr || theme_loader_ == nullptr) {
    LOG(ERROR) << absl::StrCat(
      "Either ase layer widget or theme loader is a null pointer. ",
      "Skipping updating icons...");
  } else {
    update_window_border = true;
  }

  if (update_icon) {
    if (this->isMaximized()) {
      this->maximize_window_btn_->setText("keyboard_arrow_down");
    } else {
      this->maximize_window_btn_->setText("keyboard_arrow_up");
    }
  }

  if (update_window_border) {
    if (this->isMaximized()) {
      base_layer_->setProperty("class", "");
      base_layer_->setProperty("class", "background_layer_maximized");
      theme_loader_->LoadThemeFromMap(theme_loader_->IsDarkMode());
    } else {
      base_layer_->setProperty("class", "");
      base_layer_->setProperty("class", "background_layer");
      theme_loader_->LoadThemeFromMap(theme_loader_->IsDarkMode());
    }
  }
}

void MainWindow::changeEvent(QEvent *event) {
  if (event->type() == QEvent::WindowStateChange) {
    UpdateTitleBarIcons();
  }
  QMainWindow::changeEvent(event);
}

void MainWindow::ToggleSideBar() {
  if (side_bar_ == nullptr) {
    LOG(ERROR) << absl::StrCat("Could NOT toggle uninitialized side bar",
      ", aborting...");
    return;
  }

  bool update_menu_icon = false;
  if (side_bar_btn_ == nullptr) {
    LOG(ERROR) << absl::StrCat("Side bar icon button is NOT initialized, ",
      "skipping updating icons..");
  } else {
    update_menu_icon = true;
  }

  if (side_bar_->isVisible()) {
    side_bar_->setVisible(false);
    if (update_menu_icon) {
      side_bar_btn_->setText("menu");
    }
  } else {
    side_bar_->setVisible(true);
    if (update_menu_icon) {
      side_bar_btn_->setText("menu_open");
    }
  }
}

}  // namespace frontend
}  // namespace flake
