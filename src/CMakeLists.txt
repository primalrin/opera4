add_library(opera4_lib INTERFACE
  point.h
  figure.h
  triangle.h
  square.h
  rectangle.h
  array.h
)
target_include_directories(opera4_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(opera4_demo main.cpp)
target_link_libraries(opera4_demo PRIVATE opera4_lib)
target_include_directories(opera4_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
