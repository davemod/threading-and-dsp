cmake_minimum_required(VERSION 3.22)
project(ThreadingAndDSP VERSION 1.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(JUCE_DIR "" CACHE PATH "Use an existing JUCE checkout")
if(JUCE_DIR)
    add_subdirectory("${JUCE_DIR}" juce EXCLUDE_FROM_ALL)
else()
    include(FetchContent)
    FetchContent_Declare(juce GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
                              GIT_TAG d60b7a78030661574a615b586d9325ba7a7fa7dd)
    FetchContent_MakeAvailable(juce)
endif()

juce_add_plugin(Lesson PRODUCT_NAME "Threading and DSP" COMPANY_NAME "HfM"
    BUNDLE_ID de.hfm.threadinganddsp PLUGIN_MANUFACTURER_CODE Hfmu PLUGIN_CODE Tdsp
    FORMATS Standalone VST3 COPY_PLUGIN_AFTER_BUILD FALSE MICROPHONE_PERMISSION_ENABLED TRUE)
file(GLOB lesson_sources CONFIGURE_DEPENDS Source/*.cpp)
target_sources(Lesson PRIVATE ${lesson_sources})
target_compile_definitions(Lesson PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(Lesson PRIVATE juce::juce_dsp juce::juce_audio_utils PUBLIC juce::juce_recommended_config_flags)

if(NOT TARGET AudioPluginHost)
    add_subdirectory("${JUCE_SOURCE_DIR}/extras/AudioPluginHost" host EXCLUDE_FROM_ALL)
endif()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(samples "${CMAKE_CURRENT_BINARY_DIR}/samples")
add_custom_command(OUTPUT "${samples}/long.wav" "${samples}/one-shot.wav"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/make_samples.py" "${samples}"
    DEPENDS tools/make_samples.py VERBATIM)
add_custom_target(lesson_samples DEPENDS "${samples}/long.wav" "${samples}/one-shot.wav")
foreach(format Standalone VST3)
    add_dependencies(Lesson_${format} lesson_samples)
    if(APPLE)
        target_sources(Lesson_${format} PRIVATE "${samples}/long.wav" "${samples}/one-shot.wav")
        set_source_files_properties("${samples}/long.wav" "${samples}/one-shot.wav"
            PROPERTIES MACOSX_PACKAGE_LOCATION Resources GENERATED TRUE)
    endif()
endforeach()
target_compile_definitions(Lesson PRIVATE LESSON_SAMPLE_DIR="${samples}")

if(APPLE)
    # Seal the final bundle after JUCE writes the VST3 manifest and CMake copies the WAVs.
    foreach(format Standalone VST3)
        add_custom_command(TARGET Lesson_${format} POST_BUILD
            COMMAND /usr/bin/codesign --force --sign - "$<TARGET_BUNDLE_DIR:Lesson_${format}>" VERBATIM)
    endforeach()
endif()
