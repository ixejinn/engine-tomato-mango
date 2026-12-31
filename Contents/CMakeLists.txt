set(CONTENTS_HEADERS
		Source/Input/GameInput.h
		Source/UI/UIController.h

		Source/Wave/Wave.h
		Source/Wave/WaveSystem.h
		Source/Wave/WavePool.h
		Source/State/Lobby/LobbyState.h
		Source/State/Game/GameState.h
		Source/Environment/EnvironmentRuleSystem.h

		Source/State/NetTest/NetTestState.h
		Source/State/NetTest/TestItemPool.h
)

set(CONTENTS_SOURCES
        Source/Main.cpp
		Source/Input/GameInput.cpp
		Source/UI/UIController.cpp

        Source/Wave/WaveSystem.cpp
        Source/Wave/WavePool.cpp
        Source/State/Game/GameState.cpp
		Source/State/Lobby/LobbyState.cpp
        Source/Environment/EnvironmentRuleSystem.cpp
        Source/Environment/EnvironmentVisualSystem.cpp
        
		Source/State/NetTest/NetTestState.cpp
		Source/State/NetTest/TestItemPool.cpp
)

add_executable(contents
        ${CONTENTS_HEADERS}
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
