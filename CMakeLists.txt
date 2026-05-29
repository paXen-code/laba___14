cmake_minimum_required(VERSION 3.10)
project(Lab13)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES
    src/Joke.cpp
    src/Anekdot.cpp
    src/LifeStory.cpp
    src/Podkol.cpp
    src/JokeContainer.cpp
    src/JokeIteratorImpl.cpp
    src/SortedJokeContainer.cpp
    src/IteratorDecorator.cpp
    main.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})