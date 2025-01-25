
set(PQ_CODEC_INCLUDE include/json.hpp
    include/magic_enum.hpp
    qtType/json_qt.hpp)
add_library(pq_codec STATIC ${PQ_CODEC_INCLUDE})

set_target_properties(pq_codec PROPERTIES LINKER_LANGUAGE CXX)


target_include_directories(pq_codec PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/qtType
)
