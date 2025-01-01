add_subdirectory(Jet)
add_subdirectory(jet_types)
add_subdirectory(mission)
add_subdirectory(table)
add_subdirectory(unit)
add_subdirectory(weapons)

add_library(model INTERFACE)

target_link_libraries(model INTERFACE jet mask pro radio reb scout mission table unit weapon)
