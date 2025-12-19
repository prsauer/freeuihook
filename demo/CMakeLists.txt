# Demo programs
add_executable(demo_hook demo_hook.c)
target_link_libraries(demo_hook PRIVATE uiohook)

add_executable(demo_post demo_post.c)
target_link_libraries(demo_post PRIVATE uiohook)

add_executable(demo_properties demo_properties.c)
target_link_libraries(demo_properties PRIVATE uiohook)

add_executable(demo_hook_async demo_hook_async.c)
target_link_libraries(demo_hook_async PRIVATE uiohook)

# Install demos
install(TARGETS demo_hook demo_post demo_properties demo_hook_async
    RUNTIME DESTINATION bin/demo
)
