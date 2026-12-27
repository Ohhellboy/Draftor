cmake_minimum_required(VERSION 3.20)
project(DraftorPowerL1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(DRAFTOR_PUBLIC_VALIDATION ON CACHE BOOL "")
set(DRAFTOR_RELEASE_BUILD ON CACHE BOOL "")
get_filename_component(PRODUCT "${CMAKE_CURRENT_LIST_DIR}/../../integration/product" ABSOLUTE)
set(HANIME_RESOURCE_ROOT "${CARD}/HANIME/IME/B_SHORT_TEXT_20261018" CACHE PATH "")
set(HANIME_INDEX_ROOT "${HANIME_RESOURCE_ROOT}" CACHE PATH "")
if(NOT EXISTS "${HANIME_RESOURCE_ROOT}/CANDIDATE_READY.json")
 message(FATAL_ERROR "CARD must point to a local extracted Waveshare Alpha 3 fixture")
endif()
add_compile_definitions(BGIME_L2_R1_TEST_ONLY=1 L2_HOST_ROOT="${CARD}" DRAFTOR_BOARD=WAVESHARE_RLCD42 DRAFTOR_WS_ROTATION_DEG=180
 DRAFTOR_BLOCK_BACKEND=1 HANIME_TEXT_CHAIN=1 DRAFTOR_SHARED_TEXT_VARIANT=3
 DRAFTOR_PERFORMANCE_COMMON=1 DRAFTOR_TEXT_RESIDENT=0 DRAFTOR_INPUT_PRESENT_COORD=0
 DRAFTOR_AUTH_HANDOFF=1 DRAFTOR_DISPLAY_TRANSACTION=1
 BGIME_L1_A_REV1_TEST_ONLY=1 BGIME_COUNT_SUPPLY=1 BGIME_RANKING_ARM=1 BGIME_ARCH3_R1=1
 BGIME_ARCH3_R1_1=1 BGIME_KEY_FENCE=0 BGIME_KEYFENCE_S3_AB=0 BGIME_A_REV1_DAILY=1
 WAVESHARE_R7_L1_AREV1_TEST_ONLY=1 R2_HOST_TEST=1
 R2_RELATION_ROOT="${CARD}/WAVESHARE_R7_L1_AREV1_RES_20261112")
include_directories("${PRODUCT}/dependencies/core/src" "${PRODUCT}/../../TestBuilds/menu-font")
add_subdirectory("${PRODUCT}" product EXCLUDE_FROM_ALL)
# Compile the current product fragments, including candidate peeks and pairing
# status, without regenerating or modifying any inherited preview fixtures.
set(DEVICE "${PRODUCT}/platform/device_main.cpp")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${DEVICE}")
file(READ "${DEVICE}" main)
function(fragment file first last)
 string(FIND "${main}" "${first}" begin)
 string(FIND "${main}" "${last}" end)
 if(begin LESS 0 OR end LESS_EQUAL begin)
  message(FATAL_ERROR "Product fragment missing: ${file}")
 endif()
 math(EXPR length "${end} - ${begin}")
 string(SUBSTRING "${main}" ${begin} ${length} code)
 file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/${file}.inc" "${code}")
endfunction()
fragment(power_horizontal " if(imeVisible&&!vertical&&!app->findOpen())" " // R1_MENU_FOOTER_BEGIN")
fragment(power_footer " // R1_MENU_FOOTER_BEGIN" " // R1_MENU_FOOTER_END")
function(preview target power)
 add_executable(${target} ../runtime_r1/footer_preview.cpp)
 target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
 target_link_libraries(${target} PRIVATE device_adapter adapter_fixture_publisher)
 target_compile_definitions(${target} PRIVATE DRAFTOR_POWER_PREVIEW=1 DRAFTOR_POWER_L1=${power}
  RESOURCE_ROOT="${HANIME_RESOURCE_ROOT}" INDEX_ROOT="${HANIME_INDEX_ROOT}")
endfunction()
preview(power_preview_off 0)
preview(power_preview_on 1)

# Only this test target sees the fake IDF declarations. Use the actual
# service function and driver; do not compile any test hooks in the App.
fragment(power_service "draftor::power::Adc batteryAdc;" "\n#endif\nstruct InitScheduling")
foreach(header esp_adc/adc_oneshot esp_adc/adc_cali esp_adc/adc_cali_scheme soc/adc_channel)
 file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/mock/${header}.h" "#pragma once\n")
endforeach()
add_executable(power_contract contract.cpp)
target_include_directories(power_contract PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/mock" "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(power_contract PRIVATE device_adapter)
target_compile_definitions(power_contract PRIVATE DRAFTOR_POWER_L1=1)
target_compile_options(power_contract PRIVATE -Wall -Wextra -Werror -UNDEBUG)
if(POWER_WRITING_DRIVER)
 add_executable(power_writing "${POWER_WRITING_DRIVER}")
 target_link_libraries(power_writing PRIVATE device_adapter)
 target_include_directories(power_writing PRIVATE "${PRODUCT}/tests" "${PRODUCT}/dependencies/release_resources" "${CMAKE_CURRENT_LIST_DIR}/../l2")
 target_compile_definitions(power_writing PRIVATE DRAFTOR_POWER_L1=1 RESOURCE_ROOT="${HANIME_RESOURCE_ROOT}" INDEX_ROOT="${HANIME_INDEX_ROOT}")
endif()
