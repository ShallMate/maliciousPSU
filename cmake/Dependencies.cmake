include_guard(GLOBAL)

include(FetchContent)
find_package(Git REQUIRED)
find_package(Threads REQUIRED)
find_package(OpenMP REQUIRED COMPONENTS CXX)

set(ABSL_PROPAGATE_CXX_STD ON CACHE BOOL "" FORCE)
set(ABSL_BUILD_TESTING OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  abseil
  GIT_REPOSITORY https://github.com/abseil/abseil-cpp.git
  GIT_TAG 20240116.2
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(abseil)

set(FMT_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt.git
  GIT_TAG 10.2.1
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(fmt)

set(SPDLOG_FMT_EXTERNAL ON CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_BENCH OFF CACHE BOOL "" FORCE)
set(SPDLOG_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG v1.13.0
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(spdlog)

set(LIBOTE_STD_VER 20 CACHE STRING "" FORCE)
set(CRYPTO_TOOLS_STD_VER 20 CACHE STRING "" FORCE)
set(ENABLE_COPROTO ON CACHE BOOL "" FORCE)
set(ENABLE_BOOST ON CACHE BOOL "" FORCE)
set(ENABLE_CIRCUITS ON CACHE BOOL "" FORCE)
set(ENABLE_SODIUM ON CACHE BOOL "" FORCE)
set(ENABLE_RELIC OFF CACHE BOOL "" FORCE)
set(ENABLE_SIMPLESTOT ON CACHE BOOL "" FORCE)
set(ENABLE_SIMPLESTOT_ASM ON CACHE BOOL "" FORCE)
set(ENABLE_IKNP ON CACHE BOOL "" FORCE)
set(ENABLE_KOS ON CACHE BOOL "" FORCE)
set(ENABLE_SOFTSPOKEN_OT ON CACHE BOOL "" FORCE)
set(ENABLE_SILENTOT ON CACHE BOOL "" FORCE)
set(ENABLE_SILENT_VOLE ON CACHE BOOL "" FORCE)
set(ENABLE_PPRF ON CACHE BOOL "" FORCE)
set(ENABLE_BITPOLYMUL ON CACHE BOOL "" FORCE)
set(ENABLE_LOGVOLE OFF CACHE BOOL "" FORCE)
set(ENABLE_OPENSSL OFF CACHE BOOL "" FORCE)
set(ENABLE_SSE ON CACHE BOOL "" FORCE)
set(ENABLE_AVX ON CACHE BOOL "" FORCE)
set(ENABLE_AVX2 ON CACHE BOOL "" FORCE)
set(ENABLE_AVX512 ${ONEMALPSU_NATIVE_OPTIMIZATIONS} CACHE BOOL "" FORCE)
set(ENABLE_BMI2 ${ONEMALPSU_NATIVE_OPTIMIZATIONS} CACHE BOOL "" FORCE)
set(FETCH_AUTO ON CACHE BOOL "" FORCE)
set(FETCH_COPROTO ON CACHE BOOL "" FORCE)
set(FETCH_BOOST ON CACHE BOOL "" FORCE)
set(FETCH_LIBDIVIDE ON CACHE BOOL "" FORCE)
set(FETCH_SODIUM ON CACHE BOOL "" FORCE)
set(FETCH_BITPOLYMUL ON CACHE BOOL "" FORCE)
set(NO_KOS_WARNING ON CACHE BOOL "" FORCE)
set(NO_SYSTEM_PATH ON CACHE BOOL "" FORCE)
set(COPROTO_NO_SYSTEM_PATH ON CACHE BOOL "" FORCE)
set(COPROTO_FETCH_AUTO ON CACHE BOOL "" FORCE)
set(COPROTO_FETCH_BOOST ON CACHE BOOL "" FORCE)
set(MACORO_TESTS OFF CACHE BOOL "" FORCE)
set(LIBOTE_BUILD_DIR "${CMAKE_BINARY_DIR}/_deps/libote-build" CACHE PATH "" FORCE)
set(CRYPTOTOOLS_BUILD_DIR
    "${CMAKE_BINARY_DIR}/_deps/libote-build/cryptoTools" CACHE PATH "" FORCE)
set(OC_THIRDPARTY_CLONE_DIR
    "${CMAKE_BINARY_DIR}/_deps/libote-thirdparty/src" CACHE PATH "" FORCE)
set(OC_THIRDPARTY_INSTALL_PREFIX
    "${CMAKE_BINARY_DIR}/_deps/libote-thirdparty/install" CACHE PATH "" FORCE)
set(OC_THIRDPARTY_HINT
    "${CMAKE_BINARY_DIR}/_deps/libote-thirdparty/install" CACHE PATH "" FORCE)
file(MAKE_DIRECTORY "${LIBOTE_BUILD_DIR}" "${CRYPTOTOOLS_BUILD_DIR}")

if(NOT TARGET libdivide)
  add_library(libdivide INTERFACE IMPORTED GLOBAL)
  set_target_properties(
    libdivide PROPERTIES
      INTERFACE_INCLUDE_DIRECTORIES "${OC_THIRDPARTY_INSTALL_PREFIX}/include"
  )
endif()

FetchContent_Declare(
  libote
  GIT_REPOSITORY https://github.com/osu-crypto/libOTe.git
  GIT_TAG 0412d3114bcf9c9955d0647aad8e49fe6a444461
  GIT_SHALLOW FALSE
  GIT_SUBMODULES_RECURSE TRUE
  PATCH_COMMAND
    "${CMAKE_COMMAND}"
      -DPATCH_SOURCE_DIR=<SOURCE_DIR>
      -DPATCH_FILE=${CMAKE_CURRENT_LIST_DIR}/patches/libote-fetch-mkdir.patch
      -P "${CMAKE_CURRENT_LIST_DIR}/ApplyGnuPatchIfNeeded.cmake"
    COMMAND "${CMAKE_COMMAND}"
      -DLIBOTE_SOURCE_DIR=<SOURCE_DIR>
      -P "${CMAKE_CURRENT_LIST_DIR}/PatchLibOte.cmake"
)
FetchContent_MakeAvailable(libote)
if(NOT TARGET oc::libOTe)
  add_library(oc::libOTe ALIAS libOTe)
endif()

FetchContent_Declare(
  blake3_source
  GIT_REPOSITORY https://github.com/BLAKE3-team/BLAKE3.git
  GIT_TAG 1.5.1
  GIT_SHALLOW TRUE
)
FetchContent_GetProperties(blake3_source)
if(NOT blake3_source_POPULATED)
  FetchContent_Populate(blake3_source)
  add_subdirectory(
    "${blake3_source_SOURCE_DIR}/c"
    "${blake3_source_BINARY_DIR}/c"
    EXCLUDE_FROM_ALL
  )
endif()
if(NOT TARGET BLAKE3::blake3)
  add_library(BLAKE3::blake3 ALIAS blake3)
endif()

FetchContent_Declare(
  secure_join_source
  GIT_REPOSITORY https://github.com/ladnir/secure-join.git
  GIT_TAG 377ca63b9d8f4f6aede0d3a2e3d9078973a3ee10
  GIT_SHALLOW FALSE
  PATCH_COMMAND
    "${CMAKE_COMMAND}"
      -DPATCH_SOURCE_DIR=<SOURCE_DIR>
      -DPATCH_FILE=${CMAKE_CURRENT_LIST_DIR}/patches/secure_join_libote_compat.patch
      -P "${CMAKE_CURRENT_LIST_DIR}/ApplyGnuPatchIfNeeded.cmake"
)
FetchContent_GetProperties(secure_join_source)
if(NOT secure_join_source_POPULATED)
  FetchContent_Populate(secure_join_source)
endif()

file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated/secure-join")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/secure-join/config.h"
  "#pragma once\n/* #undef SECUREJOIN_ENABLE_PAILLIER */\n"
  "/* #undef SECUREJOIN_ENABLE_FAKE_GEN */\n"
  "#define SEC_JOIN_ROOT_DIRECTORY \".\"\n")

set(SECURE_JOIN_SOURCES
  AggTree/AggTree.cpp AggTree/Level.cpp AggTree/PlainAggTree.cpp
  CorGenerator/Batch.cpp CorGenerator/BinOleBatch.cpp
  CorGenerator/CorGenerator.cpp CorGenerator/F4BitOtBatch.cpp
  CorGenerator/OtBatch.cpp CorGenerator/Request.cpp CorGenerator/TritOtBatch.cpp
  GMW/Circuit.cpp GMW/Gmw.cpp Join/OmJoin.cpp Join/OoJoin.cpp Join/Table.cpp
  Perm/AltModComposedPerm.cpp Perm/AltModPerm.cpp Perm/ComposedPerm.cpp
  Perm/LowMCPerm.cpp Perm/PermCorrelation.cpp Perm/Permutation.cpp
  Perm/PprfPermGen.cpp Prf/AltModKeyMult.cpp Prf/AltModPrf.cpp
  Prf/AltModPrfProto.cpp Prf/ConvertToF3.cpp Prf/F2LinearCode.cpp
  Prf/F3LinearCode.cpp Prf/mod3.cpp Sort/BitInjection.cpp Sort/RadixSort.cpp
  TableOps/Extract.cpp TableOps/GroupBy.cpp TableOps/Where.cpp
  TableOps/WhereParser.cpp Util/Trim.cpp)
list(TRANSFORM SECURE_JOIN_SOURCES
  PREPEND "${secure_join_source_SOURCE_DIR}/secure-join/")
add_library(secure_join_impl STATIC ${SECURE_JOIN_SOURCES})
target_include_directories(secure_join_impl PUBLIC
  "${CMAKE_CURRENT_BINARY_DIR}/generated"
  "${secure_join_source_SOURCE_DIR}")
target_compile_features(secure_join_impl PUBLIC cxx_std_20)
target_compile_definitions(secure_join_impl PUBLIC mMultType=mLpnMultType)
target_compile_options(secure_join_impl PRIVATE
  -fpermissive -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare)
target_link_libraries(secure_join_impl PUBLIC oc::libOTe)
