cmake_minimum_required(VERSION 3.16)

project(flake-md VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools)

add_subdirectory(vendor/abseil-cpp)
add_subdirectory(vendor/gtest)
add_subdirectory(vendor/qwindowkit)
add_subdirectory(cmake/material-color-utils)

set(TS_FILES 
  locales/flake-md_zh_CN.ts
)

set(PALETTE_UTILS_SOURCES
  vendor/material-color-utilities/cpp/palettes/core.h
  vendor/material-color-utilities/cpp/palettes/tones.h
  vendor/material-color-utilities/cpp/cam/hct.h
  vendor/material-color-utilities/cpp/utils/utils.h
)

include_directories(${PROJECT_SOURCE_DIR})

set(COMMON_SOURCES
  ${TS_FILES}
  ${PALETTE_UTILS_SOURCES}
  res/resources.qrc
  src/mainwindow/mainwindow.cc
  src/mainwindow/mainwindow.h
  src/utils/log/log.h
  src/utils/log/log.cc
  src/utils/strings/strings.h
  src/utils/strings/strings.cc
  src/utils/colors/colors.h
  src/utils/colors/colors.cc
  src/utils/color_palette_wrapper/color_palette_wrapper.h
  src/utils/color_palette_wrapper/color_palette_wrapper.cc
  src/theme_loader/theme_conf.h
  src/theme_loader/theme_loader.h
  src/theme_loader/theme_loader.cc
  src/font_loader/font_loader.h
  src/font_loader/font_loader.cc
)

set(PROJECT_SOURCES
  ${COMMON_SOURCES}
  src/main.cc
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
qt_add_executable(flake-md
  MANUAL_FINALIZATION
  ${PROJECT_SOURCES}
)
qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})

else()
  if(ANDROID)
    add_library(flake-md SHARED
      ${PROJECT_SOURCES}
    )
  
  else()
    add_executable(flake-md
      ${PROJECT_SOURCES}
    )
  endif()

  qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
endif()

target_link_libraries(flake-md 
  PRIVATE 
  Qt${QT_VERSION_MAJOR}::Widgets 
  absl::strings
  absl::flat_hash_map
  absl::raw_logging_internal
  absl::optional
  absl::log
  absl::log_initialize
  GTest::gtest_main
  MaterialColorUtils
)

target_link_libraries(flake-md 
  PUBLIC 
  QWindowKit::Widgets
)

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.flake-md)
endif()

set_target_properties(flake-md PROPERTIES
  ${BUNDLE_ID_OPTION}
  MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
  MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
  MACOSX_BUNDLE TRUE
  WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS 
  flake-md
  BUNDLE DESTINATION .
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
  qt_finalize_executable(flake-md)
endif()

include(CTest)
if(BUILD_TESTING)
  add_executable(flake_md_test
    ${COMMON_SOURCES}
    src/utils/color_palette_wrapper/color_palette_wrapper_test.cc
  )
  target_link_libraries(flake_md_test PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets 
    QWindowKit::Widgets
    absl::base
    absl::log
    absl::log_initialize
    GTest::gtest_main
    MaterialColorUtils
  )

  include(GoogleTest)
  gtest_discover_tests(flake_md_test)
endif()
