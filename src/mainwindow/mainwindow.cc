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
#include "src/mainwindow/ui_mainwindow.h"

namespace flake {
namespace frontend {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui_(new
    Ui::MainWindow) {
  ui_->setupUi(this);
}

MainWindow::~MainWindow() {
  delete ui_;
}

}  // namespace frontend
}  // namespace flake
