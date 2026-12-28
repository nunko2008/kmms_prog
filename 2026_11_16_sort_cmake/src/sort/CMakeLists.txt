add_library(sort_lib SHARED
    sort.cpp
    sort.hpp
)

target_include_directories(sort_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Автоэкспорт всех символов из DLL на Windows
if(WIN32)
    set_target_properties(sort_lib PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()
