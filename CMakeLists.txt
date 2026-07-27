cmake_minimum_required(VERSION 3.8...3.28)

project(installer C CXX)

set(CMAKE_SYSTEM_NAME "Xenon")

# Toolchain modules
set(CMAKE_XENON_TOOLCHAIN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/xbox-common/extern/cmake-xenon-toolchain")
include("${CMAKE_XENON_TOOLCHAIN_DIR}/cmake/config.cmake")
include("${CMAKE_XENON_TOOLCHAIN_DIR}/cmake/compiler.cmake")

# Include directories
include_directories(
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Application"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Common"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Util"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/ftpd"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/xbox-common/xkelib"
)

# Source files
set(INSTALLER_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Application/FSDIApp.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Application/FSDIUIApp.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/dashLaunch.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/filerData.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/filerList.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ftpd/permdb.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ftpd/SlimFTPd.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ftpd/tree.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ftpd/userdb.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ftpd/vfs.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/iniData.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/iniList.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/installer.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/optionsData.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/optionsList.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/sysInfo.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/updSvr.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Util/DataEntry.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Util/dlDrives.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Util/logging.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Util/Nand.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Util/Resource.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Util/Strings.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Util/XboxUtil.cpp"
)

# Add Xenon Executable using xex/xex.xml
add_xenon_executable(installer "${CMAKE_CURRENT_SOURCE_DIR}/xex/xex.xml" "${INSTALLER_SOURCES}")

# Linker options
target_link_options(installer PRIVATE
    "/ALIGN:128,4096"
)

# Post-build command using xextool
set(XEXTOOL_EXE "${CMAKE_CURRENT_SOURCE_DIR}/extern/xbox-common/bin/xextool.exe")

add_custom_command(
    TARGET installer POST_BUILD
    COMMAND "${XEXTOOL_EXE}" -r a -e d -o "$<TARGET_FILE_DIR:installer>/default.xex" "$<TARGET_FILE:installer>"
    COMMENT "Running xextool to remove encryption and restrictions..."
)
