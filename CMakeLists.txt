cmake_minimum_required(VERSION 3.22)
project(MadBoyPrakashUltimateStudio VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/JUCE/CMakeLists.txt")
    add_subdirectory(external/JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

juce_add_plugin(MadBoyPrakashUltimateStudio
    COMPANY_NAME "Prakash Studio"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE MbPs
    PLUGIN_CODE Mbp1
    FORMATS VST3 Standalone
    PRODUCT_NAME "MAD BOY PRAKASH - ULTIMATE STUDIO"
)

juce_generate_juce_header(MadBoyPrakashUltimateStudio)

set(PROJECT_SOURCES
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp
    Source/Core/ProjectTypes.h
    Source/Core/ParameterIds.h
    Source/Core/StateStore.h
    Source/Engine/SynthEngine.h
    Source/Engine/SynthEngine.cpp
    Source/Engine/ArpSequencer.h
    Source/Engine/ArpSequencer.cpp
    Source/UI/Theme/ClassicPalette.h
    Source/UI/Theme/TextureSynthesizer.h
    Source/UI/Theme/Glass3DEffects.h
    Source/UI/Theme/PageLookConfig.h
    Source/UI/Theme/ProLookAndFeel.h
    Source/UI/Theme/ProLookAndFeel.cpp
    Source/UI/Controls/AnimatedRotaryKnob.h
    Source/UI/Controls/AnimatedRotaryKnob.cpp
    Source/UI/Controls/ClassicVuMeter.h
    Source/UI/Controls/ClassicVuMeter.cpp
    Source/UI/Controls/LayerStackPanel.h
    Source/UI/Controls/LayerStackPanel.cpp
    Source/UI/Controls/CurveScopeDisplay.h
    Source/UI/Controls/CurveScopeDisplay.cpp
    Source/UI/Pages/PageInterfaces.h
    Source/UI/Pages/StudioHomePage.h
    Source/UI/Pages/SynthSoundPage.h
    Source/UI/Pages/SeqPerformancePage.h
    Source/UI/Pages/PageCustomizationSettingsPage.h
    Source/UI/Shell/StudioTopBar.h
    Source/UI/Shell/StudioFooterBar.h
    Source/UI/Shell/StudioMainShell.h
    Source/UI/Shell/StudioMainShell.cpp
    Source/Presets/FactoryPresets.h
    Source/Presets/FactoryPresets.cpp
)

target_sources(MadBoyPrakashUltimateStudio PRIVATE ${PROJECT_SOURCES})

target_compile_definitions(MadBoyPrakashUltimateStudio
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(MadBoyPrakashUltimateStudio
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_dsp
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
