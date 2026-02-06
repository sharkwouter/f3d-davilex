cmake_minimum_required(VERSION 3.19)

project(davilex-plugin)

include(GNUInstallDirs)

find_package(f3d REQUIRED COMPONENTS pluginsdk)

f3d_plugin_init()

f3d_plugin_declare_reader(
  NAME "DavilexReader"
  EXTENSIONS "d3d"
  MIMETYPES "application/vnd.davilex"
  VTK_READER vtkF3DDavilexReader
  FORMAT_DESCRIPTION "Davilex model reader"
)

f3d_plugin_build(
  NAME "davilex"
  VERSION 1.0
  DESCRIPTION "Support for d3d files from Davilex games"
  MIMETYPE_XML_FILES "${CMAKE_CURRENT_SOURCE_DIR}/f3d-davilex-formats.xml"
  CONFIGURATION_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/configs/config.d" "${CMAKE_CURRENT_SOURCE_DIR}/configs/thumbnail.d"
  FREEDESKTOP
)
