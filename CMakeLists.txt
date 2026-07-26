cmake_minimum_required(VERSION 3.10.0)
project(MacroWarEngine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ninja 빌드 가속을 위한 설정 (자동 생성 파일 처리 최적화)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# 1. Include FetchContent module
include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4 # 안정 버전
)
set(GLFW_BUILD_DOCS OFF CACHE INTERNAL "")
set(GLFW_BUILD_TESTS OFF CACHE INTERNAL "")
set(GLFW_BUILD_EXAMPLES OFF CACHE INTERNAL "")
FetchContent_MakeAvailable(glfw)

# 2. Declare EnTT dependency
FetchContent_Declare(
    EnTT
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG        v3.16.0 # 지정하고 싶은 버전 태그 입력
)

# -----------------------------------------------------------------------------
# 3. Dear ImGui 다운로드 및 소스 등록
# -----------------------------------------------------------------------------
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.91.0 # 도킹 기능이 포함된 대중적인 브랜치 (또는 v1.91.0 등 특정태그)
)
FetchContent_MakeAvailable(imgui)
# 3. Make EnTT available to the project
FetchContent_MakeAvailable(EnTT)
FetchContent_MakeAvailable(glfw)

# ImGui는 소스코드를 직접 빌드에 가담시켜야 합니다.
# 기본 코어 파일 + GLFW 백엔드 + OpenGL3 백엔드 소스를 묶어줍니다.
set(IMGUI_SOURCES
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

add_executable(${PROJECT_NAME} main.cpp)

target_include_directories(${PROJECT_NAME} PRIVATE 
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

find_package(OpenGL REQUIRED)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    EnTT::EnTT
    glfw
    OpenGL::GL
)