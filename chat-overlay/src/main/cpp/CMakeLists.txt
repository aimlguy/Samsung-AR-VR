cmake_minimum_required(VERSION 3.22.1)

# For the chat overlay
project("chatoverlay")

add_library(chat-native-lib SHARED
            stub.cpp)

find_library(log-lib log)
target_link_libraries(chat-native-lib ${log-lib})
