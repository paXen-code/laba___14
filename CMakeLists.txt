cmake_minimum_required(VERSION 3.10)
project(Lab13)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SQLite3 REQUIRED)

include_directories(include ${SQLite3_INCLUDE_DIRS})

set(SOURCES
    src/Joke.cpp
    src/Anekdot.cpp
    src/LifeStory.cpp
    src/Podkol.cpp
    src/JokeContainer.cpp
    src/JokeIteratorImpl.cpp
    src/SortedJokeContainer.cpp
    src/IteratorDecorator.cpp
    src/SQLiteJokeContainer.cpp
    src/SQLiteJokeIterator.cpp
    main.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})
target_link_libraries(${PROJECT_NAME} ${SQLite3_LIBRARIES})