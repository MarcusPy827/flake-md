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

#include "src/utils/strings/strings.h"
#include "src/utils/color_palette_wrapper/color_palette_wrapper.h"
#include "vendor/material-color-utilities/cpp/dynamiccolor/dynamic_scheme.h"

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
  material_color_utilities::Argb bg_color = palette->GetSurface();
  QString bg_hex = utils::ColorPaletteWrapper::Argb2Hex(bg_color);

  return utils::Strings::TemplateCat(
    QStringLiteral(R"""(
      *[class='background_layer'] {
          background: %t1%;
      })"""), QList<QString>{bg_hex});
}

static QString GetTitleBarStyle(
  const std::unique_ptr<material_color_utilities::DynamicScheme>& palette) {

  return utils::Strings::TemplateCat(
    QStringLiteral(R"""(
      *[class='title_bar'] {
          min-height: 32px;
          max-height: 32px;
          background: transparent;
      })"""), QList<QString>{});
}

static QString GetWindowTitleStyle(
  const std::unique_ptr<material_color_utilities::DynamicScheme>& palette) {
  material_color_utilities::Argb text_color = palette->GetPrimary();
  QString text_hex = utils::ColorPaletteWrapper::Argb2Hex(text_color, true);

  return utils::Strings::TemplateCat(
    QStringLiteral(R"""(
      *[class='window_title'] {
          color: %t1%;
          font-size: 18px;
          font-weight: bold;
      })"""), QList<QString>{text_hex});
}

static StyleTuple GetThemeMap(const SchemeTuple& conf) {
  return {
    GetAppBackground(conf.light)
      + GetTitleBarStyle(conf.light)
      + GetWindowTitleStyle(conf.light),
    GetAppBackground(conf.dark)
      + GetTitleBarStyle(conf.dark)
      + GetWindowTitleStyle(conf.dark)
  };
}

}  // namespace loader
}  // namespace flake

#endif  // SRC_THEME_LOADER_THEME_CONF_H_
