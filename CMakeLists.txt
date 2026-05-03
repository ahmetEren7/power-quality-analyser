cmake_minimum_required(VERSION 3.21)
project(P4E_submission C)

set(CMAKE_C_STANDARD 99)

add_executable(P4E_submission
        main.c
        waveform.c
        waveform.h
        io.c
        io.h
)
