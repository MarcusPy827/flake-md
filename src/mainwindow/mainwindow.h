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

#ifndef SRC_MAINWINDOW_MAINWINDOW_H_
#define SRC_MAINWINDOW_MAINWINDOW_H_

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTabWidget>

#include "src/theme_loader/theme_loader.h"

namespace flake {
namespace frontend {
class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit MainWindow(QWidget* parent = nullptr);
  ~MainWindow() = default;

 private:
  QWidget * base_layer_ = nullptr;
  QLabel * window_title_ = nullptr;
  QPushButton * file_menu_ = nullptr;
  QPushButton * minimize_window_btn_ = nullptr;
  QPushButton * maximize_window_btn_ = nullptr;
  QPushButton * close_window_btn_ = nullptr;
  QPushButton * side_bar_btn_ = nullptr;
  QLineEdit * search_bar_ = nullptr;
  QPushButton * menu_btn_ = nullptr;
  QPushButton * add_file_ = nullptr;
  QPushButton * workspace_btn_ = nullptr;
  QPushButton * workspace_desc_ = nullptr;
  QPushButton * fs_btn_ = nullptr;
  QPushButton * fs_desc_ = nullptr;
  QPushButton * search_btn_ = nullptr;
  QPushButton * search_desc_ = nullptr;
  QPushButton * history_btn_ = nullptr;
  QPushButton * history_desc_ = nullptr;
  QPushButton * settings_btn_ = nullptr;
  QPushButton * settings_desc_ = nullptr;
  QWidget * side_bar_ = nullptr;
  QTabWidget * browser_ = nullptr;

  loader::ThemeLoader * theme_loader_ = nullptr;

 private slots:
  void MinimizeWindow();
  void ToggleMaximize();
  void CloseWindow();
  void UpdateTitleBarIcons();
  void ToggleSideBar();

 protected:
  void changeEvent(QEvent *event) override;
};

}  // namespace frontend
}  // namespace flake

#endif  // SRC_MAINWINDOW_MAINWINDOW_H_
