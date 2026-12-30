set(SOURCES GUIInfo.cpp
            GUIInfoHelper.cpp
            GUIInfoProviders.cpp
            GUIInfoLabel.cpp
            GUIInfoBool.cpp
            GUIInfoColor.cpp
            GUIInfoUtils.cpp
            AddonsGUIInfo.cpp
            GUIControlsGUIInfo.cpp
            LibraryGUIInfo.cpp
            PlayerGUIInfo.cpp
            SkinGUIInfo.cpp
            SystemGUIInfo.cpp
            VideoGUIInfo.cpp
            VisualisationGUIInfo.cpp
            WeatherGUIInfo.cpp)

set(HEADERS GUIInfo.h
            GUIInfoHelper.h
            GUIInfoLabels.h
            GUIInfoProvider.h
            GUIInfoProviders.h
            GUIInfoLabel.h
            GUIInfoBool.h
            GUIInfoColor.h
            GUIInfoUtils.h
            IGUIInfoProvider.h
            AddonsGUIInfo.h
            GUIControlsGUIInfo.h
            LibraryGUIInfo.h
            PlayerGUIInfo.h
            SkinGUIInfo.h
            SystemGUIInfo.h
            VideoGUIInfo.h
            VisualisationGUIInfo.h
            WeatherGUIInfo.h)

core_add_library(guilib_guiinfo)
