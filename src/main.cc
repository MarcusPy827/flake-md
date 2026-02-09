#include <QApplication>
#include <QLocale>
#include <QTranslator>

#include "src/mainwindow/mainwindow.h"

#include "absl/log/initialize.h"

int main(int argc, char* argv[]) {
  QApplication a(argc, argv);
  QGuiApplication::setAttribute(Qt::AA_DontCreateNativeWidgetSiblings);
  absl::InitializeLog();

  QTranslator translator;
  const QStringList ui_lang = QLocale::system().uiLanguages();
  for (const QString& locale : ui_lang) {
    const QString base_name = "flake-md_" + QLocale(locale).name();
    if (translator.load(":/i18n/" + base_name)) {
      a.installTranslator(&translator);
      break;
    }
  }

  flake::frontend::MainWindow w;
  w.show();
  return a.exec();
}
