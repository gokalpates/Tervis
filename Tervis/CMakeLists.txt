cmake_minimum_required (VERSION 3.20)

add_executable(Tervis 

"Source/Tervis.cpp"

)

add_subdirectory("ThirdParty/GCE")
target_link_libraries(Tervis PUBLIC Engine)