cmake_minimum_required(VERSION 3.22)

project(uFxTuner VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.12
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(uFxTuner
    COMPANY_NAME "uFx"
    PLUGIN_MANUFACTURER_CODE uFx1
    PLUGIN_CODE Tunr
    FORMATS VST3 Standalone AU
    PRODUCT_NAME "uFx Tuner"
    BUNDLE_ID com.ufxaudio.ufxtuner
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "uFx Tuner needs your audio input to process it."
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx Analyzer)

target_sources(uFxTuner PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/UserPresets.h
    Source/Look.h
    Source/dsp/TunerDsp.h)

target_compile_definitions(uFxTuner PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

# ASIO drivers in the Windows standalone app. JUCE has shipped the ASIO headers since 8.0.11, so no SDK folder is needed here.
if(WIN32)
    target_compile_definitions(uFxTuner PUBLIC JUCE_ASIO=1)
endif()

target_link_libraries(uFxTuner
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# JUCE-free DSP test (no framework needed)
enable_testing()
add_executable(uFxTunerDspTest tests/DspTest.cpp)
target_include_directories(uFxTunerDspTest PRIVATE Source/dsp)
add_test(NAME uFxTunerDspTest COMMAND uFxTunerDspTest)
