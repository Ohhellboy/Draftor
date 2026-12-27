cmake_minimum_required(VERSION 3.20)
project(bgIME_L2_R1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(DRAFTOR_PUBLIC_VALIDATION ON CACHE BOOL "")
get_filename_component(PRODUCT "${CMAKE_CURRENT_LIST_DIR}/../../integration/product" ABSOLUTE)
set(HANIME_RESOURCE_ROOT "${CARD}/HANIME/IME/B_SHORT_TEXT_20261018" CACHE PATH "")
set(HANIME_INDEX_ROOT "${HANIME_RESOURCE_ROOT}" CACHE PATH "")
if(NOT EXISTS "${CARD}/WAVESHARE_R7_L1_AREV1_RES_20261112/relations.bgr")
 message(FATAL_ERROR "CARD must be the extracted public Waveshare new-card fixture")
endif()
add_compile_definitions(BGIME_L2_R1_TEST_ONLY=1 BGIME_L1_A_REV1_TEST_ONLY=1 DRAFTOR_BLOCK_BACKEND=1
 HANIME_TEXT_CHAIN=1 DRAFTOR_SHARED_TEXT_VARIANT=3 DRAFTOR_PERFORMANCE_COMMON=1 DRAFTOR_TEXT_RESIDENT=0
 DRAFTOR_INPUT_PRESENT_COORD=0 DRAFTOR_AUTH_HANDOFF=1 DRAFTOR_DISPLAY_TRANSACTION=1 BGIME_RANKING_ARM=1
 BGIME_ARCH3_R1=1 BGIME_ARCH3_R1_1=1 BGIME_KEY_FENCE=0 BGIME_KEYFENCE_S3_AB=0 R2_HOST_TEST=1
 BGIME_COUNT_SUPPLY=1 BGIME_A_REV1_DAILY=1 WAVESHARE_R7_L1_AREV1_TEST_ONLY=1
 R2_RELATION_ROOT="${CARD}/WAVESHARE_R7_L1_AREV1_RES_20261112"
 L2_HOST_ROOT="${CARD}" DRAFTOR_BOARD=WAVESHARE_RLCD42 DRAFTOR_WS_ROTATION_DEG=180)
include_directories("${PRODUCT}/dependencies/core/src")
add_subdirectory("${PRODUCT}" product)
add_executable(l2_host host.cpp)
target_link_libraries(l2_host PRIVATE device_adapter)
target_include_directories(l2_host PRIVATE "${PRODUCT}/tests" "${PRODUCT}/dependencies/release_resources")
target_compile_definitions(l2_host PRIVATE RESOURCE_ROOT="${HANIME_RESOURCE_ROOT}" INDEX_ROOT="${HANIME_RESOURCE_ROOT}")
# Same instrumentation for R1/R2. Neither driver is linked into firmware.
add_executable(r2_probe EXCLUDE_FROM_ALL r2_probe.cpp)
target_link_libraries(r2_probe PRIVATE device_adapter)
target_include_directories(r2_probe PRIVATE "${PRODUCT}/tests" "${PRODUCT}/dependencies/release_resources")
target_compile_definitions(r2_probe PRIVATE RESOURCE_ROOT="${HANIME_RESOURCE_ROOT}" INDEX_ROOT="${HANIME_RESOURCE_ROOT}")
if(R2_MIXED_TEST)
 target_compile_definitions(r2_probe PRIVATE R2_MIXED_TEST=1)
endif()
add_executable(manual_probe EXCLUDE_FROM_ALL manual_probe.cpp)
target_link_libraries(manual_probe PRIVATE device_adapter)
target_include_directories(manual_probe PRIVATE "${PRODUCT}/tests" "${PRODUCT}/dependencies/release_resources")
target_compile_definitions(manual_probe PRIVATE RESOURCE_ROOT="${HANIME_RESOURCE_ROOT}" INDEX_ROOT="${HANIME_RESOURCE_ROOT}")
