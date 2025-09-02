function(log_debug msg)
    set(_caller_line "${ARGV1}")
    message(STATUS "[DEBUG][file:${CMAKE_CURRENT_LIST_FILE}>>pos:${_caller_line}] ${msg}")
endfunction()