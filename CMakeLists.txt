cmake_minimum_required(VERSION 3.22)
project(Clawpressor VERSION 0.2.2 LANGUAGES C CXX)

include(FetchContent)
FetchContent_Declare(juce GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.16-security GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(juce)
FetchContent_Declare(cat_ui GIT_REPOSITORY https://github.com/SpeakingColors/cat-ui GIT_TAG 70a235c3f3f776b9c88fdafc9f8453554aae7de2)
FetchContent_MakeAvailable(cat_ui)

juce_add_binary_data(S87Fonts HEADER_NAME S87Fonts.h NAMESPACE s87fonts SOURCES assets/fonts/BarlowCondensed-SemiBold.ttf assets/fonts/BarlowCondensed-Bold.ttf assets/fonts/JetBrainsMono-Regular.ttf)
set_target_properties(S87Fonts PROPERTIES POSITION_INDEPENDENT_CODE ON)
juce_add_plugin(Clawpressor
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/packaging/icon/clawpressor-512.png" ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/packaging/icon/clawpressor-256.png"
    COMPANY_NAME "Studio 87"
    PLUGIN_MANUFACTURER_CODE Spco
    PLUGIN_CODE Claw
    FORMATS VST3 Standalone
    PRODUCT_NAME "Clawpressor"
    IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE
    VST3_CATEGORIES Fx Dynamics
    COPY_PLUGIN_AFTER_BUILD FALSE)

enable_testing()
add_executable(claw_dsp_test tests/dsp_test.cpp)
target_include_directories(claw_dsp_test PRIVATE include)
add_test(NAME dsp COMMAND claw_dsp_test)
add_executable(claw_engine_test tests/engine_test.cpp)
target_include_directories(claw_engine_test PRIVATE include)
add_test(NAME engine COMMAND claw_engine_test)
add_executable(claw_link_test tests/test_updater_link.cpp)
add_test(NAME updater_link COMMAND claw_link_test)

target_sources(Clawpressor PRIVATE src/PluginProcessor.cpp src/PluginEditor.cpp)
target_include_directories(Clawpressor PRIVATE include src)
target_compile_definitions(Clawpressor PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_DISPLAY_SPLASH_SCREEN=0)
target_link_libraries(Clawpressor PRIVATE S87Fonts cat_ui juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
