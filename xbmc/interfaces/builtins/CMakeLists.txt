set(SOURCES AddonBuiltins.cpp
            ApplicationBuiltins.cpp
            Builtins.cpp
            CECBuiltins.cpp
            GUIBuiltins.cpp
            GUIControlBuiltins.cpp
            GUIContainerBuiltins.cpp
            LibraryBuiltins.cpp
            OpticalBuiltins.cpp
            PlayerBuiltins.cpp
            ProfileBuiltins.cpp
            SkinBuiltins.cpp
            SystemBuiltins.cpp
            WeatherBuiltins.cpp)

set(HEADERS AddonBuiltins.h
            AndroidBuiltins.h
            ApplicationBuiltins.h
            Builtins.h
            CECBuiltins.h
            GUIBuiltins.h
            GUIContainerBuiltins.h
            GUIControlBuiltins.h
            LibraryBuiltins.h
            OpticalBuiltins.h
            PlayerBuiltins.h
            ProfileBuiltins.h
            SkinBuiltins.h
            SystemBuiltins.h
            WeatherBuiltins.h)

if(CORE_SYSTEM_NAME STREQUAL android)
  list(APPEND SOURCES AndroidBuiltins.cpp)
  list(APPEND HEADERS AndroidBuiltins.h)
endif()

core_add_library(interfaces_builtins)
