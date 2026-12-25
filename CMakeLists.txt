cmake_minimum_required(VERSION 3.10)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain file")
  else()
    message(FATAL_ERROR "Please define VITASDK to point to your SDK path!")
  endif()
endif()

project(audio_test C)
include("${VITASDK}/share/vita.cmake" REQUIRED)

set(VITA_APP_NAME "Audio Test")
set(VITA_TITLEID  "ATST00001")
set(VITA_VERSION  "01.00")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wl,-q -Wall -O2")

add_executable(audio_test
  main.c
)

target_link_libraries(audio_test
  SceAudio_stub
  SceKernelThreadMgr_stub
  m
)

vita_create_self(audio_test.self audio_test UNSAFE)
vita_create_vpk(audio_test.vpk ${VITA_TITLEID} audio_test.self
  VERSION ${VITA_VERSION}
  NAME ${VITA_APP_NAME}
)
