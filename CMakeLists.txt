
cmake_minimum_required(VERSION 3.22)

project(AnalogTape VERSION 1.0.0)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.8
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(AnalogTape
    COMPANY_NAME "MikeTheGrind Audio"
    BUNDLE_ID "com.mikethegrind.analogtape"
    PLUGIN_MANUFACTURER_CODE MGrd
    PLUGIN_CODE Atp1
    PRODUCT_NAME "Analog Tape"
    DESCRIPTION "Professional Analog Tape Saturator"
    FORMATS AU VST3
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(AnalogTape)

target_sources(AnalogTape PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_features(AnalogTape PRIVATE cxx_std_17)

target_compile_definitions(AnalogTape PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(AnalogTape PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
