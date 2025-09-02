# - 查找 libssh2 库
# 定义变量:
#   LibSSH2_FOUND       - 是否找到 libssh2
#   LibSSH2_INCLUDE_DIR - libssh2 头文件目录
#   LibSSH2_LIBRARY     - libssh2 库文件路径
#   LibSSH2::LibSSH2    - 导入目标 (Modern CMake 推荐)

include(D_debug)

# 设置搜索路径（优先级：用户指定 > 环境变量 > 默认路径）
set(_LibSSH2_ROOT_HINTS
    "${LibSSH2_ROOT}"
    "$ENV{LibSSH2_ROOT}"
    "${CMAKE_SOURCE_DIR}/ThirdPart/libssh2"  # 你的实际路径
)
log_debug("${_LibSSH2_ROOT_HINTS}" ${CMAKE_CURRENT_LIST_LINE})
# 查找头文件
find_path(LibSSH2_INCLUDE_DIR
    NAMES libssh2.h
    HINTS ${_LibSSH2_ROOT_HINTS}
    PATH_SUFFIXES include
    NO_DEFAULT_PATH
)
log_debug("LibSSH2_INCLUDE_DIR::${LibSSH2_INCLUDE_DIR}" ${CMAKE_CURRENT_LIST_LINE})
# message("${LibSSH2_INCLUDE_DIR}")
# 查找库文件（静态库或动态库）
find_library(LibSSH2_LIBRARY
    NAMES ssh2 libssh2 libssh2_static  # 兼容不同平台的库名
    HINTS ${_LibSSH2_ROOT_HINTS}
    PATH_SUFFIXES lib lib64
)
log_debug("LibSSH2_LIBRARY::${LibSSH2_LIBRARY}" ${CMAKE_CURRENT_LIST_LINE})
# 处理 Windows 的 DLL（可选）
if(WIN32 AND LibSSH2_LIBRARY)
    get_filename_component(_LibSSH2_DLL_DIR "${LibSSH2_LIBRARY}" DIRECTORY)
    find_file(LibSSH2_DLL
        NAMES libssh2.dll ssh2.dll
        HINTS "${_LibSSH2_DLL_DIR}" "${_LibSSH2_DLL_DIR}/../bin"
        NO_DEFAULT_PATH
    )
endif()

# 检查是否找到并设置 LibSSH2_FOUND
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(LibSSH2
    REQUIRED_VARS LibSSH2_LIBRARY LibSSH2_INCLUDE_DIR
    FOUND_VAR LibSSH2_FOUND
)

# 创建导入目标 (Modern CMake)
if(LibSSH2_FOUND AND NOT TARGET LibSSH2::LibSSH2)
    add_library(LibSSH2::LibSSH2 UNKNOWN IMPORTED)
    set_target_properties(LibSSH2::LibSSH2 PROPERTIES
        IMPORTED_LOCATION "${LibSSH2_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${LibSSH2_INCLUDE_DIR}"
        INTERFACE_LINK_LIBRARIES "\$<LINK_ONLY:crypt32>;\$<LINK_ONLY:bcrypt>;\$<LINK_ONLY:ws2_32>"
    )

    # 如果是动态库且找到 DLL，在 Windows 上处理运行时依赖
    if(WIN32 AND LibSSH2_DLL)
        set_target_properties(LibSSH2::LibSSH2 PROPERTIES
            IMPORTED_IMPLIB "${LibSSH2_LIBRARY}"  # 链接时的 .lib 文件
            IMPORTED_LOCATION "${LibSSH2_DLL}"    # 运行时的 .dll 文件
        )
    endif()
endif()

# 兼容旧版本的变量
mark_as_advanced(LibSSH2_INCLUDE_DIR LibSSH2_LIBRARY LibSSH2_DLL)
set(LibSSH2_LIBRARIES ${LibSSH2_LIBRARY})
set(LibSSH2_INCLUDE_DIRS ${LibSSH2_INCLUDE_DIR})
