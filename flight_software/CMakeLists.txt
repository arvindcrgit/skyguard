# Add new .cpp files to this list.
add_library(skyguard SHARED
  src/api/skyguard.cpp
)

target_include_directories(skyguard
  PUBLIC include
  PRIVATE src
)
target_compile_definitions(skyguard PRIVATE SKYGUARD_BUILDING_LIBRARY)
set_target_properties(skyguard PROPERTIES CXX_VISIBILITY_PRESET hidden)

if(MSVC)
  target_compile_options(skyguard PRIVATE /W4 /WX)
else()
  target_compile_options(skyguard PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
