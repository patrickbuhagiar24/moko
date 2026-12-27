if(NOT CMAKE_TOOLCHAIN_FILE)
  message(FATAL_ERROR "CMAKE_TOOLCHAIN_FILE required for android. See ${CMAKE_SOURCE_DIR}/cmake/README.md")
endif()

set(ARCH_DEFINES -DTARGET_POSIX -DTARGET_LINUX -DTARGET_ANDROID)
set(SYSTEM_DEFINES -D__STDC_CONSTANT_MACROS -D__BIONIC_NO_PAGE_SIZE_MACRO)

# Main cpp
set(CORE_MAIN_SOURCE ${CMAKE_SOURCE_DIR}/xbmc/platform/android/activity/XBMCApp.cpp)

set(PLATFORM_DIR platform/linux)
set(PLATFORMDEFS_DIR platform/posix)

# The only supported device is the Amlogic p291: 32-bit ARM (armeabi-v7a),
# Cortex-A53. Refuse arm64/x86 targets instead of silently building for them.
if(WITH_ARCH AND NOT WITH_ARCH STREQUAL "arm")
  message(FATAL_ERROR "moko only supports armeabi-v7a (Amlogic p291); WITH_ARCH=${WITH_ARCH} is not supported.")
endif()
if(CPU AND NOT CPU STREQUAL "armeabi-v7a")
  message(FATAL_ERROR "moko only supports armeabi-v7a (Amlogic p291); CPU=${CPU} is not supported.")
endif()
set(ARCH arm)
set(NEON True)

# Additional SYSTEM_DEFINES
list(APPEND SYSTEM_DEFINES -DHAS_ZEROCONF)

set(ENABLE_X11 OFF CACHE BOOL "" FORCE)
set(ENABLE_OPTICAL OFF CACHE BOOL "" FORCE)
set(ENABLE_MDNS OFF CACHE BOOL "" FORCE)

list(APPEND DEPLIBS android log jnigraphics mediandk)
