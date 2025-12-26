cmake_minimum_required(VERSION 3.16)
project(Organizem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)


add_executable(Organizem
    main.cpp
    GUI.cpp GUI.h
    FolderAnalyzer.cpp FolderAnalyzer.h
    StorageChartWidget.cpp StorageChartWidget.h
    FolderListWidget.cpp FolderListWidget.h
    NavigationManager.cpp NavigationManager.h
    FolderCreator.cpp FolderCreator.h
    FileDeleter.cpp FileDeleter.h
    FileSearcher.cpp FileSearcher.h
    SearchCriteriaBuilder.h SearchCriteriaBuilder.cpp
    searchParams.h searchParams.cpp
    IFileSystem.h
)

target_link_libraries(Organizem
    PRIVATE Qt6::Widgets Qt6::Charts
)


add_executable(OrganizemTests
    tst_navigationmanager.cpp
    NavigationManager.cpp NavigationManager.h
    tst_filesearcher.cpp
    FileSearcher.cpp FileSearcher.h
    folderanalyzer.h folderanalyzer.cpp
    IFileSystem.h
)

target_include_directories(OrganizemTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(OrganizemTests
    PRIVATE
    Qt6::Widgets
    GTest::gtest_main
    GTest::gmock
)
