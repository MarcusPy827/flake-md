/*
 * Copyright (C) 2025 MarcusPy827
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef SRC_THEME_LOADER_THEME_CONF_H_
#define SRC_THEME_LOADER_THEME_CONF_H_

#include <memory>

#include <QStringLiteral>
#include <QString>
#include <QMap>
#include <QList>

#include "vendor/material-color-utilities/cpp/dynamiccolor/dynamic_scheme.h"
#include "src/utils/strings/strings.h"

namespace flake {
namespace loader {

struct StyleTuple {
  QString light_style;
  QString dark_style;
};

struct SchemeTuple {
  std::unique_ptr<material_color_utilities::DynamicScheme> light;
  std::unique_ptr<material_color_utilities::DynamicScheme> dark;
};

static QString GetAppBackground(
  const std::unique_ptr<material_color_utilities::DynamicScheme>& palette) {
  uint32_t bg_color = palette->GetBackground();
  QString hex_color = QString::asprintf("#%06x", bg_color & 0xFFFFFF);

  return utils::Strings::TemplateCat(
    QStringLiteral(R"""(
      *[class='background_layer'] {
          background: %t1%;
      })"""), QList<QString>{hex_color});
}

static StyleTuple GetThemeMap(const SchemeTuple& conf) {
  return {
    GetAppBackground(conf.light),
    GetAppBackground(conf.dark)
  };
}

}  // namespace loader
}  // namespace flake

#endif  // SRC_THEME_LOADER_THEME_CONF_H_
