set(CONTENTS_HEADERS
		Source/UI/UIController.h
        Source/State/Game/WaveManager.h
        Source/State/Game/WavePool.h
        Source/State/Game/WaveColliderPool.h
        Source/State/Game/Wave/WaveEvent.h
        Source/State/Game/Wave/WaveEventFwd.h
)

set(CONTENTS_SOURCES
        Source/Main.cpp
		Source/UI/UIController.cpp
        Source/State/Game/GameState.cpp
        Source/State/Game/WaveSystem.cpp
        Source/State/Game/WavePool.cpp
        Source/State/Game/Environment/EnvironmentRuleSystem.cpp
        Source/State/Game/Environment/EnvironmentVisualSystem.cpp
        
		Source/State/Lobby/LobbyState.cpp
		Source/Input/GameInput.h
		Source/Input/GameInput.cpp
		Source/State/NetTest/NetTestState.h
		Source/State/NetTest/NetTestState.cpp
		Source/State/NetTest/TestItemPool.h
		Source/State/NetTest/TestItemPool.cpp
		Source/State/WaveTest/WaveTestState.h
		Source/State/WaveTest/WaveTestState.cpp

)

add_executable(contents
        ${CONTENTS_SOURCES}
)

target_include_directories(contents
		PUBLIC
		${CMAKE_CURRENT_LIST_DIR}/Source
)

target_link_libraries(contents
        PRIVATE
        # Force inclusion of all object files in the static library for SystemRegistry
        $<LINK_LIBRARY:WHOLE_ARCHIVE, engine>
        project_options
)

target_compile_definitions(contents
		PRIVATE
		TMT_PROJECT_ROOT="${CMAKE_SOURCE_DIR}"
)

add_custom_target(copy_contents_resources ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        ${CMAKE_CURRENT_LIST_DIR}/Resources
        $<TARGET_FILE_DIR:contents>/Resources/Contents
)

add_dependencies(contents copy_engine_resources copy_contents_resources)
