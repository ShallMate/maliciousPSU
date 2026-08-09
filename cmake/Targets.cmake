include_guard(GLOBAL)

set(ONEMALPSU_ROOT "${PROJECT_SOURCE_DIR}/src/examples/onemalpsu")
set(ONEMALPSU_SOURCES
  ${ONEMALPSU_ROOT}/checked_aprr24/f82t.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/f64t.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/active_vole.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/f3_fcom.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/f2_f3_consistency.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/checked_backend.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/packed_f64_fcom.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/checked_mod3_ot_f64.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/packed_fcom.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/stationary_dbit.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/packed_f3_matrix.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/checked_mod3_ot.cc
  ${ONEMALPSU_ROOT}/checked_aprr24/subfield_vole.cc
  ${ONEMALPSU_ROOT}/PSO/pso.cc
  ${ONEMALPSU_ROOT}/GMW/Circuit.cpp
  ${ONEMALPSU_ROOT}/GMW/Gmw.cpp
  ${ONEMALPSU_ROOT}/GMW/OneSidedActiveGmw.cpp
  ${ONEMALPSU_ROOT}/GMW/SilentTripleGen.cpp
  ${ONEMALPSU_ROOT}/indexed_oprf_equality.cc
  ${ONEMALPSU_ROOT}/protocol.cc
  ${ONEMALPSU_ROOT}/volePSI/RsOprf.cpp
  ${ONEMALPSU_ROOT}/volePSI/SimpleIndex.cpp
  ${ONEMALPSU_ROOT}/okvs/aes_crhash.cc
  ${ONEMALPSU_ROOT}/okvs/baxos.cc
  ${ONEMALPSU_ROOT}/okvs/dense_mtx.cc
  ${ONEMALPSU_ROOT}/okvs/galois128.cc
  ${ONEMALPSU_ROOT}/okvs/paxos.cc
  ${ONEMALPSU_ROOT}/okvs/paxos_hash.cc
  ${ONEMALPSU_ROOT}/okvs/paxos_utils.cc
  ${ONEMALPSU_ROOT}/okvs/simple_index.cc
  ${ONEMALPSU_ROOT}/bandokvs/band.cc
  ${ONEMALPSU_ROOT}/bandokvs/band_okvs.cc
  ${ONEMALPSU_ROOT}/bandokvs/utils.cc
  ${PROJECT_SOURCE_DIR}/src/compat/blake3.cc
  ${PROJECT_SOURCE_DIR}/src/compat/link_context.cc
  ${PROJECT_SOURCE_DIR}/src/compat/parallel.cc
  ${PROJECT_SOURCE_DIR}/src/compat/platform_utils.cc
  ${PROJECT_SOURCE_DIR}/src/compat/random.cc
  ${PROJECT_SOURCE_DIR}/src/compat/symmetric_crypto.cc
)

add_library(onemalpsu_protocol STATIC ${ONEMALPSU_SOURCES})
target_compile_features(onemalpsu_protocol PUBLIC cxx_std_20)
target_include_directories(onemalpsu_protocol
  PUBLIC "${PROJECT_SOURCE_DIR}/include" "${PROJECT_SOURCE_DIR}/src")
target_compile_definitions(onemalpsu_protocol PUBLIC
  COPROTO_ENABLE_BOOST LIBDIVIDE_AVX2)
target_link_libraries(onemalpsu_protocol PUBLIC
  secure_join_impl oc::libOTe BLAKE3::blake3
  absl::span absl::strings fmt::fmt spdlog::spdlog
  OpenMP::OpenMP_CXX Threads::Threads ${CMAKE_DL_LIBS})

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(onemalpsu_protocol PRIVATE
    -O3 -maes -mbmi2 -mpclmul -msse4.1 -mavx -mavx2
    -Wno-unused-parameter -Wno-redundant-move -Wno-ignored-qualifiers
    -Wno-deprecated-copy)
  if(ONEMALPSU_NATIVE_OPTIMIZATIONS)
    target_compile_options(onemalpsu_protocol PRIVATE -mavx512f)
  endif()
  target_link_options(onemalpsu_protocol PUBLIC
    -no-pie -Wl,--allow-multiple-definition
    -Wl,-u,sender_genS -Wl,-u,sender_keygen
    -Wl,-u,receiver_maketable -Wl,-u,receiver_procS
    -Wl,-u,receiver_rsgen -Wl,-u,receiver_keygen)
endif()

foreach(role IN ITEMS sender receiver)
  add_executable(onemalpsu_${role} ${ONEMALPSU_ROOT}/main.cc)
  if(role STREQUAL "sender")
    target_compile_definitions(onemalpsu_${role} PRIVATE ONEMALPSU_ROLE=0)
  else()
    target_compile_definitions(onemalpsu_${role} PRIVATE ONEMALPSU_ROLE=1)
  endif()
  target_link_libraries(onemalpsu_${role} PRIVATE onemalpsu_protocol)
endforeach()

install(TARGETS onemalpsu_sender onemalpsu_receiver RUNTIME DESTINATION bin)
